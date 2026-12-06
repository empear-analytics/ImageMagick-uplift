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

  MagickCore private quantum export methods: Get1BitAboveSample to
  ExportFloat16BitGrayAlphaQuantum; included by quantum-export.c only.
*/
#ifndef MAGICKCORE_QUANTUM_EXPORT_GRAYALPHA_1BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_EXPORT_GRAYALPHA_1BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline int Get1BitAboveSample(const Image *image,
  const Quantum *magick_restrict p,const BilevelThreshold *bilevel)
{
  const double
    threshold = bilevel->threshold;

  const unsigned char
    black = bilevel->black,
    white = bilevel->white;

  return(GetPixelLuma(image,p) > threshold ? black : white);
}

static inline int Get1BitOpaqueSample(const Image *image,
  const Quantum *magick_restrict p)
{
  unsigned char
    pixel;

  pixel=(unsigned char) (GetPixelAlpha(image,p) == OpaqueAlpha ?
    0x00 : 0x01);
  return((int) pixel != 0 ? 0x00 : 0x01);
}

static void Export1BitGrayAlphaQuantum(const Image *image,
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
  for (x=((ssize_t) number_pixels-3); x > 0; x-=4)
  {
    *q='\0';
    *q|=Get1BitAboveSample(image,p,&bilevel) << 7;
    *q|=Get1BitOpaqueSample(image,p) << 6;
    p+=(ptrdiff_t) GetPixelChannels(image);
    *q|=Get1BitAboveSample(image,p,&bilevel) << 5;
    *q|=Get1BitOpaqueSample(image,p) << 4;
    p+=(ptrdiff_t) GetPixelChannels(image);
    *q|=Get1BitAboveSample(image,p,&bilevel) << 3;
    *q|=Get1BitOpaqueSample(image,p) << 2;
    p+=(ptrdiff_t) GetPixelChannels(image);
    *q|=Get1BitAboveSample(image,p,&bilevel) << 1;
    *q|=Get1BitOpaqueSample(image,p) << 0;
    p+=(ptrdiff_t) GetPixelChannels(image);
    q++;
  }
  if ((number_pixels % 4) != 0)
    {
      *q='\0';
      for (bit=0; bit <= (ssize_t) (number_pixels % 4); bit+=2)
      {
        *q|=Get1BitAboveSample(image,p,&bilevel) <<
          (7-bit);
        *q|=Get1BitOpaqueSample(image,p) << (unsigned char)
          (7-bit-1);
        p+=(ptrdiff_t) GetPixelChannels(image);
      }
      q++;
    }
}

static void Export4BitGrayAlphaQuantum(const Image *image,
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

  for (x=0; x < (ssize_t) number_pixels ; x++)
  {
    pixel=ScaleQuantumToChar(ClampToQuantum(GetPixelLuma(image,p)));
    *q=(((pixel >> 4) & 0xf) << 4);
    pixel=(unsigned char) (16.0*QuantumScale*(double)
      GetPixelAlpha(image,p)+0.5);
    *q|=pixel & 0xf;
    p+=(ptrdiff_t) GetPixelChannels(image);
    q++;
  }
}

static void Export8BitGrayAlphaQuantum(const Image *image,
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

  unsigned char
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=ScaleQuantumToChar(ClampToQuantum(GetPixelLuma(image,p)));
    q=PopCharPixel(pixel,q);
    pixel=ScaleQuantumToChar(GetPixelAlpha(image,p));
    q=PopCharPixel(pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportFloat16BitGrayAlphaQuantum(const Image *image,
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
      GetPixelLuma(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    pixel=SinglePrecisionToHalf(QuantumScale*(double)
      GetPixelAlpha(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
