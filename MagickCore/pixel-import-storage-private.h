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

  MagickCore private image pixel import methods: the DoublePixel to
  ShortPixel storage-type importers; included by pixel-import.c only.
*/
#ifndef MAGICKCORE_PIXEL_IMPORT_STORAGE_PRIVATE_H
#define MAGICKCORE_PIXEL_IMPORT_STORAGE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static const void *ImportDoubleBGRPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const double
    *magick_restrict p = (const double *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportDoubleBGRAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const double
    *magick_restrict p = (const double *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelAlpha(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportDoubleBGRPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const double
    *magick_restrict p = (const double *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportDoubleIPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const double
    *magick_restrict p = (const double *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelGray(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportDoubleRGBPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const double
    *magick_restrict p = (const double *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportDoubleRGBAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const double
    *magick_restrict p = (const double *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelAlpha(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportDoubleRGBPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const double
    *magick_restrict p = (const double *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(*p)),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static void ImportDoubleAlphaIndexQuantum(const Image *image,
  const QuantumType quantum,const double *magick_restrict p,
  Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case AlphaQuantum:
    {
      SetPixelAlpha(image,ClampToQuantum((double) QuantumRange*(*p)),q);
      break;
    }
    case OpacityQuantum:
    {
      SetPixelAlpha(image,ClampToQuantum((double) QuantumRange*(*p)),q);
      break;
    }
    case BlackQuantum:
    {
      SetPixelBlack(image,ClampToQuantum((double) QuantumRange*(*p)),q);
      break;
    }
    case IndexQuantum:
    {
      SetPixelGray(image,ClampToQuantum((double) QuantumRange*(*p)),q);
      break;
    }
    default:
      break;
  }
}

static void ImportDoubleQuantum(const Image *image,const QuantumType quantum,
  const double *magick_restrict p,Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case RedQuantum:
    case CyanQuantum:
    {
      SetPixelRed(image,ClampToQuantum((double) QuantumRange*(*p)),q);
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(*p)),q);
      break;
    }
    case BlueQuantum:
    case YellowQuantum:
    {
      SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(*p)),q);
      break;
    }
    default:
    {
      ImportDoubleAlphaIndexQuantum(image,quantum,p,q);
      break;
    }
  }
}

static const void *ImportDoubleMapRow(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  const double
    *magick_restrict p = (const double *) pixels;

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
      ImportDoubleQuantum(image,quantum_map[i],p,q);
      p++;
    }
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static MagickBooleanType ImportDoublePixel(Image *image,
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
    return(ImportPixelRows(&row,ImportDoubleBGRPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRA") == 0)
    return(ImportPixelRows(&row,ImportDoubleBGRAPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRP") == 0)
    return(ImportPixelRows(&row,ImportDoubleBGRPPixels,pixels,
      exception));
  if (LocaleCompare(map,"I") == 0)
    return(ImportPixelRows(&row,ImportDoubleIPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGB") == 0)
    return(ImportPixelRows(&row,ImportDoubleRGBPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBA") == 0)
    return(ImportPixelRows(&row,ImportDoubleRGBAPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBP") == 0)
    return(ImportPixelRows(&row,ImportDoubleRGBPPixels,pixels,
      exception));
  row.length=strlen(map);
  return(ImportPixelRows(&row,ImportDoubleMapRow,pixels,exception));
}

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
