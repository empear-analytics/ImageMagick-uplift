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

  MagickCore private quantum import methods: ImportPixelChannel to
  ImportUnpacked10BitBGRQuantum; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_BGR_UNPACKED12BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_BGR_UNPACKED12BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void ImportPixelChannel(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span,PixelChannel channel)
{
  Quantum
    *magick_restrict q = span->q;

  q+=(ptrdiff_t) image->channel_map[channel].offset;
  switch (quantum_info->depth)
  {
    case 8:
    {
      Import8BitPixelChannel(image,quantum_info,span,q);
      break;
    }
    case 16:
    {
      Import16BitPixelChannel(image,quantum_info,span,q);
      break;
    }
    case 32:
    {
      Import32BitPixelChannel(image,quantum_info,span,q);
      break;
    }
    default:
    {
      ImportOtherDepthPixelChannel(image,quantum_info,span,q);
      break;
    }
  }
}

static void ImportAlphaQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span,ExceptionInfo *exception)
{
  if (image->alpha_trait == UndefinedPixelTrait)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
        "ImageDoesNotHaveAnAlphaChannel","`%s'",image->filename);
      return;
    }
  ImportPixelChannel(image,quantum_info,span,AlphaPixelChannel);
}

static Quantum *ImportUnpacked12BitSample(const Unpacked12BitScale *scale,
  const ssize_t index,const unsigned short pixel,Quantum *magick_restrict q)
{
  const Image
    *image = scale->image;

  const QuantumAny
    range = scale->range;

  switch (index % 3)
  {
    default:
    case 0:
    {
      SetPixelRed(image,ScaleAnyToQuantum((QuantumAny) (pixel >> 4),
        range),q);
      break;
    }
    case 1:
    {
      SetPixelGreen(image,ScaleAnyToQuantum((QuantumAny) (pixel >> 4),
        range),q);
      break;
    }
    case 2:
    {
      SetPixelBlue(image,ScaleAnyToQuantum((QuantumAny) (pixel >> 4),
        range),q);
      q+=(ptrdiff_t) GetPixelChannels(image);
      break;
    }
  }
  return(q);
}

static void ImportUnpacked12BitBGRQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,QuantumAny range)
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

  unsigned short
    pixel;

  const Unpacked12BitScale
    scale = { image, range };

  for (x=0; x < (ssize_t) (3*number_pixels-1); x+=2)
  {
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    q=ImportUnpacked12BitSample(&scale,x,pixel,q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    q=ImportUnpacked12BitSample(&scale,x+1,pixel,q);
    p+=(ptrdiff_t) quantum_info->pad;
  }
  for (bit=0; bit < (ssize_t) (3*number_pixels % 2); bit++)
  {
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    q=ImportUnpacked12BitSample(&scale,x+bit,pixel,q);
    p+=(ptrdiff_t) quantum_info->pad;
  }
  if (bit != 0)
    p++;
}

static void ImportPacked12BitBGRQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,QuantumAny range)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    x;

  unsigned int
    pixel;

  if (quantum_info->quantum == 32U)
    {
      for (x=0; x < (ssize_t) number_pixels; x++)
      {
        p=PushQuantumLongPixel(quantum_info,p,&pixel);
        SetPixelBlue(image,ScaleAnyToQuantum(pixel,range),q);
        p=PushQuantumLongPixel(quantum_info,p,&pixel);
        SetPixelGreen(image,ScaleAnyToQuantum(pixel,range),q);
        p=PushQuantumLongPixel(quantum_info,p,&pixel);
        SetPixelRed(image,ScaleAnyToQuantum(pixel,range),q);
        q+=(ptrdiff_t) GetPixelChannels(image);
      }
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelBlue(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelGreen(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelRed(image,ScaleAnyToQuantum(pixel,range),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import12BitBGRQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  QuantumAny
    range;

  range=GetQuantumRange(quantum_info->depth);
  if (quantum_info->pack == MagickFalse)
    {
      ImportUnpacked12BitBGRQuantum(image,quantum_info,span,range);
      return;
    }
  else
    {
      ImportPacked12BitBGRQuantum(image,quantum_info,span,range);
      return;
    }
}

static void ImportUnpacked10BitBGRQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,QuantumAny range)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    x;

  unsigned int
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushLongPixel(quantum_info->endian,p,&pixel);
    SetPixelRed(image,ScaleAnyToQuantum((pixel >> 22) & 0x3ff,range),q);
    SetPixelGreen(image,ScaleAnyToQuantum((pixel >> 12) & 0x3ff,range),
      q);
    SetPixelBlue(image,ScaleAnyToQuantum((pixel >> 2) & 0x3ff,range),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
