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

  MagickCore private methods of xwindow-image.c: the XMakeImage matte and
  transform helpers, from XFreeWindowMattePixmap to XSyncAttachedSegment;
  included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_WINDOW_MATTE_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_WINDOW_MATTE_PRIVATE_H

static void XFreeWindowMattePixmap(Display *display,XWindowInfo *window)
{
  (void) XFreePixmap(display,window->matte_pixmap);
  window->matte_pixmap=(Pixmap) NULL;
#if defined(MAGICKCORE_HAVE_SHAPE)
  if (window->shape != MagickFalse)
    XShapeCombineMask(display,window->id,ShapeBounding,0,0,None,ShapeSet);
#endif
}

static void XCopyMatteToPixmap(Display *display,
  const XWindowInfo *window,const unsigned int width,
  const unsigned int height)
{
  GC
    graphics_context;

  XGCValues
    context_values;

  /*
    Copy matte image to matte pixmap.
  */
  context_values.background=0;
  context_values.foreground=1;
  graphics_context=XCreateGC(display,window->matte_pixmap,
    (size_t) (GCBackground | GCForeground),&context_values);
  (void) XPutImage(display,window->matte_pixmap,graphics_context,
    window->matte_image,0,0,0,0,width,height);
  (void) XFreeGC(display,graphics_context);
#if defined(MAGICKCORE_HAVE_SHAPE)
  if (window->shape != MagickFalse)
    XShapeCombineMask(display,window->id,ShapeBounding,0,0,
      window->matte_pixmap,ShapeSet);
#endif
}

static void XCreateWindowMattePixmap(Display *display,
  XWindowInfo *window,const unsigned int width,const unsigned int height)
{
  /*
    Create matte pixmap.
  */
  window->matte_pixmap=XCreatePixmap(display,window->id,width,height,1);
  if (window->matte_pixmap != (Pixmap) NULL)
    XCopyMatteToPixmap(display,window,width,height);
}

static void XMakeXImagePixels(const MakeImageContext make_context,
  const XWindowInfo *window,XImage *ximage,XImage *matte_image)
{
  if (IsLSBFirstXImage(ximage) != MagickFalse)
    XMakeImageLSBFirst(&make_context,window->image,ximage,matte_image);
  else
    XMakeImageMSBFirst(&make_context,window->image,ximage,matte_image);
}

typedef struct _XWindowTransform
{
  Display
    *display;

  XWindowInfo
    *window;

  Image
    *image;

  unsigned int
    width,
    height;

  ExceptionInfo
    *exception;
} XWindowTransform;

static void XResizeWindowImage(const XWindowTransform *transform)
{
  Display
    *const display = transform->display;

  XWindowInfo
    *const window = transform->window;

  Image
    *const image = transform->image;

  const unsigned int
    width = transform->width,
    height = transform->height;

  ExceptionInfo
    *const exception = transform->exception;

  Image
    *resize_image;

  /*
    Resize image.
  */
  resize_image=NewImageList();
  if (IsImageBeyondDisplay(display,window) != MagickFalse)
      resize_image=ResizeImage(window->image,width,height,
        image->filter,exception);
  else if (window->image->storage_class == PseudoClass)
    resize_image=SampleImage(window->image,width,height,
      exception);
  else
    resize_image=ThumbnailImage(window->image,width,height,
      exception);
  if (resize_image != (Image *) NULL)
    {
      if (window->image != image)
        window->image=DestroyImage(window->image);
      window->image=resize_image;
      window->destroy=MagickTrue;
    }
}

static void XTransformWindowImage(const XWindowTransform *transform)
{
  XWindowInfo
    *const window = transform->window;

  Image
    *const image = transform->image;

  const unsigned int
    width = transform->width,
    height = transform->height;

  ExceptionInfo
    *const exception = transform->exception;

  if (window->crop_geometry != (char *) NULL)
    XCropWindowImage(window,image,exception);
  if ((width != (unsigned int) window->image->columns) ||
      (height != (unsigned int) window->image->rows))
    XResizeWindowImage(transform);
}

#if defined(MAGICKCORE_HAVE_SHARED_MEMORY)
static void XRemoveSharedSegment(XShmSegmentInfo *segment_info)
{
  if (segment_info[1].shmid >= 0)
    {
      if (segment_info[1].shmaddr != NULL)
        (void) shmdt(segment_info[1].shmaddr);
      (void) shmctl(segment_info[1].shmid,IPC_RMID,0);
      segment_info[1].shmid=(-1);
      segment_info[1].shmaddr=(char *) NULL;
    }
}

static void XSyncAttachedSegment(Display *display,const Status status)
{
  if (status != False)
    (void) XSync(display,MagickFalse);
}
#endif

#endif
