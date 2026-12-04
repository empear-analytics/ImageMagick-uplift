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

  MagickCore private image pixel import methods: the QuantumPixel
  storage-type importers, ImportQuantumBGRPixels to ImportQuantumPixel;
  included by pixel-import.c only.
*/
#ifndef MAGICKCORE_PIXEL_IMPORT_QUANTUM_PRIVATE_H
#define MAGICKCORE_PIXEL_IMPORT_QUANTUM_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static const void *ImportQuantumBGRPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const Quantum
    *magick_restrict p = (const Quantum *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,*p++,q);
    SetPixelGreen(image,*p++,q);
    SetPixelRed(image,*p++,q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportQuantumBGRAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const Quantum
    *magick_restrict p = (const Quantum *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,*p++,q);
    SetPixelGreen(image,*p++,q);
    SetPixelRed(image,*p++,q);
    SetPixelAlpha(image,*p++,q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportQuantumBGRPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const Quantum
    *magick_restrict p = (const Quantum *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,*p++,q);
    SetPixelGreen(image,*p++,q);
    SetPixelRed(image,*p++,q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportQuantumIPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const Quantum
    *magick_restrict p = (const Quantum *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelGray(image,*p++,q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportQuantumRGBPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const Quantum
    *magick_restrict p = (const Quantum *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,*p++,q);
    SetPixelGreen(image,*p++,q);
    SetPixelBlue(image,*p++,q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportQuantumRGBAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const Quantum
    *magick_restrict p = (const Quantum *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,*p++,q);
    SetPixelGreen(image,*p++,q);
    SetPixelBlue(image,*p++,q);
    SetPixelAlpha(image,*p++,q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportQuantumRGBPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const Quantum
    *magick_restrict p = (const Quantum *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,*p++,q);
    SetPixelGreen(image,*p++,q);
    SetPixelBlue(image,*p++,q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static void ImportQuantumAlphaIndexQuantum(const Image *image,
  const QuantumType quantum,const Quantum *magick_restrict p,
  Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case AlphaQuantum:
    {
      SetPixelAlpha(image,*p,q);
      break;
    }
    case OpacityQuantum:
    {
      SetPixelAlpha(image,*p,q);
      break;
    }
    case BlackQuantum:
    {
      SetPixelBlack(image,*p,q);
      break;
    }
    case IndexQuantum:
    {
      SetPixelGray(image,*p,q);
      break;
    }
    default:
      break;
  }
}

static void ImportQuantumQuantum(const Image *image,const QuantumType quantum,
  const Quantum *magick_restrict p,Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case RedQuantum:
    case CyanQuantum:
    {
      SetPixelRed(image,*p,q);
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      SetPixelGreen(image,*p,q);
      break;
    }
    case BlueQuantum:
    case YellowQuantum:
    {
      SetPixelBlue(image,*p,q);
      break;
    }
    default:
    {
      ImportQuantumAlphaIndexQuantum(image,quantum,p,q);
      break;
    }
  }
}

static const void *ImportQuantumMapRow(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  const Quantum
    *magick_restrict p = (const Quantum *) pixels;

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
      ImportQuantumQuantum(image,quantum_map[i],p,q);
      p++;
    }
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static MagickBooleanType ImportQuantumPixel(Image *image,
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
    return(ImportPixelRows(&row,ImportQuantumBGRPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRA") == 0)
    return(ImportPixelRows(&row,ImportQuantumBGRAPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRP") == 0)
    return(ImportPixelRows(&row,ImportQuantumBGRPPixels,pixels,
      exception));
  if (LocaleCompare(map,"I") == 0)
    return(ImportPixelRows(&row,ImportQuantumIPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGB") == 0)
    return(ImportPixelRows(&row,ImportQuantumRGBPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBA") == 0)
    return(ImportPixelRows(&row,ImportQuantumRGBAPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBP") == 0)
    return(ImportPixelRows(&row,ImportQuantumRGBPPixels,pixels,
      exception));
  row.length=strlen(map);
  return(ImportPixelRows(&row,ImportQuantumMapRow,pixels,exception));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
