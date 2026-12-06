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

  MagickCore private quantum import methods: GetGrayBitQuantum to
  Import4BitGrayAlphaQuantum; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_GRAYALPHA_1BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_GRAYALPHA_1BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline Quantum GetGrayBitQuantum(const unsigned char pixel)
{
  return(pixel == 0 ? 0 : QuantumRange);
}

static inline Quantum GetInverseGrayBitQuantum(const unsigned char pixel)
{
  return(pixel != 0 ? 0 : QuantumRange);
}

static inline int GetInverseGrayBit(const unsigned char octet,
  const ssize_t bit)
{
  return(((octet) & (1 << (7-bit))) != 0 ? 0x00 : 0x01);
}

static void ImportGrayAlphaOctet(const Image *image,
  const unsigned char *magick_restrict p,ssize_t *bit,
  Quantum *magick_restrict *q)
{
  unsigned char
    pixel;

  for ((*bit)=0; (*bit) < 8; (*bit)+=2)
  {
    pixel=(unsigned char) GetInverseGrayBit(*p,(*bit));
    SetPixelGray(image,(Quantum) GetGrayBitQuantum(pixel),(*q));
    SetPixelAlpha(image,GetAlphaBitQuantum(*p,(*bit)),(*q));
    (*q)+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import1BitGrayAlphaQuantum(const Image *image,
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

  ssize_t
    bit;

  unsigned char
    pixel;

  bit=0;
  for (x=((ssize_t) number_pixels-3); x > 0; x-=4)
  {
    ImportGrayAlphaOctet(image,p,&bit,&q);
    p++;
  }
  if ((number_pixels % 4) != 0)
    for (bit=3; bit >= (ssize_t) (4-(number_pixels % 4)); bit-=2)
    {
      pixel=(unsigned char) GetInverseGrayBit(*p,bit);
      SetPixelGray(image,(Quantum) GetInverseGrayBitQuantum(pixel),q);
      SetPixelAlpha(image,GetAlphaBitQuantum(*p,bit),q);
      q+=(ptrdiff_t) GetPixelChannels(image);
    }
  if (bit != 0)
    p++;
}

static void Import4BitGrayAlphaQuantum(const Image *image,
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

  unsigned char
    pixel;

  range=GetQuantumRange(quantum_info->depth);
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=(unsigned char) ((*p >> 4) & 0xf);
    SetPixelGray(image,ScaleAnyToQuantum(pixel,range),q);
    pixel=(unsigned char) ((*p) & 0xf);
    SetPixelAlpha(image,ScaleAnyToQuantum(pixel,range),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
