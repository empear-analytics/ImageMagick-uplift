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

  MagickCore private image pixel import methods: the FloatPixel
  storage-type importers, ImportFloatBGRPixels to ImportFloatPixel;
  included by pixel-import.c only.
*/
#ifndef MAGICKCORE_PIXEL_IMPORT_FLOAT_PRIVATE_H
#define MAGICKCORE_PIXEL_IMPORT_FLOAT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static const void *ImportFloatBGRPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const float
    *magick_restrict p = (const float *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportFloatBGRAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const float
    *magick_restrict p = (const float *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelAlpha(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportFloatBGRPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const float
    *magick_restrict p = (const float *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportFloatIPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const float
    *magick_restrict p = (const float *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelGray(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportFloatRGBPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const float
    *magick_restrict p = (const float *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportFloatRGBAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const float
    *magick_restrict p = (const float *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelAlpha(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportFloatRGBPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const float
    *magick_restrict p = (const float *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static void ImportFloatAlphaIndexQuantum(const Image *image,
  const QuantumType quantum,const float *magick_restrict p,
  Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case AlphaQuantum:
    {
      SetPixelAlpha(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
      break;
    }
    case OpacityQuantum:
    {
      SetPixelAlpha(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
      break;
    }
    case BlackQuantum:
    {
      SetPixelBlack(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
      break;
    }
    case IndexQuantum:
    {
      SetPixelGray(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
      break;
    }
    default:
      break;
  }
}

static void ImportFloatQuantum(const Image *image,const QuantumType quantum,
  const float *magick_restrict p,Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case RedQuantum:
    case CyanQuantum:
    {
      SetPixelRed(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
      break;
    }
    case BlueQuantum:
    case YellowQuantum:
    {
      SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(double)
      (*p)),q);
      break;
    }
    default:
    {
      ImportFloatAlphaIndexQuantum(image,quantum,p,q);
      break;
    }
  }
}

static const void *ImportFloatMapRow(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  const float
    *magick_restrict p = (const float *) pixels;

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
      ImportFloatQuantum(image,quantum_map[i],p,q);
      p++;
    }
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static MagickBooleanType ImportFloatPixel(Image *image,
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
    return(ImportPixelRows(&row,ImportFloatBGRPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRA") == 0)
    return(ImportPixelRows(&row,ImportFloatBGRAPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRP") == 0)
    return(ImportPixelRows(&row,ImportFloatBGRPPixels,pixels,
      exception));
  if (LocaleCompare(map,"I") == 0)
    return(ImportPixelRows(&row,ImportFloatIPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGB") == 0)
    return(ImportPixelRows(&row,ImportFloatRGBPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBA") == 0)
    return(ImportPixelRows(&row,ImportFloatRGBAPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBP") == 0)
    return(ImportPixelRows(&row,ImportFloatRGBPPixels,pixels,
      exception));
  row.length=strlen(map);
  return(ImportPixelRows(&row,ImportFloatMapRow,pixels,exception));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
