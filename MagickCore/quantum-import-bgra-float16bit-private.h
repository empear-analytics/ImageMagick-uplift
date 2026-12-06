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

  MagickCore private quantum import methods: ImportFloat16BitBGRAQuantum to
  Import8BitBGRAQuantum; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_BGRA_FLOAT16BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_BGRA_FLOAT16BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void ImportFloat16BitBGRAQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    x;

  unsigned short
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(double)
      HalfToSinglePrecision(pixel)),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(double)
      HalfToSinglePrecision(pixel)),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(double)
      HalfToSinglePrecision(pixel)),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelAlpha(image,ClampToQuantum((double) QuantumRange*(double)
      HalfToSinglePrecision(pixel)),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import16BitBGRAQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    x;

  unsigned short
    pixel;

  if (quantum_info->format == FloatingPointQuantumFormat)
    {
      ImportFloat16BitBGRAQuantum(image,quantum_info,span);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelBlue(image,ScaleShortToQuantum(pixel),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelGreen(image,ScaleShortToQuantum(pixel),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelRed(image,ScaleShortToQuantum(pixel),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelAlpha(image,ScaleShortToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportFloat32BitBGRAQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    x;

  float
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushQuantumFloatPixel(quantum_info,p,&pixel);
    SetPixelRed(image,ClampToQuantum(pixel),q);
    p=PushQuantumFloatPixel(quantum_info,p,&pixel);
    SetPixelGreen(image,ClampToQuantum(pixel),q);
    p=PushQuantumFloatPixel(quantum_info,p,&pixel);
    SetPixelBlue(image,ClampToQuantum(pixel),q);
    p=PushQuantumFloatPixel(quantum_info,p,&pixel);
    SetPixelAlpha(image,ClampToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportInteger32BitBGRAQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    x;

  unsigned int
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushLongPixel(quantum_info->endian,p,&pixel);
    SetPixelBlue(image,ScaleLongToQuantum(pixel),q);
    p=PushLongPixel(quantum_info->endian,p,&pixel);
    SetPixelGreen(image,ScaleLongToQuantum(pixel),q);
    p=PushLongPixel(quantum_info->endian,p,&pixel);
    SetPixelRed(image,ScaleLongToQuantum(pixel),q);
    p=PushLongPixel(quantum_info->endian,p,&pixel);
    SetPixelAlpha(image,ScaleLongToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import32BitBGRAQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  if (quantum_info->format == FloatingPointQuantumFormat)
    {
      ImportFloat32BitBGRAQuantum(image,quantum_info,span);
      return;
    }
  else
    {
      ImportInteger32BitBGRAQuantum(image,quantum_info,span);
      return;
    }
}

static void Import8BitBGRAQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    x;

  unsigned char
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushCharPixel(p,&pixel);
    SetPixelBlue(image,ScaleCharToQuantum(pixel),q);
    p=PushCharPixel(p,&pixel);
    SetPixelGreen(image,ScaleCharToQuantum(pixel),q);
    p=PushCharPixel(p,&pixel);
    SetPixelRed(image,ScaleCharToQuantum(pixel),q);
    p=PushCharPixel(p,&pixel);
    SetPixelAlpha(image,ScaleCharToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
