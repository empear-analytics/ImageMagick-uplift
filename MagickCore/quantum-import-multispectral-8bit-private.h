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

  MagickCore private quantum import methods: Import8BitMultispectralQuantum
  to ImportMultispectralQuantum; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_MULTISPECTRAL_8BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_MULTISPECTRAL_8BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void Import8BitMultispectralQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    i,
    x;

  unsigned char
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    for (i=0; i < (ssize_t) GetImageChannels(image); i++)
    {
      p=PushCharPixel(p,&pixel);
      q[i]=ScaleCharToQuantum(pixel);
    }
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import24BitFloatMultispectralQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    i,
    x;

  float
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    for (i=0; i < (ssize_t) GetImageChannels(image); i++)
    {
      p=PushQuantumFloat24Pixel(quantum_info,p,&pixel);
      q[i]=ClampToQuantum(pixel);
    }
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import64BitFloatMultispectralQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    i,
    x;

  double
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    for (i=0; i < (ssize_t) GetImageChannels(image); i++)
    {
      p=PushDoublePixel(quantum_info,p,&pixel);
      q[i]=ClampToQuantum(pixel);
    }
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportAnyDepthMultispectralQuantum(const Image *image,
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
    i,
    x;

  unsigned int
    pixel = 0;

  range=GetQuantumRange(quantum_info->depth);
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    for (i=0; i < (ssize_t) GetImageChannels(image); i++)
    {
      p=PushQuantumPixel(quantum_info,p,&pixel);
      q[i]=ScaleAnyToQuantum(pixel,range);
    }
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportOtherDepthMultispectralQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  switch (quantum_info->depth)
  {
    case 24:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import24BitFloatMultispectralQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import64BitFloatMultispectralQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ImportAnyDepthMultispectralQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void ImportMultispectralQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span,ExceptionInfo *exception)
{
  if (image->number_meta_channels == 0)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
        "MultispectralImageRequired","`%s'",image->filename);
      return;
    }
  if (quantum_info->meta_channel != 0)
    {
      ImportPixelChannel(image,quantum_info,span,
        (PixelChannel) (MetaPixelChannels+quantum_info->meta_channel-1));
      return;
    }
  switch (quantum_info->depth)
  {
    case 8:
    {
      Import8BitMultispectralQuantum(image,quantum_info,span);
      break;
    }
    case 16:
    {
      Import16BitMultispectralQuantum(image,quantum_info,span);
      break;
    }
    case 32:
    {
      Import32BitMultispectralQuantum(image,quantum_info,span);
      break;
    }
    default:
    {
      ImportOtherDepthMultispectralQuantum(image,quantum_info,span);
      break;
    }
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
