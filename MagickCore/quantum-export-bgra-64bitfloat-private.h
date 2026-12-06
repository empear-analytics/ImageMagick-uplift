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

  MagickCore private quantum export methods: Export64BitFloatBGRAQuantum to
  ExportUnpacked10BitBGROQuantum; included by quantum-export.c only.
*/
#ifndef MAGICKCORE_QUANTUM_EXPORT_BGRA_64BITFLOAT_PRIVATE_H
#define MAGICKCORE_QUANTUM_EXPORT_BGRA_64BITFLOAT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void Export64BitFloatBGRAQuantum(const Image *image,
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
    q=PopQuantumDoublePixel(quantum_info,(double) GetPixelRed(image,p),q);
    q=PopQuantumDoublePixel(quantum_info,(double) GetPixelGreen(image,p),q);
    q=PopQuantumDoublePixel(quantum_info,(double) GetPixelBlue(image,p),q);
    pixel=(double) GetPixelAlpha(image,p);
    q=PopQuantumDoublePixel(quantum_info,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportAnyDepthBGRAQuantum(const Image *image,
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
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelBlue(image,p),
      range),q);
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelGreen(image,p),
      range),q);
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelRed(image,p),
      range),q);
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(GetPixelAlpha(image,p),
      range),q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportBGRAQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  switch (quantum_info->depth)
  {
    case 8:
    {
      Export8BitBGRAQuantum(image,quantum_info,span);
      break;
    }
    case 10:
    {
      Export10BitBGRAQuantum(image,quantum_info,span);
      break;
    }
    case 16:
    {
      Export16BitBGRAQuantum(image,quantum_info,span);
      break;
    }
    case 32:
    {
      Export32BitBGRAQuantum(image,quantum_info,span);
      break;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Export64BitFloatBGRAQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ExportAnyDepthBGRAQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void Export8BitBGROQuantum(const Image *image,QuantumInfo *quantum_info,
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
    pixel=ScaleQuantumToChar(GetPixelBlue(image,p));
    q=PopCharPixel(pixel,q);
    pixel=ScaleQuantumToChar(GetPixelGreen(image,p));
    q=PopCharPixel(pixel,q);
    pixel=ScaleQuantumToChar(GetPixelRed(image,p));
    q=PopCharPixel(pixel,q);
    pixel=ScaleQuantumToChar(GetPixelOpacity(image,p));
    q=PopCharPixel(pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void GetUnpacked10BitOpacitySample(const Image *image,
  const Quantum *magick_restrict p,const ssize_t i,size_t *quantum)
{
  switch (i)
  {
    case 0: *quantum=(size_t) GetPixelRed(image,p); break;
    case 1: *quantum=(size_t) GetPixelGreen(image,p); break;
    case 2: *quantum=(size_t) GetPixelBlue(image,p); break;
    case 3: *quantum=(size_t) GetPixelOpacity(image,p); break;
  }
}

static void ExportUnpacked10BitBGROQuantum(const Image *image,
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

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
