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

  MagickCore private methods of xwindow-image.c: the LSB image packers, from
  XPackContinuous4BitLSB to XPackContinuousMultiByteLSB; included by that
  file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_LSB_CONTINUOUS_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_LSB_CONTINUOUS_PRIVATE_H

static void XPackContinuous4BitLSB(const XImageRowSource *source,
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
    Convert to contiguous 4 bit continuous-tone X canvas.
  */
  for (y=0; y < (int) canvas->rows; y++)
  {
    p=GetCacheViewVirtualPixels(canvas_view,0,(ssize_t) y,
      canvas->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    q=XPackContinuous4BitRowLSB(canvas,map_info,p,q);
    q+=(ptrdiff_t) scanline_pad;
  }
}

static void XPackContinuous8BitLSB(const XImageRowSource *source,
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

  XStandardColormap
    *const map_info = source->map_info;

  const Quantum
    *p;

  int
    x,
    y;

  unsigned long
    pixel;

  /*
    Convert to contiguous 8 bit continuous-tone X canvas.
  */
  if (resource_info->color_recovery &&
      resource_info->quantize_info->dither_method != NoDitherMethod)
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
    for (x=0; x < (int) canvas->columns; x++)
    {
      pixel=XGammaPixel(canvas,map_info,p);
      *q++=(unsigned char) pixel;
      p+=(ptrdiff_t) GetPixelChannels(canvas);
    }
    q+=(ptrdiff_t) scanline_pad;
  }
}

static magick_attribute((__always_inline__)) inline void XPackRedHigh32Bit(
  const XImageRowSource *source,const XPackBitOrder side,unsigned char *q)
{
  Image
    *const canvas = source->canvas;

  CacheView
    *const canvas_view = source->canvas_view;

  ExceptionInfo
    *const exception = source->exception;

  const Quantum
    *p;

  int
    y;

  /*
    Convert to 32 bit continuous-tone X canvas.
  */
  for (y=0; y < (int) canvas->rows; y++)
  {
    p=GetCacheViewVirtualPixels(canvas_view,0,(ssize_t) y,
      canvas->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    if (IsGammaCorrected() != MagickFalse)
      {
        /*
          Gamma correct canvas.
        */
        q=XPackGammaRedHighRow(canvas,side,p,q);
        continue;
      }
    q=XPackRedHighRow(canvas,side,p,q);
  }
}

static void XPackBlueHigh32BitLSB(const XImageRowSource *source,
  unsigned char *q)
{
  Image
    *const canvas = source->canvas;

  CacheView
    *const canvas_view = source->canvas_view;

  ExceptionInfo
    *const exception = source->exception;

  const Quantum
    *p;

  int
    y;

  /*
    Convert to 32 bit continuous-tone X canvas.
  */
  for (y=0; y < (int) canvas->rows; y++)
  {
    p=GetCacheViewVirtualPixels(canvas_view,0,(ssize_t) y,
      canvas->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    if (IsGammaCorrected() != MagickFalse)
      {
        /*
          Gamma correct canvas.
        */
        q=XPackGammaRGBARowLSB(canvas,p,q);
        continue;
      }
    q=XPackRGBARowLSB(canvas,p,q);
  }
}

static void XPackContinuousMultiByteLSB(const XImageRowSource *source,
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
    Convert to multi-byte continuous-tone X canvas.
  */
  bytes_per_pixel=(unsigned int) (ximage->bits_per_pixel >> 3);
  for (y=0; y < (int) canvas->rows; y++)
  {
    p=GetCacheViewVirtualPixels(canvas_view,0,(ssize_t) y,
      canvas->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    q=XPackContinuousMultiByteRowLSB(source,bytes_per_pixel,
      p,q);
    q+=(ptrdiff_t) scanline_pad;
  }
}

#endif
