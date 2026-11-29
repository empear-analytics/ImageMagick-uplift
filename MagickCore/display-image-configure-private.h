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

  MagickCore private methods of display-image.c: the configure command, from
  XSetPanSizeHints to XConfigureImage, and the crop predicates and helpers,
  from IsNearTopLeftCorner to XCheckSelectionBounds and CropCommandInput;
  included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_CONFIGURE_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_CONFIGURE_PRIVATE_H


/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X C o n f i g u r e I m a g e                                             %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XConfigureImage() creates a new X image.  It also notifies the window
%  manager of the new image size and configures the transient widows.
%
%  The format of the XConfigureImage method is:
%
%      MagickBooleanType XConfigureImage(Display *display,
%        XResourceInfo *resource_info,XWindows *windows,Image *image,
%        ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o display: Specifies a connection to an X server; returned from
%      XOpenDisplay.
%
%    o resource_info: Specifies a pointer to a X11 XResourceInfo structure.
%
%    o windows: Specifies a pointer to a XWindows structure.
%
%    o image: the image.
%
%    o exception: return any errors or warnings in this structure.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static void XSetPanSizeHints(XSizeHints *size_hints,
  const XWindowChanges *window_changes,Display *display,XWindows *windows)
{
  if (size_hints != (XSizeHints *) NULL)
    {
      /*
        Set new size hints.
      */
      size_hints->flags=PSize | PMinSize | PMaxSize;
      size_hints->width=(*window_changes).width;
      size_hints->height=(*window_changes).height;
      size_hints->min_width=size_hints->width;
      size_hints->min_height=size_hints->height;
      size_hints->max_width=size_hints->width;
      size_hints->max_height=size_hints->height;
      (void) XSetNormalHints(display,windows->pan.id,size_hints);
      (void) XFree((void *) size_hints);
    }
}

static void XResizePanWindow(Display *display,XWindows *windows,Image *image)
{
  XSizeHints
    *size_hints;

  XWindowChanges
    window_changes;

  windows->pan.crop_geometry=windows->image.crop_geometry;
  XBestIconSize(display,&windows->pan,image);
  while (((windows->pan.width << 1) < MaxIconSize) &&
         ((windows->pan.height << 1) < MaxIconSize))
  {
    windows->pan.width<<=1;
    windows->pan.height<<=1;
  }
  if (windows->pan.geometry != (char *) NULL)
    (void) XParseGeometry(windows->pan.geometry,&windows->pan.x,&windows->pan.y,
      &windows->pan.width,&windows->pan.height);
  window_changes.width=(int) windows->pan.width;
  window_changes.height=(int) windows->pan.height;
  size_hints=XAllocSizeHints();
  XSetPanSizeHints(size_hints,&window_changes,display,windows);
  (void) XReconfigureWMWindow(display,windows->pan.id,windows->pan.screen,
    (unsigned int) (CWWidth | CWHeight),&window_changes);
}

typedef struct _ConfigureNotifyInput
{
  size_t
    width,
    height;

  ssize_t
    x,
    y;
} ConfigureNotifyInput;

static void XFormatWindowManagerGeometry(XResourceInfo *resource_info,
  char *geometry,Display *display,XWindows *windows)
{
  if (resource_info->image_geometry != (char *) NULL)
    (void) FormatLocaleString(geometry,MagickPathExtent,"%s>!",
      resource_info->image_geometry);
  else
    (void) FormatLocaleString(geometry,MagickPathExtent,"%ux%u+0+0>!",
      XDisplayWidth(display,windows->image.screen),
      XDisplayHeight(display,windows->image.screen));
}

static void XNotifyWindowManager(Display *display,XResourceInfo *resource_info,
  XWindows *windows,const ConfigureNotifyInput *input)
{
  char
    geometry[MagickPathExtent];

  size_t
    height = input->height,
    mask,
    width = input->width;

  ssize_t
    x = input->x,
    y = input->y;

  XWindowChanges
    window_changes;

  XFormatWindowManagerGeometry(resource_info,geometry,display,windows);
  (void) ParseMetaGeometry(geometry,&x,&y,&width,&height);
  window_changes.width=(int) width;
  if (window_changes.width > XDisplayWidth(display,windows->image.screen))
    window_changes.width=XDisplayWidth(display,windows->image.screen);
  window_changes.height=(int) height;
  if (window_changes.height > XDisplayHeight(display,windows->image.screen))
    window_changes.height=XDisplayHeight(display,windows->image.screen);
  mask=(size_t) (CWWidth | CWHeight);
  if (resource_info->backdrop)
    {
      mask|=CWX | CWY;
      window_changes.x=((XDisplayWidth(display,windows->image.screen)/2)-
        ((int) width/2));
      window_changes.y=((XDisplayHeight(display,windows->image.screen)/2)-
        ((int) height/2));
    }
  (void) XReconfigureWMWindow(display,windows->image.id,windows->image.screen,
    (unsigned int) mask,&window_changes);
}

static void XUpdateMagnifyConfiguration(XWindows *windows,Display *display,
  Image *image,ExceptionInfo *exception)
{
  if (windows->magnify.mapped != MagickFalse)
    XMakeMagnifyImage(display,windows,exception);
  XResizePanWindow(display,windows,image);
}

static MagickBooleanType XConfigureImage(const XImageColormapTarget *target,
  Image *image,ExceptionInfo *exception)
{
  Display
    *const display = target->display;

  XResourceInfo
    *const resource_info = target->resource_info;

  XWindows
    *const windows = target->windows;

  ConfigureNotifyInput
    notify;

  MagickStatusType
    status;

  size_t
    height,
    width;

  ssize_t
    x,
    y;

  XWindowChanges
    window_changes;

  /*
    Dismiss if window dimensions are zero.
  */
  width=(unsigned int) windows->image.window_changes.width;
  height=(unsigned int) windows->image.window_changes.height;
  if (resource_info->debug != MagickFalse)
    (void) LogMagickEvent(X11Event,GetMagickModule(),
      "Configure Image: %dx%d=>%.17gx%.17g",windows->image.ximage->width,
      windows->image.ximage->height,(double) width,(double) height);
  if ((width*height) == 0)
    return(MagickTrue);
  x=0;
  y=0;
  /*
    Resize image to fit Image window dimensions.
  */
  XSetCursorState(display,windows,MagickTrue);
  (void) XFlush(display);
  if (((int) width != windows->image.ximage->width) ||
      ((int) height != windows->image.ximage->height))
    image->taint=MagickTrue;
  windows->magnify.x=(int)
    width*windows->magnify.x/windows->image.ximage->width;
  windows->magnify.y=(int)
    height*windows->magnify.y/windows->image.ximage->height;
  windows->image.x=((int) width*windows->image.x/windows->image.ximage->width);
  windows->image.y=((int) height*windows->image.y/
    windows->image.ximage->height);
  {
    const XMakeImageRequest
      image_request = { &windows->image, image, (unsigned int) width,
        (unsigned int) height };

    status=XMakeImage(display,resource_info,&image_request,exception);
  }
  if (status == MagickFalse)
    XNoticeWidget(display,windows,"Unable to configure X image:",
      windows->image.name);
  /*
    Notify window manager of the new configuration.
  */
  notify.width=width;
  notify.height=height;
  notify.x=x;
  notify.y=y;
  XNotifyWindowManager(display,resource_info,windows,&notify);
  (void) XClearWindow(display,windows->image.id);
  XRefreshWindow(display,&windows->image,(XEvent *) NULL);
  /*
    Update Magnify window configuration.
  */
  XUpdateMagnifyConfiguration(windows,display,image,exception);
  /*
    Update icon window configuration.
  */
  windows->icon.crop_geometry=windows->image.crop_geometry;
  XBestIconSize(display,&windows->icon,image);
  window_changes.width=(int) windows->icon.width;
  window_changes.height=(int) windows->icon.height;
  (void) XReconfigureWMWindow(display,windows->icon.id,windows->icon.screen,
    (unsigned int) (CWWidth | CWHeight),&window_changes);
  XSetCursorState(display,windows,MagickFalse);
  return((MagickBooleanType) (status != 0));
}
static inline MagickBooleanType IsNearTopLeftCorner(const int x,const int y,
  const RectangleInfo rectangle)
{
  return((MagickBooleanType) ((x < (int) (rectangle.x+RoiDelta)) &&
    (x > (int) (rectangle.x-RoiDelta)) &&
    (y < (int) (rectangle.y+RoiDelta)) &&
    (y > (int) (rectangle.y-RoiDelta))));
}

static inline MagickBooleanType IsNearBottomLeftCorner(const int x,const int y,
  const RectangleInfo rectangle)
{
  return((MagickBooleanType) ((x < (int) (rectangle.x+RoiDelta)) &&
    (x > (int) (rectangle.x-RoiDelta)) &&
    (y < (int) (rectangle.y+(int) rectangle.height+RoiDelta)) &&
    (y > (int) (rectangle.y+(int) rectangle.height-RoiDelta))));
}

static inline MagickBooleanType IsNearTopRightCorner(const int x,const int y,
  const RectangleInfo rectangle)
{
  return((MagickBooleanType) ((x < (int) (rectangle.x+(int)
    rectangle.width+RoiDelta)) && (x > (int) (rectangle.x+(int)
    rectangle.width-RoiDelta)) && (y < (int) (rectangle.y+RoiDelta)) && (y >
    (int) (rectangle.y-RoiDelta))));
}

static inline MagickBooleanType IsNearBottomRightCorner(const int x,const int y,
  const RectangleInfo rectangle)
{
  return((MagickBooleanType) ((x < (int) (rectangle.x+(int)
    rectangle.width+RoiDelta)) && (x > (int) (rectangle.x+(int)
    rectangle.width-RoiDelta)) && (y < (int) (rectangle.y+(int)
    rectangle.height+RoiDelta)) && (y > (int) (rectangle.y+(int)
    rectangle.height-RoiDelta))));
}

static inline MagickBooleanType IsSelectionMovedOrDone(
  const RectangleInfo rectangle,const int x,const int y,const size_t state)
{
  return((MagickBooleanType) ((((int) rectangle.x != x) &&
    ((int) rectangle.y != y)) || ((state & ExitState) != 0)));
}

static void XShowCropHelp(Display *display,XResourceInfo *resource_info,
  XWindows *windows,const ClipboardMode mode)
{
  switch (mode)
  {
    case CopyMode:
    {
      {
        const XHelpView view = { display, resource_info, windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Image Copy",ImageCopyHelp);
      }
      break;
    }
    case CropMode:
    {
      {
        const XHelpView view = { display, resource_info, windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Image Crop",ImageCropHelp);
      }
      break;
    }
    case CutMode:
    {
      {
        const XHelpView view = { display, resource_info, windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Image Cut",ImageCutHelp);
      }
      break;
    }
  }
}

static void XMapInfoWidget(Display *display,XWindows *windows)
{
  if (windows->info.mapped == MagickFalse)
    (void) XMapWindow(display,windows->info.id);
}

static void XCheckSelectionBounds(XWindows *windows,const int x,const int y,
  RectangleInfo *crop_info)
{
  /*
    Check boundary conditions.
  */
  if ((*crop_info).x < 0)
    (*crop_info).x=0;
  else
    if ((*crop_info).x > (ssize_t) windows->image.ximage->width)
      (*crop_info).x=(ssize_t) windows->image.ximage->width;
  if ((int) (*crop_info).x < x)
    (*crop_info).width=(unsigned int) (x-(*crop_info).x);
  else
    {
      (*crop_info).width=(unsigned int) ((*crop_info).x-x);
      (*crop_info).x=(ssize_t) x;
    }
  if ((*crop_info).y < 0)
    (*crop_info).y=0;
  else
    if ((*crop_info).y > (ssize_t) windows->image.ximage->height)
      (*crop_info).y=(ssize_t) windows->image.ximage->height;
  if ((int) (*crop_info).y < y)
    (*crop_info).height=(unsigned int) (y-(*crop_info).y);
  else
    {
      (*crop_info).height=(unsigned int) ((*crop_info).y-y);
      (*crop_info).y=(ssize_t) y;
    }
}

typedef struct _CropCommandInput
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  ClipboardMode
    mode;

  RectangleInfo
    highlight_info;

  const char
    **RectifyModeMenu;

  const ModeType
    *RectifyCommands;
} CropCommandInput;

#endif
