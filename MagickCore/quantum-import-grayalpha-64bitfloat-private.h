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

  MagickCore private quantum import methods: Import64BitFloatGrayAlphaQuantum
  to Import1BitIndexQuantum; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_GRAYALPHA_64BITFLOAT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_GRAYALPHA_64BITFLOAT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void Import64BitFloatGrayAlphaQuantum(const Image *image,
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

  double
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushDoublePixel(quantum_info,p,&pixel);
    SetPixelGray(image,ClampToQuantum(pixel),q);
    p=PushDoublePixel(quantum_info,p,&pixel);
    SetPixelAlpha(image,ClampToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportAnyDepthGrayAlphaQuantum(const Image *image,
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
    SetPixelGray(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelAlpha(image,ScaleAnyToQuantum(pixel,range),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportOtherDepthGrayAlphaQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  switch (quantum_info->depth)
  {
    case 32:
    {
      Import32BitGrayAlphaQuantum(image,quantum_info,span);
      break;
    }
    case 24:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import24BitFloatGrayAlphaQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import64BitFloatGrayAlphaQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ImportAnyDepthGrayAlphaQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void ImportGrayAlphaQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  switch (quantum_info->depth)
  {
    case 1:
    {
      Import1BitGrayAlphaQuantum(image,span);
      break;
    }
    case 4:
    {
      Import4BitGrayAlphaQuantum(image,quantum_info,span);
      break;
    }
    case 8:
    {
      Import8BitGrayAlphaQuantum(image,quantum_info,span);
      break;
    }
    case 10:
    {
      Import10BitGrayAlphaQuantum(image,quantum_info,span);
      break;
    }
    case 12:
    {
      Import12BitGrayAlphaQuantum(image,quantum_info,span);
      break;
    }
    case 16:
    {
      Import16BitGrayAlphaQuantum(image,quantum_info,span);
      break;
    }
    default:
    {
      ImportOtherDepthGrayAlphaQuantum(image,quantum_info,span);
      break;
    }
  }
}

static inline unsigned char GetColormapBit(const QuantumInfo *quantum_info,
  const unsigned char *magick_restrict p,const ssize_t bit)
{
  unsigned char
    pixel;

  if (quantum_info->min_is_white == MagickFalse)
    pixel=(unsigned char) (((*p) & (1 << (7-bit))) == 0 ? 0x00 : 0x01);
  else
    pixel=(unsigned char) (((*p) & (1 << (7-bit))) != 0 ? 0x00 : 0x01);
  return(pixel);
}

static MagickBooleanType Import1BitIndexQuantum(const Image *image,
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

  ssize_t
    bit;

  unsigned char
    pixel;

  for (x=0; x < ((ssize_t) number_pixels-7); x+=8)
  {
    for (bit=0; bit < 8; bit++)
    {
      pixel=GetColormapBit(quantum_info,p,bit);
      SetPixelIndex(image,PushColormapIndex(image,pixel,&range_exception),
        q);
      SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
        GetPixelIndex(image,q),q);
      q+=(ptrdiff_t) GetPixelChannels(image);
    }
    p++;
  }
  for (bit=0; bit < (ssize_t) (number_pixels % 8); bit++)
  {
    pixel=GetColormapBit(quantum_info,p,bit);
    SetPixelIndex(image,PushColormapIndex(image,pixel,&range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
