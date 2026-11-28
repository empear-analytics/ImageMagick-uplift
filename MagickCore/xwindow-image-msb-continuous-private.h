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
  XPackContinuous8BitMSB to XPackMatteRowMSB; included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_MSB_CONTINUOUS_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_MSB_CONTINUOUS_PRIVATE_H

static void XPackContinuous8BitMSB(const XImageRowSource *source,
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
    y;

  /*
    Convert to 8 bit continuous-tone X canvas.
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
    q=XPackContinuous8BitRowMSB(canvas,map_info,p,q);
    q+=(ptrdiff_t) scanline_pad;
  }
}

static void XPackBlueHigh32BitMSB(const XImageRowSource *source,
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
        q=XPackGammaABGRRowMSB(canvas,p,q);
        continue;
      }
    q=XPackABGRRowMSB(canvas,p,q);
  }
}

static void XPackContinuousMultiByteMSB(const XImageRowSource *source,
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
    q=XPackContinuousMultiByteRowMSB(source,bytes_per_pixel,p,q);
    q+=(ptrdiff_t) scanline_pad;
  }
}

static unsigned char *XPackBitmapRowMSB(const XBitmapPacking *bitmap,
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
  for (x=(int) canvas->columns-1; x >= 0; x--)
  {
    byte<<=1;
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
    *q=byte << (8-bit);
  return(q);
}

static unsigned char *XPackMatteRowMSB(const Image *canvas,const Quantum *p,
  unsigned char *q,int *x)
{
  unsigned char
    bit,
    byte;

  bit=0;
  byte=0;
  for ((*x)=(int) canvas->columns-1; (*x) >= 0; (*x)--)
  {
    byte<<=1;
    if (GetPixelAlpha(canvas,p) > (QuantumRange/2))
      byte|=0x01;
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
    *q=byte << (8-bit);
  return(q);
}

#endif
