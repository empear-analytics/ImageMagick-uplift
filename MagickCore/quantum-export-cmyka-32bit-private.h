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

  MagickCore private quantum export methods: Export32BitCMYKAQuantum to
  ExportFloat16BitCMYKOQuantum; included by quantum-export.c only.
*/
#ifndef MAGICKCORE_QUANTUM_EXPORT_CMYKA_32BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_EXPORT_CMYKA_32BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void Export32BitCMYKAQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const Quantum
    *magick_restrict p = span->p;

  unsigned char
    *magick_restrict q = span->q;

  ssize_t
    x;

  unsigned int
    pixel;

  if (quantum_info->format == FloatingPointQuantumFormat)
    {
      ExportFloat32BitCMYKAQuantum(image,quantum_info,span);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=ScaleQuantumToLong(GetPixelRed(image,p));
    q=PopLongPixel(quantum_info->endian,pixel,q);
    pixel=ScaleQuantumToLong(GetPixelGreen(image,p));
    q=PopLongPixel(quantum_info->endian,pixel,q);
    pixel=ScaleQuantumToLong(GetPixelBlue(image,p));
    q=PopLongPixel(quantum_info->endian,pixel,q);
    pixel=ScaleQuantumToLong(GetPixelBlack(image,p));
    q=PopLongPixel(quantum_info->endian,pixel,q);
    pixel=ScaleQuantumToLong(GetPixelAlpha(image,p));
    q=PopLongPixel(quantum_info->endian,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void Export64BitFloatCMYKAQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const Quantum
    *magick_restrict p = span->p;

  unsigned char
    *magick_restrict q = span->q;

  ssize_t
    x;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    q=PopQuantumDoublePixel(quantum_info,(double)
      GetPixelRed(image,p),q);
    q=PopQuantumDoublePixel(quantum_info,(double)
      GetPixelGreen(image,p),q);
    q=PopQuantumDoublePixel(quantum_info,(double)
      GetPixelBlue(image,p),q);
    q=PopQuantumDoublePixel(quantum_info,(double)
      GetPixelBlack(image,p),q);
    q=PopQuantumDoublePixel(quantum_info,(double)
      GetPixelAlpha(image,p),q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportAnyDepthCMYKAQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const Quantum
    *magick_restrict p = span->p;

  unsigned char
    *magick_restrict q = span->q;

  ssize_t
    x;

  QuantumAny
    range;

  range=GetQuantumRange(quantum_info->depth);
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelRed(image,p),
      range),q);
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelGreen(image,p),
      range),q);
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelBlue(image,p),
      range),q);
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelBlack(image,p),
      range),q);
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelAlpha(image,p),
      range),q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportCMYKAQuantum(const Image *image,QuantumInfo *quantum_info,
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
      Export8BitCMYKAQuantum(image,quantum_info,span);
      break;
    }
    case 16:
    {
      Export16BitCMYKAQuantum(image,quantum_info,span);
      break;
    }
    case 32:
    {
      Export32BitCMYKAQuantum(image,quantum_info,span);
      break;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Export64BitFloatCMYKAQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ExportAnyDepthCMYKAQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void Export8BitCMYKOQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const Quantum
    *magick_restrict p = span->p;

  unsigned char
    *magick_restrict q = span->q;

  ssize_t
    x;

  unsigned char
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=ScaleQuantumToChar(GetPixelRed(image,p));
    q=PopCharPixel(pixel,q);
    pixel=ScaleQuantumToChar(GetPixelGreen(image,p));
    q=PopCharPixel(pixel,q);
    pixel=ScaleQuantumToChar(GetPixelBlue(image,p));
    q=PopCharPixel(pixel,q);
    pixel=ScaleQuantumToChar(GetPixelBlack(image,p));
    q=PopCharPixel(pixel,q);
    pixel=ScaleQuantumToChar(GetPixelOpacity(image,p));
    q=PopCharPixel(pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportFloat16BitCMYKOQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const Quantum
    *magick_restrict p = span->p;

  unsigned char
    *magick_restrict q = span->q;

  ssize_t
    x;

  unsigned short
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=SinglePrecisionToHalf(QuantumScale*(double)
      GetPixelRed(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    pixel=SinglePrecisionToHalf(QuantumScale*(double)
      GetPixelGreen(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    pixel=SinglePrecisionToHalf(QuantumScale*(double)
      GetPixelBlue(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    pixel=SinglePrecisionToHalf(QuantumScale*(double)
      GetPixelBlack(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    pixel=SinglePrecisionToHalf(QuantumScale*(double)
      GetPixelOpacity(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
