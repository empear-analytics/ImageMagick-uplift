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

  MagickCore private quantum import methods: ImportIndexAlphaOctet to
  ImportFloat32BitIndexAlphaQuantum; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_INDEXALPHA_1BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_INDEXALPHA_1BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static Quantum *ImportIndexAlphaOctet(const Image *image,
  QuantumInfo *quantum_info,const unsigned char *magick_restrict p,
  Quantum *magick_restrict q)
{
  ssize_t
    bit;

  unsigned char
    pixel;

  for (bit=0; bit < 8; bit+=2)
  {
    pixel=GetColormapBit(quantum_info,p,bit);
    SetPixelGray(image,(Quantum) GetGrayBitQuantum(pixel),q);
    SetPixelAlpha(image,GetAlphaBitQuantum(*p,bit),q);
    SetPixelIndex(image,(Quantum) GetIndexBit(pixel),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void Import1BitIndexAlphaQuantum(const Image *image,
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

  ssize_t
    bit;

  unsigned char
    pixel;

  for (x=((ssize_t) number_pixels-3); x > 0; x-=4)
  {
    q=ImportIndexAlphaOctet(image,quantum_info,p,q);
  }
  if ((number_pixels % 4) != 0)
    for (bit=3; bit >= (ssize_t) (4-(number_pixels % 4)); bit-=2)
    {
      pixel=GetColormapBit(quantum_info,p,bit);
      SetPixelIndex(image,(Quantum) GetIndexBit(pixel),q);
      SetPixelGray(image,(Quantum) GetGrayBitQuantum(pixel),q);
      SetPixelAlpha(image,GetAlphaBitQuantum(*p,bit),q);
      q+=(ptrdiff_t) GetPixelChannels(image);
    }
}

static MagickBooleanType Import4BitIndexAlphaQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  MagickBooleanType
    range_exception = MagickFalse;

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
    SetPixelIndex(image,PushColormapIndex(image,pixel,&range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    pixel=(unsigned char) ((*p) & 0xf);
    SetPixelAlpha(image,ScaleAnyToQuantum(pixel,range),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType Import8BitIndexAlphaQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  MagickBooleanType
    range_exception = MagickFalse;

  ssize_t
    x;

  unsigned char
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushCharPixel(p,&pixel);
    SetPixelIndex(image,PushColormapIndex(image,pixel,&range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    p=PushCharPixel(p,&pixel);
    SetPixelAlpha(image,ScaleCharToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType Import16BitIndexAlphaQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  MagickBooleanType
    range_exception = MagickFalse;

  ssize_t
    x;

  unsigned short
    pixel;

  if (quantum_info->format == FloatingPointQuantumFormat)
    {
      for (x=0; x < (ssize_t) number_pixels; x++)
      {
        p=PushShortPixel(quantum_info->endian,p,&pixel);
        SetPixelIndex(image,PushColormapIndex(image,(size_t)
          ClampToQuantum((double) QuantumRange*(double)
          HalfToSinglePrecision(pixel)),&range_exception),q);
        SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
          GetPixelIndex(image,q),q);
        p=PushShortPixel(quantum_info->endian,p,&pixel);
        SetPixelAlpha(image,ClampToQuantum((double) QuantumRange*(double)
          HalfToSinglePrecision(pixel)),q);
        p+=(ptrdiff_t) quantum_info->pad;
        q+=(ptrdiff_t) GetPixelChannels(image);
      }
      return(range_exception);
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelIndex(image,PushColormapIndex(image,pixel,&range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelAlpha(image,ScaleShortToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType ImportFloat32BitIndexAlphaQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  MagickBooleanType
    range_exception = MagickFalse;

  ssize_t
    x;

  float
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushQuantumFloatPixel(quantum_info,p,&pixel);
    SetPixelIndex(image,PushColormapIndex(image,(size_t)
      ClampToQuantum(pixel),&range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    p=PushQuantumFloatPixel(quantum_info,p,&pixel);
    SetPixelAlpha(image,ClampToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
