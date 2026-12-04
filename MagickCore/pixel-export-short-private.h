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

  MagickCore private image pixel export methods: the ShortPixel
  storage-type exporters, ExportShortBGRPixels to ExportShortPixel;
  included by pixel-export.c only.
*/
#ifndef MAGICKCORE_PIXEL_EXPORT_SHORT_PRIVATE_H
#define MAGICKCORE_PIXEL_EXPORT_SHORT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void *ExportShortBGRPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned short
    *magick_restrict q = (unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToShort(GetPixelBlue(image,p));
    *q++=ScaleQuantumToShort(GetPixelGreen(image,p));
    *q++=ScaleQuantumToShort(GetPixelRed(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportShortBGRAPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned short
    *magick_restrict q = (unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToShort(GetPixelBlue(image,p));
    *q++=ScaleQuantumToShort(GetPixelGreen(image,p));
    *q++=ScaleQuantumToShort(GetPixelRed(image,p));
    *q++=ScaleQuantumToShort(GetPixelAlpha(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportShortBGRPPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned short
    *magick_restrict q = (unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToShort(GetPixelBlue(image,p));
    *q++=ScaleQuantumToShort(GetPixelGreen(image,p));
    *q++=ScaleQuantumToShort(GetPixelRed(image,p));
    *q++=0;
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportShortIPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned short
    *magick_restrict q = (unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToShort(ClampToQuantum(GetPixelIntensity(image,p)));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportShortRGBPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned short
    *magick_restrict q = (unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToShort(GetPixelRed(image,p));
    *q++=ScaleQuantumToShort(GetPixelGreen(image,p));
    *q++=ScaleQuantumToShort(GetPixelBlue(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportShortRGBAPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned short
    *magick_restrict q = (unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToShort(GetPixelRed(image,p));
    *q++=ScaleQuantumToShort(GetPixelGreen(image,p));
    *q++=ScaleQuantumToShort(GetPixelBlue(image,p));
    *q++=ScaleQuantumToShort(GetPixelAlpha(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportShortRGBPPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned short
    *magick_restrict q = (unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToShort(GetPixelRed(image,p));
    *q++=ScaleQuantumToShort(GetPixelGreen(image,p));
    *q++=ScaleQuantumToShort(GetPixelBlue(image,p));
    *q++=0;
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void ExportShortAlphaIndexQuantum(const Image *image,
  const QuantumType quantum,const Quantum *magick_restrict p,
  unsigned short *magick_restrict q)
{
  switch (quantum)
  {
    case AlphaQuantum:
    {
      *q=ScaleQuantumToShort(GetPixelAlpha(image,p));
      break;
    }
    case OpacityQuantum:
    {
      *q=ScaleQuantumToShort(GetPixelAlpha(image,p));
      break;
    }
    case BlackQuantum:
    {
      if (image->colorspace == CMYKColorspace)
        *q=ScaleQuantumToShort(GetPixelBlack(image,p));
      break;
    }
    case IndexQuantum:
    {
      *q=ScaleQuantumToShort(ClampToQuantum(GetPixelIntensity(image,p)));
      break;
    }
    default:
      break;
  }
}

static void ExportShortQuantum(const Image *image,const QuantumType quantum,
  const Quantum *magick_restrict p,unsigned short *magick_restrict q)
{
  switch (quantum)
  {
    case RedQuantum:
    case CyanQuantum:
    {
      *q=ScaleQuantumToShort(GetPixelRed(image,p));
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      *q=ScaleQuantumToShort(GetPixelGreen(image,p));
      break;
    }
    case BlueQuantum:
    case YellowQuantum:
    {
      *q=ScaleQuantumToShort(GetPixelBlue(image,p));
      break;
    }
    default:
    {
      ExportShortAlphaIndexQuantum(image,quantum,p,q);
      break;
    }
  }
}

static void *ExportShortMapRow(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  unsigned short
    *magick_restrict q = (unsigned short *) pixels;

  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const QuantumType
    *quantum_map = row->quantum_map;

  const size_t
    length = row->length;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    ssize_t
      i;

    for (i=0; i < (ssize_t) length; i++)
    {
      *q=0;
      ExportShortQuantum(image,quantum_map[i],p,q);
      q++;
    }
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static MagickBooleanType ExportShortPixel(const Image *image,
  const RectangleInfo *roi,const ExportPixelBuffer *buffer,
  ExceptionInfo *exception)
{
  const char
    *magick_restrict map = buffer->map;

  const QuantumType
    *quantum_map = buffer->quantum_map;

  void
    *pixels = buffer->pixels;

  ExportRowInfo
    row;

  row.image=image;
  row.roi=roi;
  row.quantum_map=quantum_map;
  if (LocaleCompare(map,"BGR") == 0)
    return(ExportPixelRows(&row,ExportShortBGRPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRA") == 0)
    return(ExportPixelRows(&row,ExportShortBGRAPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRP") == 0)
    return(ExportPixelRows(&row,ExportShortBGRPPixels,pixels,
      exception));
  if (LocaleCompare(map,"I") == 0)
    return(ExportPixelRows(&row,ExportShortIPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGB") == 0)
    return(ExportPixelRows(&row,ExportShortRGBPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBA") == 0)
    return(ExportPixelRows(&row,ExportShortRGBAPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBP") == 0)
    return(ExportPixelRows(&row,ExportShortRGBPPixels,pixels,
      exception));
  row.length=strlen(map);
  return(ExportPixelRows(&row,ExportShortMapRow,pixels,exception));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
