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

  MagickCore private quantum export methods: ExportAnyDepthRGBAQuantum to
  Export10BitRGBOQuantum; included by quantum-export.c only.
*/
#ifndef MAGICKCORE_QUANTUM_EXPORT_RGBA_ANYDEPTH_PRIVATE_H
#define MAGICKCORE_QUANTUM_EXPORT_RGBA_ANYDEPTH_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void ExportAnyDepthRGBAQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const Quantum
    *magick_restrict p = span->p;

  unsigned char
    *magick_restrict q = span->q;

  QuantumAny
    range;

  ssize_t
    x;

  range=GetQuantumRange(quantum_info->depth);
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelRed(image,p),
      range),q);
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelGreen(image,p),
      range),q);
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelBlue(image,p),
      range),q);
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelAlpha(image,p),
      range),q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportRGBAQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  switch (quantum_info->depth)
  {
    case 8:
    {
      Export8BitRGBAQuantum(image,quantum_info,span);
      break;
    }
    case 10:
    {
      Export10BitRGBAQuantum(image,quantum_info,span);
      break;
    }
    case 16:
    {
      Export16BitRGBAQuantum(image,quantum_info,span);
      break;
    }
    case 32:
    {
      Export32BitRGBAQuantum(image,quantum_info,span);
      break;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Export64BitFloatRGBAQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ExportAnyDepthRGBAQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void Export8BitRGBOQuantum(const Image *image,QuantumInfo *quantum_info,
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
    pixel=ScaleQuantumToChar(GetPixelOpacity(image,p));
    q=PopCharPixel(pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportUnpacked10BitRGBOQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,QuantumAny range)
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

  ssize_t
    i;

  size_t
    quantum;

  ssize_t
    n;

  n=0;
  quantum=0;
  pixel=0;
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    for (i=0; i < 4; i++)
    {
      GetUnpacked10BitOpacitySample(image,p,i,&quantum);
      switch (n % 3)
      {
        case 0:
        {
          pixel|=(size_t) (ScaleQuantumToAny((Quantum) quantum,
            range) << 22);
          break;
        }
        case 1:
        {
          pixel|=(size_t) (ScaleQuantumToAny((Quantum) quantum,
            range) << 12);
          break;
        }
        case 2:
        {
          pixel|=(size_t) (ScaleQuantumToAny((Quantum) quantum,
            range) << 2);
          q=PopLongPixel(quantum_info->endian,pixel,q);
          pixel=0;
          break;
        }
      }
      n++;
    }
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportLong10BitRGBOQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,QuantumAny range)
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

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelRed(image,p),range);
    q=PopQuantumLongPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelGreen(image,p),
      range);
    q=PopQuantumLongPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelBlue(image,p),range);
    q=PopQuantumLongPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelOpacity(image,p),
      range);
    q=PopQuantumLongPixel(quantum_info,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void Export10BitRGBOQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const Quantum
    *magick_restrict p = span->p;

  unsigned char
    *magick_restrict q = span->q;

  QuantumAny
    range;

  ssize_t
    x;

  unsigned int
    pixel;

  range=GetQuantumRange(quantum_info->depth);
  if (quantum_info->pack == MagickFalse)
    {
      ExportUnpacked10BitRGBOQuantum(image,quantum_info,span,range);
      return;
    }
  if (quantum_info->quantum == 32UL)
    {
      ExportLong10BitRGBOQuantum(image,quantum_info,span,range);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelRed(image,p),range);
    q=PopQuantumPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelGreen(image,p),range);
    q=PopQuantumPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelBlue(image,p),range);
    q=PopQuantumPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelOpacity(image,p),range);
    q=PopQuantumPixel(quantum_info,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
