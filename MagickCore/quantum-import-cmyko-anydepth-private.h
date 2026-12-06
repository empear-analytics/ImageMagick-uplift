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

  MagickCore private quantum import methods: ImportAnyDepthCMYKOQuantum to
  ImportUnpacked10BitGrayQuantum; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_CMYKO_ANYDEPTH_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_CMYKO_ANYDEPTH_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void ImportAnyDepthCMYKOQuantum(const Image *image,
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
    SetPixelRed(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelGreen(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelBlue(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelBlack(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelOpacity(image,ScaleAnyToQuantum(pixel,range),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportOtherDepthCMYKOQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  switch (quantum_info->depth)
  {
    case 24:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import24BitFloatCMYKOQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import64BitFloatCMYKOQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ImportAnyDepthCMYKOQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void ImportCMYKOQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span,ExceptionInfo *exception)
{
  if (image->colorspace != CMYKColorspace)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
        "ColorSeparatedImageRequired","`%s'",image->filename);
      return;
    }
  switch (quantum_info->depth)
  {
    case 8:
    {
      Import8BitCMYKOQuantum(image,quantum_info,span);
      break;
    }
    case 16:
    {
      Import16BitCMYKOQuantum(image,quantum_info,span);
      break;
    }
    case 32:
    {
      Import32BitCMYKOQuantum(image,quantum_info,span);
      break;
    }
    default:
    {
      ImportOtherDepthCMYKOQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void Import1BitGrayQuantum(const Image *image,QuantumInfo *quantum_info,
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

  Quantum
    black,
    white;

  black=(Quantum) 0;
  white=QuantumRange;
  if (quantum_info->min_is_white != MagickFalse)
    {
      black=QuantumRange;
      white=(Quantum) 0;
    }
  for (x=0; x < ((ssize_t) number_pixels-7); x+=8)
  {
    for (bit=0; bit < 8; bit++)
    {
      SetPixelGray(image,((*p) & (1 << (7-bit))) == 0 ? black : white,q);
      q+=(ptrdiff_t) GetPixelChannels(image);
    }
    p++;
  }
  for (bit=0; bit < (ssize_t) (number_pixels % 8); bit++)
  {
    SetPixelGray(image,((*p) & (0x01 << (7-bit))) == 0 ? black : white,q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  if (bit != 0)
    p++;
}

static void Import4BitGrayQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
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

  ssize_t
    bit;

  unsigned char
    pixel;

  range=GetQuantumRange(quantum_info->depth);
  for (x=0; x < ((ssize_t) number_pixels-1); x+=2)
  {
    pixel=(unsigned char) ((*p >> 4) & 0xf);
    SetPixelGray(image,ScaleAnyToQuantum(pixel,range),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
    pixel=(unsigned char) ((*p) & 0xf);
    SetPixelGray(image,ScaleAnyToQuantum(pixel,range),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  for (bit=0; bit < (ssize_t) (number_pixels % 2); bit++)
  {
    pixel=(unsigned char) (*p++ >> 4);
    SetPixelGray(image,ScaleAnyToQuantum(pixel,range),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportUnpacked10BitGrayQuantum(const QuantumImporter *importer,
  const QuantumPixelSpan *span,QuantumAny range,unsigned int pixel)
{
  const Image
    *image = importer->image;

  QuantumInfo
    *const quantum_info = importer->quantum_info;

  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    x;

  if (image->endian == LSBEndian)
    {
      for (x=0; x < ((ssize_t) number_pixels-2); x+=3)
      {
        p=PushLongPixel(quantum_info->endian,p,&pixel);
        SetPixelGray(image,ScaleAnyToQuantum((pixel >> 22) & 0x3ff,range),q);
        q+=(ptrdiff_t) GetPixelChannels(image);
        SetPixelGray(image,ScaleAnyToQuantum((pixel >> 12) & 0x3ff,range),q);
        q+=(ptrdiff_t) GetPixelChannels(image);
        SetPixelGray(image,ScaleAnyToQuantum((pixel >> 2) & 0x3ff,range),q);
        p+=(ptrdiff_t) quantum_info->pad;
        q+=(ptrdiff_t) GetPixelChannels(image);
      }
      if (x++ < ((ssize_t) number_pixels-1))
        {
          p=PushLongPixel(quantum_info->endian,p,&pixel);
          SetPixelGray(image,ScaleAnyToQuantum((pixel >> 22) & 0x3ff,range),q);
          q+=(ptrdiff_t) GetPixelChannels(image);
        }
      if (x++ < (ssize_t) number_pixels)
        {
          SetPixelGray(image,ScaleAnyToQuantum((pixel >> 12) & 0x3ff,range),q);
          q+=(ptrdiff_t) GetPixelChannels(image);
        }
      return;
    }
  for (x=0; x < ((ssize_t) number_pixels-2); x+=3)
  {
    p=PushLongPixel(quantum_info->endian,p,&pixel);
    SetPixelGray(image,ScaleAnyToQuantum((pixel >> 2) & 0x3ff,range),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
    SetPixelGray(image,ScaleAnyToQuantum((pixel >> 12) & 0x3ff,range),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
    SetPixelGray(image,ScaleAnyToQuantum((pixel >> 22) & 0x3ff,range),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  if (x++ < ((ssize_t) number_pixels-1))
    {
      p=PushLongPixel(quantum_info->endian,p,&pixel);
      SetPixelGray(image,ScaleAnyToQuantum((pixel >> 2) & 0x3ff,range),q);
      q+=(ptrdiff_t) GetPixelChannels(image);
    }
  if (x++ < (ssize_t) number_pixels)
    {
      SetPixelGray(image,ScaleAnyToQuantum((pixel >> 12) & 0x3ff,range),q);
      q+=(ptrdiff_t) GetPixelChannels(image);
    }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
