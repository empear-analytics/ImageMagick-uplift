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

  MagickCore private quantum import methods: ImportInteger32BitPixelChannel
  to ImportOtherDepthPixelChannel; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_CHANNEL_INTEGER32BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_CHANNEL_INTEGER32BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void ImportInteger32BitPixelChannel(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,
  Quantum *magick_restrict q)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  ssize_t
    x;

  unsigned int
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushLongPixel(quantum_info->endian,p,&pixel);
    *q=ScaleLongToQuantum(pixel);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import32BitPixelChannel(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,
  Quantum *magick_restrict q)
{
  if (quantum_info->format == FloatingPointQuantumFormat)
    {
      ImportFloat32BitPixelChannel(image,quantum_info,span,q);
      return;
    }
  else
    {
      ImportInteger32BitPixelChannel(image,quantum_info,span,q);
      return;
    }
}

static void Import24BitFloatPixelChannel(const Image *image,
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
    p=PushQuantumFloat24Pixel(quantum_info,p,&pixel);
    *q=ClampToQuantum(pixel);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import64BitFloatPixelChannel(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,
  Quantum *magick_restrict q)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  ssize_t
    x;

  double
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushDoublePixel(quantum_info,p,&pixel);
    *q=ClampToQuantum(pixel);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportAnyDepthPixelChannel(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,
  Quantum *magick_restrict q)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  QuantumAny
    range;

  ssize_t
    x;

  unsigned int
    pixel;

  range=GetQuantumRange(quantum_info->depth);
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushQuantumPixel(quantum_info,p,&pixel);
    *q=ScaleAnyToQuantum(pixel,range);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportOtherDepthPixelChannel(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,
  Quantum *magick_restrict q)
{
  switch (quantum_info->depth)
  {
    case 24:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import24BitFloatPixelChannel(image,quantum_info,span,q);
          break;
        }
      magick_fallthrough;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import64BitFloatPixelChannel(image,quantum_info,span,q);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ImportAnyDepthPixelChannel(image,quantum_info,span,q);
      break;
    }
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
