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

  MagickCore private methods of xwindow-image.c: the XMakeImage replace and
  convert helpers, from XReplaceWindowXImage to XAssignWindowImage; included
  by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_WINDOW_CONVERT_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_WINDOW_CONVERT_PRIVATE_H

static void XReplaceWindowXImage(Display *display,XWindowInfo *window,
  XImage *ximage)
{
  if (window->ximage != (XImage *) NULL)
    XDestroyWindowXImage(display,window);
#if defined(MAGICKCORE_HAVE_SHARED_MEMORY)
  if (window->segment_info != (XShmSegmentInfo *) NULL)
    {
      XShmSegmentInfo
        *segment_info;

      segment_info=(XShmSegmentInfo *) window->segment_info;
      segment_info[0]=segment_info[1];
    }
#endif
  window->ximage=ximage;
}

static XImage *XReplaceWindowMatteImage(Display *display,XWindowInfo *window,
  unsigned int width,unsigned int height)
{
  XImage
    *matte_image;

  matte_image=(XImage *) NULL;
  if ((IsShapedImageWindow(window) != MagickFalse) &&
      (IsShapeWithinDisplay(display,window,width,height) != MagickFalse))
    matte_image=XCreateMatteXImage(display,window,width,height);
  if (window->matte_image != (XImage *) NULL)
    XDestroyWindowMatteImage(window);
  window->matte_image=matte_image;
  if (window->matte_pixmap != (Pixmap) NULL)
    XFreeWindowMattePixmap(display,window);
  window->stasis=MagickFalse;
  return(matte_image);
}

typedef struct _XMakeImageSource
{
  Display
    *display;

  const XResourceInfo
    *resource_info;

  XWindowInfo
    *window;

  ExceptionInfo
    *exception;

  int
    depth,
    format;

  unsigned int
    width,
    height;
} XMakeImageSource;

static MagickBooleanType XCreateWindowXImage(const XMakeImageSource *source,
  XImage **ximage)
{
  Display
    *const display = source->display;

  XWindowInfo
    *const window = source->window;

  const int
    depth = source->depth,
    format = source->format;

  const unsigned int
    width = source->width,
    height = source->height;

  *ximage=XAttachSharedXImage(display,window,*ximage);
  if (window->shared_memory == MagickFalse)
    *ximage=XCreateImage(display,window->visual,(unsigned int) depth,format,0,
      (char *) NULL,width,height,XBitmapPad(display),0);
  if (*ximage == (XImage *) NULL)
    {
      /*
        Unable to create X image.
      */
      (void) XCheckDefineCursor(display,window->id,window->cursor);
      return(MagickFalse);
    }
  if ((GetLogEventMask() & X11Event) != 0)
    XLogXImage(*ximage);
  if (window->shared_memory == MagickFalse)
    XAcquireXImageData(*ximage);
  if ((*ximage)->data == (char *) NULL)
    {
      /*
        Unable to allocate pixel data.
      */
      XDestroyImage(*ximage);
      *ximage=(XImage *) NULL;
      (void) XCheckDefineCursor(display,window->id,window->cursor);
      return(MagickFalse);
    }
  return(MagickTrue);
}

static MagickBooleanType XConvertWindowXImage(const XMakeImageSource *source,
  XImage *ximage)
{
  Display
    *const display = source->display;

  const XResourceInfo
    *const resource_info = source->resource_info;

  XWindowInfo
    *const window = source->window;

  ExceptionInfo
    *const exception = source->exception;

  const unsigned int
    width = source->width,
    height = source->height;

  XImage
    *matte_image;

  XReplaceWindowXImage(display,window,ximage);
  matte_image=XReplaceWindowMatteImage(display,window,width,height);
  /*
    Convert pixels to X image data.
  */
  if (window->image != (Image *) NULL)
    {
      const MakeImageContext
        make_context = { resource_info, window, exception };

      XMakeXImagePixels(make_context,window,ximage,matte_image);
    }
  if (window->matte_image != (XImage *) NULL)
    XCreateWindowMattePixmap(display,window,width,height);
  (void) XMakePixmap(display,resource_info,window);
  /*
    Restore cursor.
  */
  (void) XCheckDefineCursor(display,window->id,window->cursor);
  return(MagickTrue);
}

static void XAssignWindowImage(XWindowInfo *window,Image *image)
{
  if (window->destroy)
    window->image=DestroyImage(window->image);
  window->image=image;
  window->destroy=MagickFalse;
}

#endif
