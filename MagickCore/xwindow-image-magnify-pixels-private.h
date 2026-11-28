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

  MagickCore private methods of xwindow-image.c: the XMakeMagnifyImage pixel
  magnifiers, from XMagnifyContext to XMagnify8BitPixels; included by that
  file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_MAGNIFY_PIXELS_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_MAGNIFY_PIXELS_PRIVATE_H

typedef struct _XMagnifyContext
{
  XImage
    *ximage;

  XWindows
    *windows;

  unsigned int
    height,
    magnify,
    width,
    scanline_pad;

  int
    x,
    y;

  unsigned char
    *q;
} XMagnifyContext;

static void XMagnifyBitmapLSB(const XMagnifyContext *context,
  const XPixelInfo *pixel_info)
{
  XImage
    *const ximage = context->ximage;

  XWindows
    *const windows = context->windows;

  const unsigned int
    height = context->height,
    magnify = context->magnify,
    width = context->width,
    scanline_pad = context->scanline_pad;

  const int
    x = context->x,
    y = context->y;

  unsigned char
    *const q = context->q;

  unsigned char
    background,
    foreground;

  MagnifyBitRows
    bit_rows;

  /*
    Magnify little-endian bitmap.
  */
  background=0x00;
  foreground=0x80;
  if (ximage->format == XYBitmap)
    {
      background=(unsigned char)
        (XPixelIntensity(&pixel_info->foreground_color) <
         XPixelIntensity(&pixel_info->background_color) ?  0x80 : 0x00);
      foreground=(unsigned char)
        (XPixelIntensity(&pixel_info->background_color) <
         XPixelIntensity(&pixel_info->foreground_color) ?  0x80 : 0x00);
    }
  if ((ximage->format == XYBitmap) && (windows->magnify.depth > 1))
    Swap(background,foreground);
  bit_rows.height=height;
  bit_rows.magnify=magnify;
  bit_rows.ximage=ximage;
  bit_rows.x=x;
  bit_rows.y=y;
  bit_rows.width=width;
  bit_rows.scanline_pad=scanline_pad;
  bit_rows.background=background;
  bit_rows.foreground=foreground;
  bit_rows.q=q;
  MagnifyBitRowsLSB(&bit_rows);
}

static void XMagnifyBitmapMSB(const XMagnifyContext *context,
  const XPixelInfo *pixel_info)
{
  XImage
    *const ximage = context->ximage;

  XWindows
    *const windows = context->windows;

  const unsigned int
    height = context->height,
    magnify = context->magnify,
    width = context->width,
    scanline_pad = context->scanline_pad;

  const int
    x = context->x,
    y = context->y;

  unsigned char
    *const q = context->q;

  unsigned char
    background,
    foreground;

  MagnifyBitRows
    bit_rows;

  /*
    Magnify big-endian bitmap.
  */
  background=0x00;
  foreground=0x01;
  if (ximage->format == XYBitmap)
    {
      background=(unsigned char)
        (XPixelIntensity(&pixel_info->foreground_color) <
         XPixelIntensity(&pixel_info->background_color) ?  0x01 : 0x00);
      foreground=(unsigned char)
        (XPixelIntensity(&pixel_info->background_color) <
         XPixelIntensity(&pixel_info->foreground_color) ?  0x01 : 0x00);
    }
  if ((ximage->format == XYBitmap) && (windows->magnify.depth > 1))
    Swap(background,foreground);
  bit_rows.height=height;
  bit_rows.magnify=magnify;
  bit_rows.ximage=ximage;
  bit_rows.x=x;
  bit_rows.y=y;
  bit_rows.width=width;
  bit_rows.scanline_pad=scanline_pad;
  bit_rows.background=background;
  bit_rows.foreground=foreground;
  bit_rows.q=q;
  MagnifyBitRowsMSB(&bit_rows);
}

static void XMagnifyBitmap(const XMagnifyContext *context)
{
  XImage
    *const ximage = context->ximage;

  XWindows
    *const windows = context->windows;

  XPixelInfo
    *pixel_info;

  pixel_info=windows->magnify.pixel_info;
  switch (ximage->bitmap_bit_order)
  {
    case LSBFirst:
    {
      XMagnifyBitmapLSB(context,pixel_info);
      break;
    }
    case MSBFirst:
    default:
    {
      XMagnifyBitmapMSB(context,pixel_info);
      break;
    }
  }
}

static void XMagnifyMultiBytePixels(const XMagnifyContext *context)
{
  XImage
    *const ximage = context->ximage;

  const unsigned int
    height = context->height,
    magnify = context->magnify,
    width = context->width,
    scanline_pad = context->scanline_pad;

  const int
    x = context->x,
    y = context->y;

  unsigned char
    *const q = context->q;

  unsigned int
    bytes_per_pixel;

  MagnifyMultiByte
    multi_byte;

  /*
    Magnify multi-byte X image.
  */
  bytes_per_pixel=(unsigned int) ximage->bits_per_pixel >> 3;
  multi_byte.width=width;
  multi_byte.magnify=magnify;
  multi_byte.bytes_per_pixel=bytes_per_pixel;
  multi_byte.height=height;
  multi_byte.ximage=ximage;
  multi_byte.x=x;
  multi_byte.y=y;
  multi_byte.scanline_pad=scanline_pad;
  multi_byte.q=q;
  MagnifyRowsMultiByte(&multi_byte);
}

static void XMagnify8BitPixels(const XMagnifyContext *context)
{
  XImage
    *const ximage = context->ximage;

  const unsigned int
    height = context->height,
    magnify = context->magnify,
    width = context->width,
    scanline_pad = context->scanline_pad;

  const int
    x = context->x,
    y = context->y;

  unsigned char
    *const q = context->q;

  Magnify8BitRows
    magnify_rows;

  /*
    Magnify 8 bit X image.
  */
  magnify_rows.height=height;
  magnify_rows.magnify=magnify;
  magnify_rows.ximage=ximage;
  magnify_rows.x=x;
  magnify_rows.y=y;
  magnify_rows.width=width;
  magnify_rows.scanline_pad=scanline_pad;
  magnify_rows.q=q;
  MagnifyRows8Bit(&magnify_rows);
}

#endif
