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

  MagickCore private image pixel export methods: the LongPixel
  storage-type exporters, ExportLongBGRPixels to ExportLongPixel;
  included by pixel-export.c only.
*/
#ifndef MAGICKCORE_PIXEL_EXPORT_LONG_PRIVATE_H
#define MAGICKCORE_PIXEL_EXPORT_LONG_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void *ExportLongBGRPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned int
    *magick_restrict q = (unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLong(GetPixelBlue(image,p));
    *q++=ScaleQuantumToLong(GetPixelGreen(image,p));
    *q++=ScaleQuantumToLong(GetPixelRed(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportLongBGRAPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned int
    *magick_restrict q = (unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLong(GetPixelBlue(image,p));
    *q++=ScaleQuantumToLong(GetPixelGreen(image,p));
    *q++=ScaleQuantumToLong(GetPixelRed(image,p));
    *q++=ScaleQuantumToLong(GetPixelAlpha(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportLongBGRPPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned int
    *magick_restrict q = (unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLong(GetPixelBlue(image,p));
    *q++=ScaleQuantumToLong(GetPixelGreen(image,p));
    *q++=ScaleQuantumToLong(GetPixelRed(image,p));
    *q++=0;
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportLongIPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned int
    *magick_restrict q = (unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLong(ClampToQuantum(GetPixelIntensity(image,p)));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportLongRGBPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned int
    *magick_restrict q = (unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLong(GetPixelRed(image,p));
    *q++=ScaleQuantumToLong(GetPixelGreen(image,p));
    *q++=ScaleQuantumToLong(GetPixelBlue(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportLongRGBAPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned int
    *magick_restrict q = (unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLong(GetPixelRed(image,p));
    *q++=ScaleQuantumToLong(GetPixelGreen(image,p));
    *q++=ScaleQuantumToLong(GetPixelBlue(image,p));
    *q++=ScaleQuantumToLong(GetPixelAlpha(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportLongRGBPPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned int
    *magick_restrict q = (unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToLong(GetPixelRed(image,p));
    *q++=ScaleQuantumToLong(GetPixelGreen(image,p));
    *q++=ScaleQuantumToLong(GetPixelBlue(image,p));
    *q++=0;
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void ExportLongAlphaIndexQuantum(const Image *image,
  const QuantumType quantum,const Quantum *magick_restrict p,
  unsigned int *magick_restrict q)
{
  switch (quantum)
  {
    case AlphaQuantum:
    {
      *q=ScaleQuantumToLong(GetPixelAlpha(image,p));
      break;
    }
    case OpacityQuantum:
    {
      *q=ScaleQuantumToLong(GetPixelAlpha(image,p));
      break;
    }
    case BlackQuantum:
    {
      if (image->colorspace == CMYKColorspace)
        *q=ScaleQuantumToLong(GetPixelBlack(image,p));
      break;
    }
    case IndexQuantum:
    {
      *q=ScaleQuantumToLong(ClampToQuantum(GetPixelIntensity(image,p)));
      break;
    }
    default:
      break;
  }
}

static void ExportLongQuantum(const Image *image,const QuantumType quantum,
  const Quantum *magick_restrict p,unsigned int *magick_restrict q)
{
  switch (quantum)
  {
    case RedQuantum:
    case CyanQuantum:
    {
      *q=ScaleQuantumToLong(GetPixelRed(image,p));
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      *q=ScaleQuantumToLong(GetPixelGreen(image,p));
      break;
    }
    case BlueQuantum:
    case YellowQuantum:
    {
      *q=ScaleQuantumToLong(GetPixelBlue(image,p));
      break;
    }
    default:
    {
      ExportLongAlphaIndexQuantum(image,quantum,p,q);
      break;
    }
  }
}

static void *ExportLongMapRow(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  unsigned int
    *magick_restrict q = (unsigned int *) pixels;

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
      ExportLongQuantum(image,quantum_map[i],p,q);
      q++;
    }
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static MagickBooleanType ExportLongPixel(const Image *image,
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
    return(ExportPixelRows(&row,ExportLongBGRPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRA") == 0)
    return(ExportPixelRows(&row,ExportLongBGRAPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRP") == 0)
    return(ExportPixelRows(&row,ExportLongBGRPPixels,pixels,
      exception));
  if (LocaleCompare(map,"I") == 0)
    return(ExportPixelRows(&row,ExportLongIPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGB") == 0)
    return(ExportPixelRows(&row,ExportLongRGBPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBA") == 0)
    return(ExportPixelRows(&row,ExportLongRGBAPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBP") == 0)
    return(ExportPixelRows(&row,ExportLongRGBPPixels,pixels,
      exception));
  row.length=strlen(map);
  return(ExportPixelRows(&row,ExportLongMapRow,pixels,exception));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
