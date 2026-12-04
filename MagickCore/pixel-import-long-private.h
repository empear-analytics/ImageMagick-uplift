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

  MagickCore private image pixel import methods: the LongPixel
  storage-type importers, ImportLongBGRPixels to ImportLongPixel;
  included by pixel-import.c only.
*/
#ifndef MAGICKCORE_PIXEL_IMPORT_LONG_PRIVATE_H
#define MAGICKCORE_PIXEL_IMPORT_LONG_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static const void *ImportLongBGRPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned int
    *magick_restrict p = (const unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleLongToQuantum(*p++),q);
    SetPixelGreen(image,ScaleLongToQuantum(*p++),q);
    SetPixelRed(image,ScaleLongToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportLongBGRAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned int
    *magick_restrict p = (const unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleLongToQuantum(*p++),q);
    SetPixelGreen(image,ScaleLongToQuantum(*p++),q);
    SetPixelRed(image,ScaleLongToQuantum(*p++),q);
    SetPixelAlpha(image,ScaleLongToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportLongBGRPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned int
    *magick_restrict p = (const unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleLongToQuantum(*p++),q);
    SetPixelGreen(image,ScaleLongToQuantum(*p++),q);
    SetPixelRed(image,ScaleLongToQuantum(*p++),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportLongIPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned int
    *magick_restrict p = (const unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelGray(image,ScaleLongToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportLongRGBPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned int
    *magick_restrict p = (const unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleLongToQuantum(*p++),q);
    SetPixelGreen(image,ScaleLongToQuantum(*p++),q);
    SetPixelBlue(image,ScaleLongToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportLongRGBAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned int
    *magick_restrict p = (const unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleLongToQuantum(*p++),q);
    SetPixelGreen(image,ScaleLongToQuantum(*p++),q);
    SetPixelBlue(image,ScaleLongToQuantum(*p++),q);
    SetPixelAlpha(image,ScaleLongToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportLongRGBPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned int
    *magick_restrict p = (const unsigned int *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleLongToQuantum(*p++),q);
    SetPixelGreen(image,ScaleLongToQuantum(*p++),q);
    SetPixelBlue(image,ScaleLongToQuantum(*p++),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static void ImportLongAlphaIndexQuantum(const Image *image,
  const QuantumType quantum,const unsigned int *magick_restrict p,
  Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case AlphaQuantum:
    {
      SetPixelAlpha(image,ScaleLongToQuantum(*p),q);
      break;
    }
    case OpacityQuantum:
    {
      SetPixelAlpha(image,ScaleLongToQuantum(*p),q);
      break;
    }
    case BlackQuantum:
    {
      SetPixelBlack(image,ScaleLongToQuantum(*p),q);
      break;
    }
    case IndexQuantum:
    {
      SetPixelGray(image,ScaleLongToQuantum(*p),q);
      break;
    }
    default:
      break;
  }
}

static void ImportLongQuantum(const Image *image,const QuantumType quantum,
  const unsigned int *magick_restrict p,Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case RedQuantum:
    case CyanQuantum:
    {
      SetPixelRed(image,ScaleLongToQuantum(*p),q);
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      SetPixelGreen(image,ScaleLongToQuantum(*p),q);
      break;
    }
    case BlueQuantum:
    case YellowQuantum:
    {
      SetPixelBlue(image,ScaleLongToQuantum(*p),q);
      break;
    }
    default:
    {
      ImportLongAlphaIndexQuantum(image,quantum,p,q);
      break;
    }
  }
}

static const void *ImportLongMapRow(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  const unsigned int
    *magick_restrict p = (const unsigned int *) pixels;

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
      ImportLongQuantum(image,quantum_map[i],p,q);
      p++;
    }
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static MagickBooleanType ImportLongPixel(Image *image,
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
    return(ImportPixelRows(&row,ImportLongBGRPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRA") == 0)
    return(ImportPixelRows(&row,ImportLongBGRAPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRP") == 0)
    return(ImportPixelRows(&row,ImportLongBGRPPixels,pixels,
      exception));
  if (LocaleCompare(map,"I") == 0)
    return(ImportPixelRows(&row,ImportLongIPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGB") == 0)
    return(ImportPixelRows(&row,ImportLongRGBPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBA") == 0)
    return(ImportPixelRows(&row,ImportLongRGBAPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBP") == 0)
    return(ImportPixelRows(&row,ImportLongRGBPPixels,pixels,
      exception));
  row.length=strlen(map);
  return(ImportPixelRows(&row,ImportLongMapRow,pixels,exception));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
