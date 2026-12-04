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

  MagickCore private image pixel import methods: the ShortPixel
  storage-type importers, ImportShortBGRPixels to ImportShortPixel;
  included by pixel-import.c only.
*/
#ifndef MAGICKCORE_PIXEL_IMPORT_SHORT_PRIVATE_H
#define MAGICKCORE_PIXEL_IMPORT_SHORT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static const void *ImportShortBGRPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned short
    *magick_restrict p = (const unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleShortToQuantum(*p++),q);
    SetPixelGreen(image,ScaleShortToQuantum(*p++),q);
    SetPixelRed(image,ScaleShortToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportShortBGRAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned short
    *magick_restrict p = (const unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleShortToQuantum(*p++),q);
    SetPixelGreen(image,ScaleShortToQuantum(*p++),q);
    SetPixelRed(image,ScaleShortToQuantum(*p++),q);
    SetPixelAlpha(image,ScaleShortToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportShortBGRPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned short
    *magick_restrict p = (const unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleShortToQuantum(*p++),q);
    SetPixelGreen(image,ScaleShortToQuantum(*p++),q);
    SetPixelRed(image,ScaleShortToQuantum(*p++),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportShortIPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned short
    *magick_restrict p = (const unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelGray(image,ScaleShortToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportShortRGBPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned short
    *magick_restrict p = (const unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleShortToQuantum(*p++),q);
    SetPixelGreen(image,ScaleShortToQuantum(*p++),q);
    SetPixelBlue(image,ScaleShortToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportShortRGBAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned short
    *magick_restrict p = (const unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleShortToQuantum(*p++),q);
    SetPixelGreen(image,ScaleShortToQuantum(*p++),q);
    SetPixelBlue(image,ScaleShortToQuantum(*p++),q);
    SetPixelAlpha(image,ScaleShortToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportShortRGBPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned short
    *magick_restrict p = (const unsigned short *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleShortToQuantum(*p++),q);
    SetPixelGreen(image,ScaleShortToQuantum(*p++),q);
    SetPixelBlue(image,ScaleShortToQuantum(*p++),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static void ImportShortAlphaIndexQuantum(const Image *image,
  const QuantumType quantum,const unsigned short *magick_restrict p,
  Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case AlphaQuantum:
    {
      SetPixelAlpha(image,ScaleShortToQuantum(*p),q);
      break;
    }
    case OpacityQuantum:
    {
      SetPixelAlpha(image,ScaleShortToQuantum(*p),q);
      break;
    }
    case BlackQuantum:
    {
      SetPixelBlack(image,ScaleShortToQuantum(*p),q);
      break;
    }
    case IndexQuantum:
    {
      SetPixelGray(image,ScaleShortToQuantum(*p),q);
      break;
    }
    default:
      break;
  }
}

static void ImportShortQuantum(const Image *image,const QuantumType quantum,
  const unsigned short *magick_restrict p,Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case RedQuantum:
    case CyanQuantum:
    {
      SetPixelRed(image,ScaleShortToQuantum(*p),q);
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      SetPixelGreen(image,ScaleShortToQuantum(*p),q);
      break;
    }
    case BlueQuantum:
    case YellowQuantum:
    {
      SetPixelBlue(image,ScaleShortToQuantum(*p),q);
      break;
    }
    default:
    {
      ImportShortAlphaIndexQuantum(image,quantum,p,q);
      break;
    }
  }
}

static const void *ImportShortMapRow(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  const unsigned short
    *magick_restrict p = (const unsigned short *) pixels;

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
      ImportShortQuantum(image,quantum_map[i],p,q);
      p++;
    }
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static MagickBooleanType ImportShortPixel(Image *image,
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
    return(ImportPixelRows(&row,ImportShortBGRPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRA") == 0)
    return(ImportPixelRows(&row,ImportShortBGRAPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRP") == 0)
    return(ImportPixelRows(&row,ImportShortBGRPPixels,pixels,
      exception));
  if (LocaleCompare(map,"I") == 0)
    return(ImportPixelRows(&row,ImportShortIPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGB") == 0)
    return(ImportPixelRows(&row,ImportShortRGBPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBA") == 0)
    return(ImportPixelRows(&row,ImportShortRGBAPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBP") == 0)
    return(ImportPixelRows(&row,ImportShortRGBPPixels,pixels,
      exception));
  row.length=strlen(map);
  return(ImportPixelRows(&row,ImportShortMapRow,pixels,exception));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
