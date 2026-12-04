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

  MagickCore private image pixel export methods: the LongLongPixel
  storage-type exporters, ExportLongLongBGRPixels to ExportLongLongPixel;
  included by pixel-export.c only.
*/
#ifndef MAGICKCORE_PIXEL_EXPORT_LONGLONG_PRIVATE_H
#define MAGICKCORE_PIXEL_EXPORT_LONGLONG_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void *ExportLongLongBGRPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  MagickSizeType
    *magick_restrict q = (MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLongLong(GetPixelBlue(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelGreen(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelRed(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportLongLongBGRAPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  MagickSizeType
    *magick_restrict q = (MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLongLong(GetPixelBlue(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelGreen(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelRed(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelAlpha(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportLongLongBGRPPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  MagickSizeType
    *magick_restrict q = (MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLongLong(GetPixelBlue(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelGreen(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelRed(image,p));
    *q++=0;
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportLongLongIPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  MagickSizeType
    *magick_restrict q = (MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLongLong(ClampToQuantum(
      GetPixelIntensity(image,p)));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportLongLongRGBPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  MagickSizeType
    *magick_restrict q = (MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLongLong(GetPixelRed(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelGreen(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelBlue(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportLongLongRGBAPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  MagickSizeType
    *magick_restrict q = (MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLongLong(GetPixelRed(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelGreen(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelBlue(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelAlpha(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportLongLongRGBPPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  MagickSizeType
    *magick_restrict q = (MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLongLong(GetPixelRed(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelGreen(image,p));
    *q++=ScaleQuantumToLongLong(GetPixelBlue(image,p));
    *q++=0;
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void ExportLongLongAlphaIndexQuantum(const Image *image,
  const QuantumType quantum,const Quantum *magick_restrict p,
  MagickSizeType *magick_restrict q)
{
  switch (quantum)
  {
    case AlphaQuantum:
    {
      *q=ScaleQuantumToLongLong(GetPixelAlpha(image,p));
      break;
    }
    case OpacityQuantum:
    {
      *q=ScaleQuantumToLongLong(GetPixelAlpha(image,p));
      break;
    }
    case BlackQuantum:
    {
      if (image->colorspace == CMYKColorspace)
        *q=ScaleQuantumToLongLong(GetPixelBlack(image,p));
      break;
    }
    case IndexQuantum:
    {
      *q=ScaleQuantumToLongLong(ClampToQuantum(
        GetPixelIntensity(image,p)));
      break;
    }
    default:
      break;
  }
}

static void ExportLongLongQuantum(const Image *image,const QuantumType quantum,
  const Quantum *magick_restrict p,MagickSizeType *magick_restrict q)
{
  switch (quantum)
  {
    case RedQuantum:
    case CyanQuantum:
    {
      *q=ScaleQuantumToLongLong(GetPixelRed(image,p));
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      *q=ScaleQuantumToLongLong(GetPixelGreen(image,p));
      break;
    }
    case BlueQuantum:
    case YellowQuantum:
    {
      *q=ScaleQuantumToLongLong(GetPixelBlue(image,p));
      break;
    }
    default:
    {
      ExportLongLongAlphaIndexQuantum(image,quantum,p,q);
      break;
    }
  }
}

static void *ExportLongLongMapRow(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  MagickSizeType
    *magick_restrict q = (MagickSizeType *) pixels;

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
      ExportLongLongQuantum(image,quantum_map[i],p,q);
      q++;
    }
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static MagickBooleanType ExportLongLongPixel(const Image *image,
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
    return(ExportPixelRows(&row,ExportLongLongBGRPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRA") == 0)
    return(ExportPixelRows(&row,ExportLongLongBGRAPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRP") == 0)
    return(ExportPixelRows(&row,ExportLongLongBGRPPixels,pixels,
      exception));
  if (LocaleCompare(map,"I") == 0)
    return(ExportPixelRows(&row,ExportLongLongIPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGB") == 0)
    return(ExportPixelRows(&row,ExportLongLongRGBPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBA") == 0)
    return(ExportPixelRows(&row,ExportLongLongRGBAPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBP") == 0)
    return(ExportPixelRows(&row,ExportLongLongRGBPPixels,pixels,
      exception));
  row.length=strlen(map);
  return(ExportPixelRows(&row,ExportLongLongMapRow,pixels,exception));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
