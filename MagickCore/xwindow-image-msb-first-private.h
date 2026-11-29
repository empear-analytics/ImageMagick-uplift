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

  MagickCore private methods of xwindow-image.c: the MSB canvas packers,
  from XPackColormappedMSB to XMakeImageMSBFirst; included by that file
  only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_MSB_FIRST_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_MSB_FIRST_PRIVATE_H

static void XPackColormappedMSB(const XImage *ximage,
  const XImageRowSource row_source,unsigned char *q)
{
  switch (ximage->bits_per_pixel)
  {
    case 2:
    {
      XPackColormapped2BitMSB(&row_source,q);
      break;
    }
    case 4:
    {
      XPackColormapped4Bit(&row_source,XPackMSBFirst,q);
      break;
    }
    case 6:
    case 8:
    {
      XPackColormapped8BitMSB(&row_source,q);
      break;
    }
    default:
    {
      XPackColormappedMultiByteMSB(&row_source,q);
      break;
    }
  }
}

static void XPackContinuousMSB(const XImage *ximage,
  const XStandardColormap *map_info,const XImageRowSource row_source,
  unsigned char *q)
{
  switch (ximage->bits_per_pixel)
  {
    case 2:
    {
      XPackContinuous2BitMSB(&row_source,q);
      break;
    }
    case 4:
    {
      XPackContinuous4BitMSB(&row_source,q);
      break;
    }
    case 6:
    case 8:
    {
      XPackContinuous8BitMSB(&row_source,q);
      break;
    }
    default:
    {
      if (IsRedHigh32BitMap(ximage,map_info) != MagickFalse)
        XPackRedHigh32Bit(&row_source,XPackMSBFirst,q);
      else
        if (IsBlueHigh32BitMap(ximage,map_info) != MagickFalse)
          XPackBlueHigh32BitMSB(&row_source,q);
        else
          XPackContinuousMultiByteMSB(&row_source,q);
      break;
    }
  }
}

static void XPackMatteImageMSB(const MakeImageContext *make_context,
  const XCanvasPacking *packing)
{
  ExceptionInfo
    *const exception = make_context->exception;

  Image
    *const canvas = packing->canvas;

  CacheView
    *const canvas_view = packing->canvas_view;

  XImage
    *const matte_image = packing->matte_image;

  const Quantum
    *p;

  int
    x = packing->x,
    y;

  unsigned char
    *q;

  unsigned int
    scanline_pad;

  if (matte_image != (XImage *) NULL)
    {
      /*
        Initialize matte canvas.
      */
      scanline_pad=(unsigned int) (matte_image->bytes_per_line-
        ((matte_image->width*matte_image->bits_per_pixel) >> 3));
      q=(unsigned char *) matte_image->data;
      for (y=0; y < (int) canvas->rows; y++)
      {
        p=GetCacheViewVirtualPixels(canvas_view,0,(ssize_t) y,canvas->columns,1,
          exception);
        if (p == (const Quantum *) NULL)
          break;
        q=XPackMatteRowMSB(canvas,p,q,&x);
        q+=(ptrdiff_t) scanline_pad;
      }
    }
}

static void XPackBitmapImageMSB(const MakeImageContext *make_context,
  const XCanvasPacking *packing,unsigned char *q)
{
  const XWindowInfo
    *const window = make_context->window;

  ExceptionInfo
    *const exception = make_context->exception;

  Image
    *const image = packing->image;

  Image
    *const canvas = packing->canvas;

  CacheView
    *const canvas_view = packing->canvas_view;

  const unsigned int
    scanline_pad = packing->scanline_pad;

  const Quantum
    *p;

  int
    y;

  unsigned short
    polarity;

  unsigned char
    background,
    foreground;

  XBitmapPacking
    bitmap;

  /*
    Convert canvas to big-endian bitmap.
  */
  background=(unsigned char)
    (XPixelIntensity(&window->pixel_info->foreground_color) <
     XPixelIntensity(&window->pixel_info->background_color) ?  0x01 : 0x00);
  foreground=(unsigned char)
    (XPixelIntensity(&window->pixel_info->background_color) <
     XPixelIntensity(&window->pixel_info->foreground_color) ?  0x01 : 0x00);
  polarity=(unsigned short) ((GetPixelInfoIntensity(image,
    &canvas->colormap[0])) < ((double) QuantumRange/2.0) ? 1 : 0);
  if (canvas->colors == 2)
    polarity=GetPixelInfoIntensity(image,&canvas->colormap[0]) <
      GetPixelInfoIntensity(image,&canvas->colormap[1]);
  bitmap.canvas=canvas;
  bitmap.polarity=polarity;
  bitmap.background=background;
  bitmap.foreground=foreground;
  bitmap.canvas_view=canvas_view;
  bitmap.exception=exception;
  bitmap.scanline_pad=scanline_pad;
  for (y=0; y < (int) canvas->rows; y++)
  {
    p=GetCacheViewVirtualPixels(canvas_view,0,(ssize_t) y,canvas->columns,1,
      exception);
    if (p == (const Quantum *) NULL)
      break;
    q=XPackBitmapRowMSB(&bitmap,p,q);
    q+=(ptrdiff_t) scanline_pad;
  }
}

typedef struct _XCanvasConversion
{
  Image
    *image,
    *canvas;

  XImage
    *ximage,
    *matte_image;
} XCanvasConversion;

static void XPackCanvasMSB(const MakeImageContext *make_context,
  const XCanvasConversion *conversion)
{
  const XResourceInfo
    *const resource_info = make_context->resource_info;

  const XWindowInfo
    *const window = make_context->window;

  ExceptionInfo
    *const exception = make_context->exception;

  Image
    *const image = conversion->image;

  XImage
    *const ximage = conversion->ximage;

  XImage
    *const matte_image = conversion->matte_image;

  Image
    *canvas = conversion->canvas;

  CacheView
    *canvas_view;

  int
    x;

  unsigned char
    *q;

  unsigned int
    scanline_pad;

  unsigned long
    *pixels;

  XStandardColormap
    *map_info;

  XCanvasPacking
    packing;

  XImageRowSource
    row_source;

  scanline_pad=(unsigned int) (ximage->bytes_per_line-((ximage->width*
    ximage->bits_per_pixel) >> 3));
  map_info=window->map_info;
  pixels=window->pixel_info->pixels;
  q=(unsigned char *) ximage->data;
  x=0;
  canvas_view=AcquireVirtualCacheView(canvas,exception);
  row_source.canvas=canvas;
  row_source.canvas_view=canvas_view;
  row_source.exception=exception;
  row_source.resource_info=resource_info;
  row_source.ximage=ximage;
  row_source.scanline_pad=scanline_pad;
  row_source.pixels=pixels;
  row_source.map_info=map_info;
  packing.image=image;
  packing.canvas=canvas;
  packing.canvas_view=canvas_view;
  packing.matte_image=matte_image;
  packing.scanline_pad=scanline_pad;
  packing.x=x;
  if (ximage->format == XYBitmap)
    XPackBitmapImageMSB(make_context,&packing,q);
  else
    if (window->pixel_info->colors != 0)
      XPackColormappedMSB(ximage,row_source,q);
    else
      XPackContinuousMSB(ximage,map_info,row_source,q);
  XPackMatteImageMSB(make_context,&packing);
  canvas_view=DestroyCacheView(canvas_view);
  if (canvas != image)
    canvas=DestroyImage(canvas);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X M a k e I m a g e M S B F i r s t                                       %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XMakeImageMSBFirst() initializes the pixel data of an X11 Image.  The X
%  image pixels are copied in most-significant bit and byte first order.  The
%  server's scanline pad is also respected. Rather than using one or two
%  general cases, many special cases are found here to help speed up the image
%  conversion.
%
%  The format of the XMakeImageMSBFirst method is:
%
%      XMakeImageMSBFirst(resource_info,window,image,ximage,matte_image,
%        ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o resource_info: Specifies a pointer to a X11 XResourceInfo structure.
%
%    o window: Specifies a pointer to a XWindowInfo structure.
%
%    o image: the image.
%
%    o ximage: Specifies a pointer to a XImage structure;  returned from
%      XCreateImage.
%
%    o matte_image: Specifies a pointer to a XImage structure;  returned from
%      XCreateImage.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static void XMakeImageMSBFirst(const MakeImageContext *make_context,
  Image *image,XImage *ximage,XImage *matte_image)
{
  const XResourceInfo
    *const resource_info = make_context->resource_info;

  const XWindowInfo
    *const window = make_context->window;

  ExceptionInfo
    *const exception = make_context->exception;

  Image
    *canvas;

  XCanvasConversion
    conversion;

  assert(resource_info != (XResourceInfo *) NULL);
  assert(window != (XWindowInfo *) NULL);
  assert(image != (Image *) NULL);
  if (IsEventLogging() != MagickFalse)
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"%s",image->filename);
  canvas=image;
  if (IsImmutableAlphaImage(window,image) != MagickFalse)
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
      if (pattern != (Image *) NULL)
        {
          canvas=CloneImage(image,0,0,MagickTrue,exception);
          if (canvas == (Image *) NULL)
            return;
          (void) CompositeImage(canvas,pattern,DstOverCompositeOp,MagickFalse,
            0,0,exception);
          pattern=DestroyImage(pattern);
        }
    }
  conversion.image=image;
  conversion.canvas=canvas;
  conversion.ximage=ximage;
  conversion.matte_image=matte_image;
  XPackCanvasMSB(make_context,&conversion);
}

#endif
