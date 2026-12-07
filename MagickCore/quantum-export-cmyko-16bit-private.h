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

  MagickCore private quantum export methods: Export16BitCMYKOQuantum to
  ExportCMYKOQuantum; included by quantum-export.c only.
*/
#ifndef MAGICKCORE_QUANTUM_EXPORT_CMYKO_16BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_EXPORT_CMYKO_16BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void Export16BitCMYKOQuantum(const Image *image,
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

  if (quantum_info->format == FloatingPointQuantumFormat)
    {
      ExportFloat16BitCMYKOQuantum(image,quantum_info,span);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=ScaleQuantumToShort(GetPixelRed(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    pixel=ScaleQuantumToShort(GetPixelGreen(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    pixel=ScaleQuantumToShort(GetPixelBlue(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    pixel=ScaleQuantumToShort(GetPixelBlack(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    pixel=ScaleQuantumToShort(GetPixelOpacity(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportFloat32BitCMYKOQuantum(const Image *image,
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
    float
      float_pixel;

    q=PopQuantumFloatPixel(quantum_info,(float) GetPixelRed(image,p),q);
    q=PopQuantumFloatPixel(quantum_info,(float) GetPixelGreen(image,p),
      q);
    q=PopQuantumFloatPixel(quantum_info,(float) GetPixelBlue(image,p),
      q);
    q=PopQuantumFloatPixel(quantum_info,(float) GetPixelBlack(image,p),
      q);
    float_pixel=(float) (GetPixelOpacity(image,p));
    q=PopQuantumFloatPixel(quantum_info,float_pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void Export32BitCMYKOQuantum(const Image *image,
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
      ExportFloat32BitCMYKOQuantum(image,quantum_info,span);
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
    pixel=ScaleQuantumToLong(GetPixelOpacity(image,p));
    q=PopLongPixel(quantum_info->endian,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void Export64BitFloatCMYKOQuantum(const Image *image,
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

  double
    pixel;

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
    pixel=(double) (GetPixelOpacity(image,p));
    q=PopQuantumDoublePixel(quantum_info,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportAnyDepthCMYKOQuantum(const Image *image,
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
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(
      GetPixelOpacity(image,p),range),q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportCMYKOQuantum(const Image *image,QuantumInfo *quantum_info,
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
      Export8BitCMYKOQuantum(image,quantum_info,span);
      break;
    }
    case 16:
    {
      Export16BitCMYKOQuantum(image,quantum_info,span);
      break;
    }
    case 32:
    {
      Export32BitCMYKOQuantum(image,quantum_info,span);
      break;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Export64BitFloatCMYKOQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ExportAnyDepthCMYKOQuantum(image,quantum_info,span);
      break;
    }
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
