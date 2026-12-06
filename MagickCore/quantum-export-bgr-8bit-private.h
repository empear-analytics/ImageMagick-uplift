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

  MagickCore private quantum export methods: ExportAnyDepthPixelChannel to
  ExportLong10BitBGRQuantum; included by quantum-export.c only.
*/
#ifndef MAGICKCORE_QUANTUM_EXPORT_BGR_8BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_EXPORT_BGR_8BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void ExportAnyDepthPixelChannel(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,
  const Quantum *magick_restrict p)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  unsigned char
    *magick_restrict q = span->q;

  QuantumAny
    range;

  ssize_t
    x;

  range=GetQuantumRange(quantum_info->depth);
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(*p,range),q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportPixelChannel(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span,PixelChannel channel)
{
  const Quantum
    *magick_restrict p = span->p;

  p+=(ptrdiff_t) image->channel_map[channel].offset;
  switch (quantum_info->depth)
  {
    case 8:
    {
      Export8BitPixelChannel(image,quantum_info,span,p);
      break;
    }
    case 16:
    {
      Export16BitPixelChannel(image,quantum_info,span,p);
      break;
    }
    case 32:
    {
      Export32BitPixelChannel(image,quantum_info,span,p);
      break;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Export64BitFloatPixelChannel(image,quantum_info,span,p);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ExportAnyDepthPixelChannel(image,quantum_info,span,p);
      break;
    }
  }
}

static void ExportAlphaQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span,ExceptionInfo *exception)
{
  if (image->alpha_trait == UndefinedPixelTrait)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
        "ImageDoesNotHaveAnAlphaChannel","`%s'",image->filename);
      return;
    }
  ExportPixelChannel(image,quantum_info,span,AlphaPixelChannel);
}

static void Export8BitBGRQuantum(const Image *image,QuantumInfo *quantum_info,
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

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    q=PopCharPixel(ScaleQuantumToChar(GetPixelBlue(image,p)),q);
    q=PopCharPixel(ScaleQuantumToChar(GetPixelGreen(image,p)),q);
    q=PopCharPixel(ScaleQuantumToChar(GetPixelRed(image,p)),q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportUnpacked10BitBGRQuantum(const Image *image,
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

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=(unsigned int) (
      ScaleQuantumToAny(GetPixelRed(image,p),range) << 22 |
      ScaleQuantumToAny(GetPixelGreen(image,p),range) << 12 |
      ScaleQuantumToAny(GetPixelBlue(image,p),range) << 2);
    q=PopLongPixel(quantum_info->endian,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportLong10BitBGRQuantum(const Image *image,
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

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelRed(image,p),range);
    q=PopQuantumLongPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelGreen(image,p),
      range);
    q=PopQuantumLongPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelBlue(image,p),range);
    q=PopQuantumLongPixel(quantum_info,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
