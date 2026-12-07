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

  MagickCore private quantum export methods: ExportGrayAlphaQuantum to
  Export16BitIndexQuantum; included by quantum-export.c only.
*/
#ifndef MAGICKCORE_QUANTUM_EXPORT_INDEX_1BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_EXPORT_INDEX_1BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void ExportGrayAlphaQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  switch (quantum_info->depth)
  {
    case 1:
    {
      Export1BitGrayAlphaQuantum(image,quantum_info,span);
      break;
    }
    case 4:
    {
      Export4BitGrayAlphaQuantum(image,span);
      break;
    }
    case 8:
    {
      Export8BitGrayAlphaQuantum(image,quantum_info,span);
      break;
    }
    default:
    {
      ExportOtherDepthGrayAlphaQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void Export1BitIndexQuantum(const Image *image,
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

  ssize_t
    bit;

  unsigned char
    pixel;

  for (x=((ssize_t) number_pixels-7); x > 0; x-=8)
  {
    pixel=(unsigned char) ((ssize_t) GetPixelIndex(image,p));
    *q=((pixel & 0x01) << 7);
    p+=(ptrdiff_t) GetPixelChannels(image);
    pixel=(unsigned char) ((ssize_t) GetPixelIndex(image,p));
    *q|=((pixel & 0x01) << 6);
    p+=(ptrdiff_t) GetPixelChannels(image);
    pixel=(unsigned char) ((ssize_t) GetPixelIndex(image,p));
    *q|=((pixel & 0x01) << 5);
    p+=(ptrdiff_t) GetPixelChannels(image);
    pixel=(unsigned char) ((ssize_t) GetPixelIndex(image,p));
    *q|=((pixel & 0x01) << 4);
    p+=(ptrdiff_t) GetPixelChannels(image);
    pixel=(unsigned char) ((ssize_t) GetPixelIndex(image,p));
    *q|=((pixel & 0x01) << 3);
    p+=(ptrdiff_t) GetPixelChannels(image);
    pixel=(unsigned char) ((ssize_t) GetPixelIndex(image,p));
    *q|=((pixel & 0x01) << 2);
    p+=(ptrdiff_t) GetPixelChannels(image);
    pixel=(unsigned char) ((ssize_t) GetPixelIndex(image,p));
    *q|=((pixel & 0x01) << 1);
    p+=(ptrdiff_t) GetPixelChannels(image);
    pixel=(unsigned char) ((ssize_t) GetPixelIndex(image,p));
    *q|=((pixel & 0x01) << 0);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q++;
  }
  if ((number_pixels % 8) != 0)
    {
      *q='\0';
      for (bit=7; bit >= (ssize_t) (8-(number_pixels % 8)); bit--)
      {
        pixel=(unsigned char) ((ssize_t) GetPixelIndex(image,p));
        *q|=((pixel & 0x01) << (unsigned char) bit);
        p+=(ptrdiff_t) GetPixelChannels(image);
      }
      q++;
    }
}

static void Export4BitIndexQuantum(const Image *image,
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

  for (x=0; x < ((ssize_t) number_pixels-1) ; x+=2)
  {
    pixel=(unsigned char) ((ssize_t) GetPixelIndex(image,p));
    *q=((pixel & 0xf) << 4);
    p+=(ptrdiff_t) GetPixelChannels(image);
    pixel=(unsigned char) ((ssize_t) GetPixelIndex(image,p));
    *q|=((pixel & 0xf) << 0);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q++;
  }
  if ((number_pixels % 2) != 0)
    {
      pixel=(unsigned char) ((ssize_t) GetPixelIndex(image,p));
      *q=((pixel & 0xf) << 4);
      p+=(ptrdiff_t) GetPixelChannels(image);
      q++;
    }
}

static void Export8BitIndexQuantum(const Image *image,QuantumInfo *quantum_info,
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

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    q=PopCharPixel((unsigned char) ((ssize_t) GetPixelIndex(image,p)),q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportFloat16BitIndexQuantum(const Image *image,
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
    q=PopShortPixel(quantum_info->endian,SinglePrecisionToHalf(
      QuantumScale*(double) GetPixelIndex(image,p)),q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void Export16BitIndexQuantum(const Image *image,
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

  if (quantum_info->format == FloatingPointQuantumFormat)
    {
      ExportFloat16BitIndexQuantum(image,quantum_info,span);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    q=PopShortPixel(quantum_info->endian,(unsigned short)
      GetPixelIndex(image,p),q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
