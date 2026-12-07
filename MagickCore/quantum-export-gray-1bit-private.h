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

  MagickCore private quantum export methods: Get1BitBelowSample to
  Export10BitGrayQuantum; included by quantum-export.c only.
*/
#ifndef MAGICKCORE_QUANTUM_EXPORT_GRAY_1BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_EXPORT_GRAY_1BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline int Get1BitBelowSample(const Image *image,
  const Quantum *magick_restrict p,const BilevelThreshold *bilevel)
{
  const double
    threshold = bilevel->threshold;

  const unsigned char
    black = bilevel->black,
    white = bilevel->white;

  return(GetPixelLuma(image,p) < threshold ? black : white);
}

static void Export1BitGrayQuantum(const Image *image,QuantumInfo *quantum_info,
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

  double
    threshold;

  unsigned char
    black,
    white;

  ssize_t
    bit;

  BilevelThreshold
    bilevel;

  black=0x00;
  white=0x01;
  if (quantum_info->min_is_white != MagickFalse)
    {
      black=0x01;
      white=0x00;
    }
  threshold=(double) QuantumRange/2.0;
  bilevel.threshold=threshold;
  bilevel.black=black;
  bilevel.white=white;
  for (x=((ssize_t) number_pixels-7); x > 0; x-=8)
  {
    *q='\0';
    *q|=Get1BitBelowSample(image,p,&bilevel) << 7;
    p+=(ptrdiff_t) GetPixelChannels(image);
    *q|=Get1BitBelowSample(image,p,&bilevel) << 6;
    p+=(ptrdiff_t) GetPixelChannels(image);
    *q|=Get1BitBelowSample(image,p,&bilevel) << 5;
    p+=(ptrdiff_t) GetPixelChannels(image);
    *q|=Get1BitBelowSample(image,p,&bilevel) << 4;
    p+=(ptrdiff_t) GetPixelChannels(image);
    *q|=Get1BitBelowSample(image,p,&bilevel) << 3;
    p+=(ptrdiff_t) GetPixelChannels(image);
    *q|=Get1BitBelowSample(image,p,&bilevel) << 2;
    p+=(ptrdiff_t) GetPixelChannels(image);
    *q|=Get1BitBelowSample(image,p,&bilevel) << 1;
    p+=(ptrdiff_t) GetPixelChannels(image);
    *q|=Get1BitBelowSample(image,p,&bilevel) << 0;
    p+=(ptrdiff_t) GetPixelChannels(image);
    q++;
  }
  if ((number_pixels % 8) != 0)
    {
      *q='\0';
      for (bit=7; bit >= (ssize_t) (8-(number_pixels % 8)); bit--)
      {
        *q|=Get1BitBelowSample(image,p,&bilevel) << bit;
        p+=(ptrdiff_t) GetPixelChannels(image);
      }
      q++;
    }
}

static void Export4BitGrayQuantum(const Image *image,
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
    pixel=ScaleQuantumToChar(ClampToQuantum(GetPixelLuma(image,p)));
    *q=(((pixel >> 4) & 0xf) << 4);
    p+=(ptrdiff_t) GetPixelChannels(image);
    pixel=ScaleQuantumToChar(ClampToQuantum(GetPixelLuma(image,p)));
    *q|=pixel >> 4;
    p+=(ptrdiff_t) GetPixelChannels(image);
    q++;
  }
  if ((number_pixels % 2) != 0)
    {
      pixel=ScaleQuantumToChar(ClampToQuantum(GetPixelLuma(image,p)));
      *q=(((pixel >> 4) & 0xf) << 4);
      p+=(ptrdiff_t) GetPixelChannels(image);
      q++;
    }
}

static void Export8BitGrayQuantum(const Image *image,QuantumInfo *quantum_info,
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
    pixel=ScaleQuantumToChar(ClampToQuantum(GetPixelLuma(image,p)));
    q=PopCharPixel(pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportUnpacked10BitGrayQuantum(const Image *image,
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

  for (x=0; x < ((ssize_t) number_pixels-2); x+=3)
  {
    pixel=(unsigned int) (ScaleQuantumToAny(ClampToQuantum(
      GetPixelLuma(image,p+2*GetPixelChannels(image))),range) << 22 |
      ScaleQuantumToAny(ClampToQuantum(GetPixelLuma(image,p+
      GetPixelChannels(image))),range) << 12 | ScaleQuantumToAny(
      ClampToQuantum(GetPixelLuma(image,p)),range) << 2);
    q=PopLongPixel(quantum_info->endian,pixel,q);
    p+=(ptrdiff_t) 3*GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
  if (x < (ssize_t) number_pixels)
    {
      pixel=0U;
      if (x++ < ((ssize_t) number_pixels-1))
        pixel|=ScaleQuantumToAny(ClampToQuantum(GetPixelLuma(image,p+
          GetPixelChannels(image))),range) << 12;
      if (x++ < (ssize_t) number_pixels)
        pixel|=ScaleQuantumToAny(ClampToQuantum(GetPixelLuma(image,p)),
          range) << 2;
      q=PopLongPixel(quantum_info->endian,pixel,q);
    }
}

static void Export10BitGrayQuantum(const Image *image,QuantumInfo *quantum_info,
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

  range=GetQuantumRange(quantum_info->depth);
  if (quantum_info->pack == MagickFalse)
    {
      ExportUnpacked10BitGrayQuantum(image,quantum_info,span,range);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(ClampToQuantum(
      GetPixelLuma(image,p)),range),q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
