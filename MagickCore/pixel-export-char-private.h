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

  MagickCore private image pixel export methods: the row types, the row
  walk and the CharPixel exporters; included by pixel-export.c only.
*/
#ifndef MAGICKCORE_PIXEL_EXPORT_CHAR_PRIVATE_H
#define MAGICKCORE_PIXEL_EXPORT_CHAR_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

/*
  Typedef declarations.
*/
typedef struct _ExportPixelBuffer
{
  const char
    *magick_restrict map;

  const QuantumType
    *quantum_map;

  void
    *pixels;
} ExportPixelBuffer;

typedef struct _ExportRowInfo
{
  const Image
    *image;

  const RectangleInfo
    *roi;

  const QuantumType
    *quantum_map;

  size_t
    length;
} ExportRowInfo;

typedef void
  *(*ExportRowMethod)(const ExportRowInfo *,const Quantum *magick_restrict,
    void *);

static MagickBooleanType ExportPixelRows(const ExportRowInfo *row,
  const ExportRowMethod method,void *pixels,ExceptionInfo *exception)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const Quantum
    *magick_restrict p;

  ssize_t
    y;

  for (y=0; y < (ssize_t) roi->height; y++)
  {
    p=GetVirtualPixels(image,roi->x,roi->y+y,roi->width,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    pixels=method(row,p,pixels);
  }
  return(y < (ssize_t) roi->height ? MagickFalse : MagickTrue);
}

static void *ExportCharBGRPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned char
    *magick_restrict q = (unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToChar(GetPixelBlue(image,p));
    *q++=ScaleQuantumToChar(GetPixelGreen(image,p));
    *q++=ScaleQuantumToChar(GetPixelRed(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportCharBGRAPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned char
    *magick_restrict q = (unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToChar(GetPixelBlue(image,p));
    *q++=ScaleQuantumToChar(GetPixelGreen(image,p));
    *q++=ScaleQuantumToChar(GetPixelRed(image,p));
    *q++=ScaleQuantumToChar(GetPixelAlpha(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportCharBGRPPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned char
    *magick_restrict q = (unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToChar(GetPixelBlue(image,p));
    *q++=ScaleQuantumToChar(GetPixelGreen(image,p));
    *q++=ScaleQuantumToChar(GetPixelRed(image,p));
    *q++=ScaleQuantumToChar((Quantum) 0);
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportCharIPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned char
    *magick_restrict q = (unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToChar(ClampToQuantum(GetPixelIntensity(image,p)));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportCharRGBPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned char
    *magick_restrict q = (unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToChar(GetPixelRed(image,p));
    *q++=ScaleQuantumToChar(GetPixelGreen(image,p));
    *q++=ScaleQuantumToChar(GetPixelBlue(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportCharRGBAPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned char
    *magick_restrict q = (unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToChar(GetPixelRed(image,p));
    *q++=ScaleQuantumToChar(GetPixelGreen(image,p));
    *q++=ScaleQuantumToChar(GetPixelBlue(image,p));
    *q++=ScaleQuantumToChar(GetPixelAlpha(image,p));
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void *ExportCharRGBPPixels(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  const Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  unsigned char
    *magick_restrict q = (unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    *q++=ScaleQuantumToChar(GetPixelRed(image,p));
    *q++=ScaleQuantumToChar(GetPixelGreen(image,p));
    *q++=ScaleQuantumToChar(GetPixelBlue(image,p));
    *q++=ScaleQuantumToChar((Quantum) 0);
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static void ExportCharAlphaIndexQuantum(const Image *image,
  const QuantumType quantum,const Quantum *magick_restrict p,
  unsigned char *magick_restrict q)
{
  switch (quantum)
  {
    case AlphaQuantum:
    {
      *q=ScaleQuantumToChar(GetPixelAlpha(image,p));
      break;
    }
    case OpacityQuantum:
    {
      *q=ScaleQuantumToChar(GetPixelAlpha(image,p));
      break;
    }
    case BlackQuantum:
    {
      if (image->colorspace == CMYKColorspace)
        *q=ScaleQuantumToChar(GetPixelBlack(image,p));
      break;
    }
    case IndexQuantum:
    {
      *q=ScaleQuantumToChar(ClampToQuantum(GetPixelIntensity(image,p)));
      break;
    }
    default:
      break;
  }
}

static void ExportCharQuantum(const Image *image,const QuantumType quantum,
  const Quantum *magick_restrict p,unsigned char *magick_restrict q)
{
  switch (quantum)
  {
    case RedQuantum:
    case CyanQuantum:
    {
      *q=ScaleQuantumToChar(GetPixelRed(image,p));
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      *q=ScaleQuantumToChar(GetPixelGreen(image,p));
      break;
    }
    case BlueQuantum:
    case YellowQuantum:
    {
      *q=ScaleQuantumToChar(GetPixelBlue(image,p));
      break;
    }
    default:
    {
      ExportCharAlphaIndexQuantum(image,quantum,p,q);
      break;
    }
  }
}

static void *ExportCharMapRow(const ExportRowInfo *row,
  const Quantum *magick_restrict p,void *pixels)
{
  unsigned char
    *magick_restrict q = (unsigned char *) pixels;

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
      ExportCharQuantum(image,quantum_map[i],p,q);
      q++;
    }
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(q);
}

static MagickBooleanType ExportCharPixel(const Image *image,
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
    return(ExportPixelRows(&row,ExportCharBGRPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRA") == 0)
    return(ExportPixelRows(&row,ExportCharBGRAPixels,pixels,
      exception));
  if (LocaleCompare(map,"BGRP") == 0)
    return(ExportPixelRows(&row,ExportCharBGRPPixels,pixels,
      exception));
  if (LocaleCompare(map,"I") == 0)
    return(ExportPixelRows(&row,ExportCharIPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGB") == 0)
    return(ExportPixelRows(&row,ExportCharRGBPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBA") == 0)
    return(ExportPixelRows(&row,ExportCharRGBAPixels,pixels,
      exception));
  if (LocaleCompare(map,"RGBP") == 0)
    return(ExportPixelRows(&row,ExportCharRGBPPixels,pixels,
      exception));
  row.length=strlen(map);
  return(ExportPixelRows(&row,ExportCharMapRow,pixels,exception));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
