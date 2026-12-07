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

  MagickCore private quantum import methods: Import24BitFloatIndexQuantum to
  GetIndexBit; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_INDEX_24BITFLOAT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_INDEX_24BITFLOAT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static MagickBooleanType Import24BitFloatIndexQuantum(const Image *image,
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
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType Import64BitFloatIndexQuantum(const Image *image,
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
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static MagickBooleanType ImportAnyDepthIndexQuantum(const Image *image,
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
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelIndex(image,PushColormapIndex(image,pixel,&range_exception),q);
    SetPixelViaPixelInfo(image,image->colormap+(ssize_t)
      GetPixelIndex(image,q),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(range_exception);
}

static void ImportOtherDepthIndexQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,
  MagickBooleanType *range_exception)
{
  switch (quantum_info->depth)
  {
    case 32:
    {
      *range_exception=Import32BitIndexQuantum(image,quantum_info,span);
      break;
    }
    case 24:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          *range_exception=Import24BitFloatIndexQuantum(image,quantum_info,
            span);
          break;
        }
      magick_fallthrough;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          *range_exception=Import64BitFloatIndexQuantum(image,quantum_info,
            span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      *range_exception=ImportAnyDepthIndexQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void ImportIndexQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span,ExceptionInfo *exception)
{
  MagickBooleanType
    range_exception;

  if (image->storage_class != PseudoClass)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
        "ColormappedImageRequired","`%s'",image->filename);
      return;
    }
  range_exception=MagickFalse;
  switch (quantum_info->depth)
  {
    case 1:
    {
      range_exception=Import1BitIndexQuantum(image,quantum_info,span);
      break;
    }
    case 4:
    {
      range_exception=Import4BitIndexQuantum(image,span);
      break;
    }
    case 8:
    {
      range_exception=Import8BitIndexQuantum(image,quantum_info,span);
      break;
    }
    case 16:
    {
      range_exception=Import16BitIndexQuantum(image,quantum_info,span);
      break;
    }
    default:
    {
      ImportOtherDepthIndexQuantum(image,quantum_info,span,&range_exception);
      break;
    }
  }
  if (range_exception != MagickFalse)
    (void) ThrowMagickException(exception,GetMagickModule(),CorruptImageError,
      "InvalidColormapIndex","`%s'",image->filename);
}

static inline int GetIndexBit(const unsigned char pixel)
{
  return(pixel == 0 ? 0 : 1);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
