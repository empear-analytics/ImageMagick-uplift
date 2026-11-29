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

  MagickCore private methods of xwindow-image.c: the MSB image packers, from
  XPackColormapped2BitMSB to XPackContinuous4BitMSB; included by that file
  only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_MSB_COLORMAPPED_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_MSB_COLORMAPPED_PRIVATE_H

static void XPackColormapped2BitMSB(const XImageRowSource *source,
  unsigned char *q)
{
  Image
    *const canvas = source->canvas;

  CacheView
    *const canvas_view = source->canvas_view;

  ExceptionInfo
    *const exception = source->exception;

  const unsigned int
    scanline_pad = source->scanline_pad;

  unsigned long
    *const pixels = source->pixels;

  const Quantum
    *p;

  int
    y;

  /*
    Convert to 2 bit color-mapped X canvas.
  */
  for (y=0; y < (int) canvas->rows; y++)
  {
    p=GetCacheViewVirtualPixels(canvas_view,0,(ssize_t) y,
      canvas->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    q=XPackColormapped2BitRowMSB(canvas,pixels,p,q);
    q+=(ptrdiff_t) scanline_pad;
  }
}

static void XPackColormapped8BitMSB(const XImageRowSource *source,
  unsigned char *q)
{
  Image
    *const canvas = source->canvas;

  CacheView
    *const canvas_view = source->canvas_view;

  ExceptionInfo
    *const exception = source->exception;

  const XResourceInfo
    *const resource_info = source->resource_info;

  XImage
    *const ximage = source->ximage;

  const unsigned int
    scanline_pad = source->scanline_pad;

  unsigned long
    *const pixels = source->pixels;

  const Quantum
    *p;

  int
    y;

  /*
    Convert to 8 bit color-mapped X canvas.
  */
  if ((resource_info->color_recovery != MagickFalse) &&
      (resource_info->quantize_info->dither_method != NoDitherMethod))
    {
      XDitherImage(canvas,ximage,exception);
      return;
    }
  for (y=0; y < (int) canvas->rows; y++)
  {
    p=GetCacheViewVirtualPixels(canvas_view,0,(ssize_t) y,
      canvas->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    q=XPackColormapped8BitRowMSB(canvas,pixels,p,q);
    q+=(ptrdiff_t) scanline_pad;
  }
}

static void XPackColormappedMultiByteMSB(const XImageRowSource *source,
  unsigned char *q)
{
  Image
    *const canvas = source->canvas;

  CacheView
    *const canvas_view = source->canvas_view;

  ExceptionInfo
    *const exception = source->exception;

  XImage
    *const ximage = source->ximage;

  const unsigned int
    scanline_pad = source->scanline_pad;

  const Quantum
    *p;

  int
    y;

  unsigned int
    bytes_per_pixel;

  /*
    Convert to 8 bit color-mapped X canvas.
  */
  bytes_per_pixel=(unsigned int) (ximage->bits_per_pixel >> 3);
  for (y=0; y < (int) canvas->rows; y++)
  {
    p=GetCacheViewVirtualPixels(canvas_view,0,(ssize_t) y,
      canvas->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    q=XPackColormappedMultiByteRowMSB(source,bytes_per_pixel,p,q);
    q+=(ptrdiff_t) scanline_pad;
  }
}

static void XPackContinuous2BitMSB(const XImageRowSource *source,
  unsigned char *q)
{
  Image
    *const canvas = source->canvas;

  CacheView
    *const canvas_view = source->canvas_view;

  ExceptionInfo
    *const exception = source->exception;

  const unsigned int
    scanline_pad = source->scanline_pad;

  XStandardColormap
    *const map_info = source->map_info;

  const Quantum
    *p;

  int
    y;

  /*
    Convert to 4 bit continuous-tone X canvas.
  */
  for (y=0; y < (int) canvas->rows; y++)
  {
    p=GetCacheViewVirtualPixels(canvas_view,0,(ssize_t) y,
      canvas->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    q=XPackContinuous2BitRowMSB(canvas,map_info,p,q);
    q+=(ptrdiff_t) scanline_pad;
  }
}

static void XPackContinuous4BitMSB(const XImageRowSource *source,
  unsigned char *q)
{
  Image
    *const canvas = source->canvas;

  CacheView
    *const canvas_view = source->canvas_view;

  ExceptionInfo
    *const exception = source->exception;

  const unsigned int
    scanline_pad = source->scanline_pad;

  XStandardColormap
    *const map_info = source->map_info;

  const Quantum
    *p;

  int
    y;

  /*
    Convert to 4 bit continuous-tone X canvas.
  */
  for (y=0; y < (int) canvas->rows; y++)
  {
    p=GetCacheViewVirtualPixels(canvas_view,0,(ssize_t) y,
      canvas->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    q=XPackContinuous4BitRowMSB(canvas,map_info,p,q);
    q+=(ptrdiff_t) scanline_pad;
  }
}

#endif
