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

  MagickCore private quantum import methods: Import4BitIndexQuantum to
  Import32BitIndexQuantum; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_INDEX_4BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_INDEX_4BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static MagickBooleanType Import4BitIndexQuantum(const Image *image,
  const QuantumPixelSpan *span)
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

  for (x=0; x < ((ssize_t) number_pixels-1); x+=2)
  {
    pixel=(unsigned char) ((*p >> 4) & 0xf);
    SetPixelIndex(image,PushColormapIndex(image,pixel,&range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
    pixel=(unsigned char) ((*p) & 0xf);
    SetPixelIndex(image,PushColormapIndex(image,pixel,&range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  for (bit=0; bit < (ssize_t) (number_pixels % 2); bit++)
  {
    pixel=(unsigned char) ((*p++ >> 4) & 0xf);
    SetPixelIndex(image,PushColormapIndex(image,pixel,&range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType Import8BitIndexQuantum(const Image *image,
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
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType Import16BitIndexQuantum(const Image *image,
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
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType ImportFloat32BitIndexQuantum(const Image *image,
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
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType ImportInteger32BitIndexQuantum(const Image *image,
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

  unsigned int
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushLongPixel(quantum_info->endian,p,&pixel);
    SetPixelIndex(image,PushColormapIndex(image,pixel,
      &range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType Import32BitIndexQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  if (quantum_info->format == FloatingPointQuantumFormat)
    return(ImportFloat32BitIndexQuantum(image,quantum_info,span));
  return(ImportInteger32BitIndexQuantum(image,quantum_info,span));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
