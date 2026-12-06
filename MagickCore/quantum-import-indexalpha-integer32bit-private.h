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

  MagickCore private quantum import methods:
  ImportInteger32BitIndexAlphaQuantum to ImportOtherDepthIndexAlphaQuantum;
  included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_INDEXALPHA_INTEGER32BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_INDEXALPHA_INTEGER32BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static MagickBooleanType ImportInteger32BitIndexAlphaQuantum(const Image *image,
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
    p=PushLongPixel(quantum_info->endian,p,&pixel);
    SetPixelAlpha(image,ScaleLongToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType Import32BitIndexAlphaQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  if (quantum_info->format == FloatingPointQuantumFormat)
    return(ImportFloat32BitIndexAlphaQuantum(image,quantum_info,span));
  return(ImportInteger32BitIndexAlphaQuantum(image,quantum_info,span));
}

static MagickBooleanType Import24BitFloatIndexAlphaQuantum(const Image *image,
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
    p=PushQuantumFloat24Pixel(quantum_info,p,&pixel);
    SetPixelIndex(image,PushColormapIndex(image,(size_t)
      ClampToQuantum(pixel),&range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    p=PushQuantumFloat24Pixel(quantum_info,p,&pixel);
    SetPixelAlpha(image,ClampToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType Import64BitFloatIndexAlphaQuantum(const Image *image,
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

  double
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushDoublePixel(quantum_info,p,&pixel);
    SetPixelIndex(image,PushColormapIndex(image,(size_t)
      ClampToQuantum(pixel),&range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    p=PushDoublePixel(quantum_info,p,&pixel);
    SetPixelAlpha(image,ClampToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType ImportAnyDepthIndexAlphaQuantum(const Image *image,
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

  unsigned int
    pixel;

  range=GetQuantumRange(quantum_info->depth);
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelIndex(image,PushColormapIndex(image,pixel,&range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelAlpha(image,ScaleAnyToQuantum(pixel,range),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static void ImportOtherDepthIndexAlphaQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,
  MagickBooleanType *range_exception)
{
  switch (quantum_info->depth)
  {
    case 32:
    {
      *range_exception=Import32BitIndexAlphaQuantum(image,quantum_info,span);
      break;
    }
    case 24:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          *range_exception=Import24BitFloatIndexAlphaQuantum(image,quantum_info,
            span);
          break;
        }
      magick_fallthrough;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          *range_exception=Import64BitFloatIndexAlphaQuantum(image,quantum_info,
            span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      *range_exception=ImportAnyDepthIndexAlphaQuantum(image,quantum_info,span);
      break;
    }
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
