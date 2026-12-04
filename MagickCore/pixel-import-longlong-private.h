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

  MagickCore private image pixel import methods: the LongLongPixel
  storage-type importers, ImportLongLongBGRPixels to ImportLongLongPixel;
  included by pixel-import.c only.
*/
#ifndef MAGICKCORE_PIXEL_IMPORT_LONGLONG_PRIVATE_H
#define MAGICKCORE_PIXEL_IMPORT_LONGLONG_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static const void *ImportLongLongBGRPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const MagickSizeType
    *magick_restrict p = (const MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelGreen(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelRed(image,ScaleLongLongToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportLongLongBGRAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const MagickSizeType
    *magick_restrict p = (const MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelGreen(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelRed(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelAlpha(image,ScaleLongLongToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportLongLongBGRPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const MagickSizeType
    *magick_restrict p = (const MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelGreen(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelRed(image,ScaleLongLongToQuantum(*p++),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportLongLongIPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const MagickSizeType
    *magick_restrict p = (const MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelGray(image,ScaleLongLongToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportLongLongRGBPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const MagickSizeType
    *magick_restrict p = (const MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelGreen(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelBlue(image,ScaleLongLongToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportLongLongRGBAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const MagickSizeType
    *magick_restrict p = (const MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelGreen(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelBlue(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelAlpha(image,ScaleLongLongToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportLongLongRGBPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const MagickSizeType
    *magick_restrict p = (const MagickSizeType *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelGreen(image,ScaleLongLongToQuantum(*p++),q);
    SetPixelBlue(image,ScaleLongLongToQuantum(*p++),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static void ImportLongLongAlphaIndexQuantum(const Image *image,
  const QuantumType quantum,const MagickSizeType *magick_restrict p,
  Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case AlphaQuantum:
    {
      SetPixelAlpha(image,ScaleLongLongToQuantum(*p),q);
      break;
    }
    case OpacityQuantum:
    {
      SetPixelAlpha(image,ScaleLongLongToQuantum(*p),q);
      break;
    }
    case BlackQuantum:
    {
      SetPixelBlack(image,ScaleLongLongToQuantum(*p),q);
      break;
    }
    case IndexQuantum:
    {
      SetPixelGray(image,ScaleLongLongToQuantum(*p),q);
      break;
    }
    default:
      break;
  }
}

static void ImportLongLongQuantum(const Image *image,const QuantumType quantum,
  const MagickSizeType *magick_restrict p,Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case RedQuantum:
    case CyanQuantum:
    {
      SetPixelRed(image,ScaleLongLongToQuantum(*p),q);
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      SetPixelGreen(image,ScaleLongLongToQuantum(*p),q);
      break;
    }
    case BlueQuantum:
    case YellowQuantum:
    {
      SetPixelBlue(image,ScaleLongLongToQuantum(*p),q);
      break;
    }
    default:
    {
      ImportLongLongAlphaIndexQuantum(image,quantum,p,q);
      break;
    }
  }
}

static const void *ImportLongLongMapRow(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  const MagickSizeType
    *magick_restrict p = (const MagickSizeType *) pixels;

  Image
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
      ImportLongLongQuantum(image,quantum_map[i],p,q);
      p++;
    }
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static MagickBooleanType ImportLongLongPixel(Image *image,
  const RectangleInfo *roi,const ImportPixelBuffer *buffer,
  ExceptionInfo *exception)
{
  const char
    *magick_restrict map = buffer->map;

  const QuantumType
    *quantum_map = buffer->quantum_map;

  const void
    *pixels = buffer->pixels;

  ImportRowInfo
    row;

  row.image=image;
  row.roi=roi;
  row.quantum_map=quantum_map;
  if (LocaleCompare(map,"BGR") == 0)
    return(ImportPixelRows(&row,ImportLongLongBGRPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRA") == 0)
    return(ImportPixelRows(&row,ImportLongLongBGRAPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRP") == 0)
    return(ImportPixelRows(&row,ImportLongLongBGRPPixels,pixels,
      exception));
  if (LocaleCompare(map,"I") == 0)
    return(ImportPixelRows(&row,ImportLongLongIPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGB") == 0)
    return(ImportPixelRows(&row,ImportLongLongRGBPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBA") == 0)
    return(ImportPixelRows(&row,ImportLongLongRGBAPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBP") == 0)
    return(ImportPixelRows(&row,ImportLongLongRGBPPixels,pixels,
      exception));
  row.length=strlen(map);
  return(ImportPixelRows(&row,ImportLongLongMapRow,pixels,exception));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
