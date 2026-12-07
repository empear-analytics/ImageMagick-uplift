/*
  Copyright @ 1999 ImageMagick Studio LLC, a non-profit organization
  dedicated to making software imaging solutions freely available.

  You may not use this file except in compliance with the License.  You may
  obtain a copy of the License at

    https://imagemagick.org/license/

  Unless required by applicable law or agreed to in writing, software
  distributed under the License is distributed on an "AS IS" BASIS,
  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  See the License for the specific language governing permissions and
  limitations under the License.

  MagickCore private quantum import methods: PushQuantumLongPixel to
  ImportFloat32BitPixelChannel; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_CHANNEL_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_CHANNEL_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline const unsigned char *PushQuantumLongPixel(
  QuantumInfo *quantum_info,const unsigned char *magick_restrict pixels,
  unsigned int *quantum)
{
  ssize_t
    i;

  size_t
    quantum_bits;

  *quantum=0UL;
  for (i=(ssize_t) quantum_info->depth; i > 0; )
  {
    if (quantum_info->state.bits == 0)
      {
        pixels=PushLongPixel(quantum_info->endian,pixels,
          &quantum_info->state.pixel);
        quantum_info->state.bits=32U;
      }
    quantum_bits=(size_t) i;
    if (quantum_bits > quantum_info->state.bits)
      quantum_bits=quantum_info->state.bits;
    *quantum|=(((quantum_info->state.pixel >> (32U-quantum_info->state.bits)) &
      quantum_info->state.mask[quantum_bits]) << ((ssize_t)
      quantum_info->depth-i));
    i-=(ssize_t) quantum_bits;
    quantum_info->state.bits-=quantum_bits;
  }
  return(pixels);
}

static void Import8BitPixelChannel(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span,Quantum *magick_restrict q)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  ssize_t
    x;

  unsigned char
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushCharPixel(p,&pixel);
    *q=ScaleCharToQuantum(pixel);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportFloat16BitPixelChannel(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,
  Quantum *magick_restrict q)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  ssize_t
    x;

  unsigned short
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    *q=ClampToQuantum((double) QuantumRange*(double)
      HalfToSinglePrecision(pixel));
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import16BitPixelChannel(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,
  Quantum *magick_restrict q)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  ssize_t
    x;

  unsigned short
    pixel;

  if (quantum_info->format == FloatingPointQuantumFormat)
    {
      ImportFloat16BitPixelChannel(image,quantum_info,span,q);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    *q=ScaleShortToQuantum(pixel);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportFloat32BitPixelChannel(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,
  Quantum *magick_restrict q)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  ssize_t
    x;

  float
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushQuantumFloatPixel(quantum_info,p,&pixel);
    *q=ClampToQuantum(pixel);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
