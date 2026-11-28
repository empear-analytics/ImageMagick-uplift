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

  MagickCore private methods of xwindow-image.c: the XMakeMagnifyImage
  window helpers, from XShowMagnifyPixelColor to XGetMagnifyOriginY;
  included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_MAGNIFY_WINDOW_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_MAGNIFY_WINDOW_PRIVATE_H

static void XShowMagnifyPixelColor(Display *display,XWindows *windows,
  ExceptionInfo *exception)
{
  char
    tuple[MagickPathExtent];

  int
    x,
    y;

  PixelInfo
    pixel;

  unsigned int
    height;

  /*
    Show center pixel color.
  */
  (void) GetOneVirtualPixelInfo(windows->image.image,TileVirtualPixelMethod,
    (ssize_t) windows->magnify.x,(ssize_t) windows->magnify.y,&pixel,exception);
  (void) FormatLocaleString(tuple,MagickPathExtent,"%d,%d: ",
    windows->magnify.x,windows->magnify.y);
  (void) ConcatenateMagickString(tuple,"(",MagickPathExtent);
  ConcatenateColorComponent(&pixel,RedPixelChannel,X11Compliance,tuple);
  (void) ConcatenateMagickString(tuple,",",MagickPathExtent);
  ConcatenateColorComponent(&pixel,GreenPixelChannel,X11Compliance,tuple);
  (void) ConcatenateMagickString(tuple,",",MagickPathExtent);
  ConcatenateColorComponent(&pixel,BluePixelChannel,X11Compliance,tuple);
  if (pixel.colorspace == CMYKColorspace)
    {
      (void) ConcatenateMagickString(tuple,",",MagickPathExtent);
      ConcatenateColorComponent(&pixel,BlackPixelChannel,X11Compliance,tuple);
    }
  if (pixel.alpha_trait != UndefinedPixelTrait)
    {
      (void) ConcatenateMagickString(tuple,",",MagickPathExtent);
      ConcatenateColorComponent(&pixel,AlphaPixelChannel,X11Compliance,tuple);
    }
  (void) ConcatenateMagickString(tuple,")",MagickPathExtent);
  height=(unsigned int) (windows->magnify.font_info->ascent+
    windows->magnify.font_info->descent);
  x=windows->magnify.font_info->max_bounds.width >> 1;
  y=windows->magnify.font_info->ascent+(int) (height >> 2);
  (void) XDrawImageString(display,windows->magnify.pixmap,
    windows->magnify.annotate_context,x,y,tuple,(int) strlen(tuple));
  GetColorTuple(&pixel,MagickTrue,tuple);
  y+=(int) height;
  (void) XDrawImageString(display,windows->magnify.pixmap,
    windows->magnify.annotate_context,x,y,tuple,(int) strlen(tuple));
  (void) QueryColorname(windows->image.image,&pixel,SVGCompliance,tuple,
    exception);
  y+=(int) height;
  (void) XDrawImageString(display,windows->magnify.pixmap,
    windows->magnify.annotate_context,x,y,tuple,(int) strlen(tuple));
}

static int XGetMagnifyPixmapX(const XWindows *windows,const XImage *ximage,
  const unsigned int width,const unsigned int magnify)
{
  int
    x;

  x=windows->magnify.x-(int) ((width/magnify) >> 1);
  if (x < 0)
    x=((int) (width >> 1)-windows->magnify.x*(int) magnify);
  else
    if (x > (ximage->width-(int) (width/magnify)))
      x=(int) ((ximage->width-windows->magnify.x)*(int) magnify-(int)
        (width >> 1));
    else
      x=0;
  return(x);
}

static int XGetMagnifyPixmapY(const XWindows *windows,const XImage *ximage,
  const unsigned int height,const unsigned int magnify)
{
  int
    y;

  y=windows->magnify.y-(int) ((height/magnify) >> 1);
  if (y < 0)
    y=((int) (height >> 1)-windows->magnify.y*(int) magnify);
  else
    if (y > (ximage->height-(int) (height/magnify)))
      y=(int) ((ximage->height-windows->magnify.y)*(int) magnify-(int)
        (height >> 1));
    else
      y=0;
  return(y);
}

static void XHighlightMagnifyCenter(Display *display,XWindows *windows,
  const unsigned int magnify)
{
  RectangleInfo
    highlight_info;

  /*
    Highlight center pixel.
  */
  highlight_info.x=(ssize_t) windows->magnify.width >> 1;
  highlight_info.y=(ssize_t) windows->magnify.height >> 1;
  highlight_info.width=magnify;
  highlight_info.height=magnify;
  (void) XDrawRectangle(display,windows->magnify.pixmap,
    windows->magnify.highlight_context,(int) highlight_info.x,
    (int) highlight_info.y,(unsigned int) highlight_info.width-1,
    (unsigned int) highlight_info.height-1);
  if (magnify > 2)
    (void) XDrawRectangle(display,windows->magnify.pixmap,
      windows->magnify.annotate_context,(int) highlight_info.x+1,
      (int) highlight_info.y+1,(unsigned int) highlight_info.width-3,
      (unsigned int) highlight_info.height-3);
}

static int XGetMagnifyOriginX(XWindows *windows,const XImage *ximage,
  const unsigned int width,const unsigned int magnify)
{
  int
    x;

  if ((windows->magnify.x < 0) ||
      (windows->magnify.x >= windows->image.ximage->width))
    windows->magnify.x=windows->image.ximage->width >> 1;
  x=windows->magnify.x-(int) ((width/magnify) >> 1);
  if (x < 0)
    x=0;
  else
    if (x > (ximage->width-(int) (width/magnify)))
      x=ximage->width-(int) (width/magnify);
  return(x);
}

static int XGetMagnifyOriginY(XWindows *windows,const XImage *ximage,
  const unsigned int height,const unsigned int magnify)
{
  int
    y;

  if ((windows->magnify.y < 0) ||
      (windows->magnify.y >= windows->image.ximage->height))
    windows->magnify.y=windows->image.ximage->height >> 1;
  y=windows->magnify.y-(int) ((height/magnify) >> 1);
  if (y < 0)
    y=0;
  else
    if (y > (ximage->height-(int) (height/magnify)))
      y=ximage->height-(int) (height/magnify);
  return(y);
}

#endif
