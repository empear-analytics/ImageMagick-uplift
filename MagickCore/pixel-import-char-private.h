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

  MagickCore private image pixel import methods: the row types, the row
  walk and the CharPixel importers; included by pixel-import.c only.
*/
#ifndef MAGICKCORE_PIXEL_IMPORT_CHAR_PRIVATE_H
#define MAGICKCORE_PIXEL_IMPORT_CHAR_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

/*
  Typedef declarations.
*/
typedef struct _ImportPixelBuffer
{
  const char
    *magick_restrict map;

  const QuantumType
    *quantum_map;

  const void
    *pixels;
} ImportPixelBuffer;

typedef struct _ImportRowInfo
{
  Image
    *image;

  const RectangleInfo
    *roi;

  const QuantumType
    *quantum_map;

  size_t
    length;
} ImportRowInfo;

typedef const void
  *(*ImportRowMethod)(const ImportRowInfo *,Quantum *magick_restrict,
    const void *);

static MagickBooleanType ImportPixelRows(const ImportRowInfo *row,
  const ImportRowMethod method,const void *pixels,ExceptionInfo *exception)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  Quantum
    *magick_restrict q;

  ssize_t
    y;

  for (y=0; y < (ssize_t) roi->height; y++)
  {
    q=GetAuthenticPixels(image,roi->x,roi->y+y,roi->width,1,exception);
    if (q == (Quantum *) NULL)
      break;
    pixels=method(row,q,pixels);
    if (SyncAuthenticPixels(image,exception) == MagickFalse)
      break;
  }
  return(y < (ssize_t) roi->height ? MagickFalse : MagickTrue);
}

static const void *ImportCharBGRPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned char
    *magick_restrict p = (const unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleCharToQuantum(*p++),q);
    SetPixelGreen(image,ScaleCharToQuantum(*p++),q);
    SetPixelRed(image,ScaleCharToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportCharBGRAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned char
    *magick_restrict p = (const unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleCharToQuantum(*p++),q);
    SetPixelGreen(image,ScaleCharToQuantum(*p++),q);
    SetPixelRed(image,ScaleCharToQuantum(*p++),q);
    SetPixelAlpha(image,ScaleCharToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportCharBGROPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned char
    *magick_restrict p = (const unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleCharToQuantum(*p++),q);
    SetPixelGreen(image,ScaleCharToQuantum(*p++),q);
    SetPixelRed(image,ScaleCharToQuantum(*p++),q);
    SetPixelAlpha(image,ScaleCharToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportCharBGRPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned char
    *magick_restrict p = (const unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelBlue(image,ScaleCharToQuantum(*p++),q);
    SetPixelGreen(image,ScaleCharToQuantum(*p++),q);
    SetPixelRed(image,ScaleCharToQuantum(*p++),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportCharIPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned char
    *magick_restrict p = (const unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelGray(image,ScaleCharToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportCharRGBPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned char
    *magick_restrict p = (const unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleCharToQuantum(*p++),q);
    SetPixelGreen(image,ScaleCharToQuantum(*p++),q);
    SetPixelBlue(image,ScaleCharToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportCharRGBAPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned char
    *magick_restrict p = (const unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleCharToQuantum(*p++),q);
    SetPixelGreen(image,ScaleCharToQuantum(*p++),q);
    SetPixelBlue(image,ScaleCharToQuantum(*p++),q);
    SetPixelAlpha(image,ScaleCharToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportCharRGBOPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned char
    *magick_restrict p = (const unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleCharToQuantum(*p++),q);
    SetPixelGreen(image,ScaleCharToQuantum(*p++),q);
    SetPixelBlue(image,ScaleCharToQuantum(*p++),q);
    SetPixelAlpha(image,ScaleCharToQuantum(*p++),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static const void *ImportCharRGBPPixels(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  Image
    *image = row->image;

  const RectangleInfo
    *roi = row->roi;

  const unsigned char
    *magick_restrict p = (const unsigned char *) pixels;

  ssize_t
    x;

  for (x=0; x < (ssize_t) roi->width; x++)
  {
    SetPixelRed(image,ScaleCharToQuantum(*p++),q);
    SetPixelGreen(image,ScaleCharToQuantum(*p++),q);
    SetPixelBlue(image,ScaleCharToQuantum(*p++),q);
    p++;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

static void ImportCharAlphaIndexQuantum(const Image *image,
  const QuantumType quantum,const unsigned char *magick_restrict p,
  Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case AlphaQuantum:
    {
      SetPixelAlpha(image,ScaleCharToQuantum(*p),q);
      break;
    }
    case OpacityQuantum:
    {
      SetPixelAlpha(image,ScaleCharToQuantum(*p),q);
      break;
    }
    case BlackQuantum:
    {
      SetPixelBlack(image,ScaleCharToQuantum(*p),q);
      break;
    }
    case IndexQuantum:
    {
      SetPixelGray(image,ScaleCharToQuantum(*p),q);
      break;
    }
    default:
      break;
  }
}

static void ImportCharQuantum(const Image *image,const QuantumType quantum,
  const unsigned char *magick_restrict p,Quantum *magick_restrict q)
{
  switch (quantum)
  {
    case RedQuantum:
    case CyanQuantum:
    {
      SetPixelRed(image,ScaleCharToQuantum(*p),q);
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      SetPixelGreen(image,ScaleCharToQuantum(*p),q);
      break;
    }
    case BlueQuantum:
    case YellowQuantum:
    {
      SetPixelBlue(image,ScaleCharToQuantum(*p),q);
      break;
    }
    default:
    {
      ImportCharAlphaIndexQuantum(image,quantum,p,q);
      break;
    }
  }
}

static const void *ImportCharMapRow(const ImportRowInfo *row,
  Quantum *magick_restrict q,const void *pixels)
{
  const unsigned char
    *magick_restrict p = (const unsigned char *) pixels;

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
      ImportCharQuantum(image,quantum_map[i],p,q);
      p++;
    }
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
  return(p);
}

typedef struct _ImportCharMapInfo
{
  const char
    *map;

  ImportRowMethod
    import_pixels;
} ImportCharMapInfo;

static const ImportCharMapInfo
  ImportCharMaps[] =
  {
    { "BGR", ImportCharBGRPixels },
    { "BGRA", ImportCharBGRAPixels },
    { "BGRO", ImportCharBGROPixels },
    { "BGRP", ImportCharBGRPPixels },
    { "I", ImportCharIPixels },
    { "RGB", ImportCharRGBPixels },
    { "RGBA", ImportCharRGBAPixels },
    { "RGBO", ImportCharRGBOPixels },
    { "RGBP", ImportCharRGBPPixels }
  };

static MagickBooleanType ImportCharPixel(Image *image,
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

  size_t
    i;

  row.image=image;
  row.roi=roi;
  row.quantum_map=quantum_map;
  for (i=0; i < (sizeof(ImportCharMaps)/sizeof(*ImportCharMaps)); i++)
    if (LocaleCompare(map,ImportCharMaps[i].map) == 0)
      return(ImportPixelRows(&row,ImportCharMaps[i].import_pixels,pixels,
        exception));
  row.length=strlen(map);
  return(ImportPixelRows(&row,ImportCharMapRow,pixels,exception));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
