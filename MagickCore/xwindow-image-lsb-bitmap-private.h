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

  MagickCore private methods of xwindow-image.c: the LSB bitmap and matte
  packers, from XBitmapPacking to XBitmapPolarity; included by that file
  only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_LSB_BITMAP_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_LSB_BITMAP_PRIVATE_H

typedef struct _XBitmapPacking
{
  Image
    *canvas;

  unsigned short
    polarity;

  unsigned char
    background,
    foreground;

  CacheView
    *canvas_view;

  ExceptionInfo
    *exception;

  unsigned int
    scanline_pad;
} XBitmapPacking;

static unsigned char *XPackBitmapRowLSB(const XBitmapPacking *bitmap,
  const Quantum *p,unsigned char *q)
{
  Image
    *const canvas = bitmap->canvas;

  const unsigned short
    polarity = bitmap->polarity;

  const unsigned char
    background = bitmap->background,
    foreground = bitmap->foreground;

  int
    x;

  unsigned char
    bit,
    byte;

  bit=0;
  byte=0;
  for (x=0; x < (int) canvas->columns; x++)
  {
    byte>>=1;
    if (GetPixelIndex(canvas,p) == (Quantum) polarity)
      byte|=foreground;
    else
      byte|=background;
    bit++;
    if (bit == 8)
      {
        *q++=byte;
        bit=0;
        byte=0;
      }
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  if (bit != 0)
    *q=byte >> (8-bit);
  return(q);
}

static void XPackBitmapLSB(const XBitmapPacking *bitmap,unsigned char *q)
{
  Image
    *const canvas = bitmap->canvas;

  CacheView
    *const canvas_view = bitmap->canvas_view;

  ExceptionInfo
    *const exception = bitmap->exception;

  const unsigned int
    scanline_pad = bitmap->scanline_pad;

  const Quantum
    *p;

  int
    y;

  for (y=0; y < (int) canvas->rows; y++)
  {
    p=GetCacheViewVirtualPixels(canvas_view,0,(ssize_t) y,canvas->columns,1,
      exception);
    if (p == (const Quantum *) NULL)
      break;
    q=XPackBitmapRowLSB(bitmap,p,q);
    q+=(ptrdiff_t) scanline_pad;
  }
}

static void XPackMatteRowLSB(const Image *canvas,const Quantum *p,
  unsigned char **q,int *x)
{
  unsigned char
    bit,
    byte;

  bit=0;
  byte=0;
  for ((*x)=(int) canvas->columns-1; (*x) >= 0; (*x)--)
  {
    byte>>=1;
    if (GetPixelAlpha(canvas,p) > (QuantumRange/2))
      byte|=0x80;
    bit++;
    if (bit == 8)
      {
        *(*q)++=byte;
        bit=0;
        byte=0;
      }
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  if (bit != 0)
    *(*q)=byte >> (8-bit);
}

static Image *XReadTexturePattern(const XResourceInfo *resource_info,
  const Image *image,ExceptionInfo *exception)
{
  char
    size[MagickPathExtent];

  Image
    *pattern;

  ImageInfo
    *image_info;

  image_info=AcquireImageInfo();
  (void) CopyMagickString(image_info->filename,
    resource_info->image_info->texture != (char *) NULL ?
    resource_info->image_info->texture : "pattern:checkerboard",
    MagickPathExtent);
  (void) FormatLocaleString(size,MagickPathExtent,"%.17gx%.17g",(double)
    image->columns,(double) image->rows);
  image_info->size=ConstantString(size);
  pattern=ReadImage(image_info,exception);
  image_info=DestroyImageInfo(image_info);
  return(pattern);
}

static unsigned short XBitmapPolarity(const Image *image,const Image *canvas)
{
  unsigned short
    polarity;

  polarity=(unsigned short) ((GetPixelInfoIntensity(image,
    &canvas->colormap[0])) < ((double) QuantumRange/2.0) ? 1 : 0);
  if (canvas->colors == 2)
    polarity=GetPixelInfoIntensity(image,&canvas->colormap[0]) <
      GetPixelInfoIntensity(image,&canvas->colormap[1]);
  return(polarity);
}

#endif
