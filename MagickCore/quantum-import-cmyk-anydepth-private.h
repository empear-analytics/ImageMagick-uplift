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

  MagickCore private quantum import methods: ImportAnyDepthCMYKQuantum to
  ImportFloat32BitCMYKAQuantum; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_CMYK_ANYDEPTH_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_CMYK_ANYDEPTH_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void ImportAnyDepthCMYKQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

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
    SetPixelRed(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelGreen(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelBlue(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelBlack(image,ScaleAnyToQuantum(pixel,range),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportOtherDepthCMYKQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  switch (quantum_info->depth)
  {
    case 24:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import24BitFloatCMYKQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import64BitFloatCMYKQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ImportAnyDepthCMYKQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void ImportCMYKQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span,ExceptionInfo *exception)
{
  if (image->colorspace != CMYKColorspace)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
        "ColorSeparatedImageRequired","`%s'",image->filename);
      return;
    }
  switch (quantum_info->depth)
  {
    case 8:
    {
      Import8BitCMYKQuantum(image,quantum_info,span);
      break;
    }
    case 16:
    {
      Import16BitCMYKQuantum(image,quantum_info,span);
      break;
    }
    case 32:
    {
      Import32BitCMYKQuantum(image,quantum_info,span);
      break;
    }
    default:
    {
      ImportOtherDepthCMYKQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void ImportFloat16BitCMYKAQuantum(const Image *image,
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
    SetPixelBlack(image,ClampToQuantum((double) QuantumRange*(double)
      HalfToSinglePrecision(pixel)),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelAlpha(image,ClampToQuantum((double) QuantumRange*(double)
      HalfToSinglePrecision(pixel)),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import16BitCMYKAQuantum(const Image *image,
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

  if (quantum_info->format == FloatingPointQuantumFormat)
    {
      ImportFloat16BitCMYKAQuantum(image,quantum_info,span);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelRed(image,ScaleShortToQuantum(pixel),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelGreen(image,ScaleShortToQuantum(pixel),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelBlue(image,ScaleShortToQuantum(pixel),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelBlack(image,ScaleShortToQuantum(pixel),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelAlpha(image,ScaleShortToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportFloat32BitCMYKAQuantum(const Image *image,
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
    SetPixelBlack(image,ClampToQuantum(pixel),q);
    p=PushQuantumFloatPixel(quantum_info,p,&pixel);
    SetPixelAlpha(image,ClampToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
