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

  MagickCore private methods of display-image.c: the composite command, from
  XCompositeEvent to XCompositeImage; included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_COMPOSITE_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_COMPOSITE_PRIVATE_H

static void XCompositeEvent(const CompositeCommandInput *input,XEvent *event,
  const Cursor cursor,const CompositeEventTargets *targets)
{
  Display
    *const display = input->display;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  RectangleInfo
    *const composite_info = targets->composite_info;

  int
    x,
    y;

  switch ((*event).type)
  {
    case ButtonPress:
    {
      XCompositePress(input,event,cursor,targets);
      break;
    }
    case ButtonRelease:
    {
      XCompositeRelease(input,event,targets);
      break;
    }
    case Expose:
      break;
    case KeyPress:
    {
      XCompositeKeyPress(input,event,targets);
      break;
    }
    case MotionNotify:
    {
      /*
        Map and unmap Info widget as text cursor crosses its boundaries.
      */
      x=(*event).xmotion.x;
      y=(*event).xmotion.y;
      XTrackInfoWidget(display,windows,x,y);
      (*composite_info).x=(ssize_t) windows->image.x+x;
      (*composite_info).y=(ssize_t) windows->image.y+y;
      break;
    }
    default:
    {
      if (resource_info->debug != MagickFalse)
        (void) LogMagickEvent(X11Event,GetMagickModule(),"Event type: %d",
          (*event).type);
      break;
    }
  }
}

static void XShowCompositeOffset(XWindows *windows,char *text,
  RectangleInfo *composite_info,Display *display)
{
  if (windows->info.mapped != MagickFalse)
    {
      /*
        Display pointer position.
      */
      (void) FormatLocaleString(text,MagickPathExtent," %+ld%+ld ",
        (long) (*composite_info).x,(long) (*composite_info).y);
      XInfoWidget(display,windows,text);
    }
}

static void XCompositeStep(const CompositeCommandInput *input,
  const Cursor cursor,const CompositeEventTargets *targets)
{
  Display
    *const display = input->display;

  ExceptionInfo
    *const exception = input->exception;

  XWindows
    *const windows = input->windows;

  CompositeOperator
    *const compose = targets->compose;

  RectangleInfo
    *const composite_info = targets->composite_info;

  size_t
    *const state = targets->state;

  char
    text[MagickPathExtent];

  RectangleInfo
    highlight_info;

  XEvent
    event;

  XShowCompositeOffset(windows,text,composite_info,display);
  highlight_info=(*composite_info);
  highlight_info.x=(*composite_info).x-windows->image.x;
  highlight_info.y=(*composite_info).y-windows->image.y;
  XHighlightRectangle(display,windows->image.id,
    windows->image.highlight_context,&highlight_info);
  /*
    Wait for next event.
  */
  XScreenEvent(display,windows,&event,exception);
  XHighlightRectangle(display,windows->image.id,
    windows->image.highlight_context,&highlight_info);
  if (XCompositeCommandBlock(input,&event,compose,state) != MagickFalse)
    return;
  XCompositeEvent(input,&event,cursor,targets);
}

static void XCompositeScaleLocation(const Image *image,
  const XWindows *windows,RectangleInfo *composite_info)
{
  double
    scale_factor;

  int
    x,
    y;

  unsigned int
    height,
    width;

  width=(unsigned int) image->columns;
  height=(unsigned int) image->rows;
  x=0;
  y=0;
  if (windows->image.crop_geometry != (char *) NULL)
    (void) XParseGeometry(windows->image.crop_geometry,&x,&y,&width,&height);
  scale_factor=(double) width/windows->image.ximage->width;
  (*composite_info).x+=x;
  (*composite_info).x=(ssize_t) (scale_factor*(*composite_info).x+0.5);
  (*composite_info).width=(unsigned int) (scale_factor*
    (*composite_info).width+0.5);
  scale_factor=(double) height/windows->image.ximage->height;
  (*composite_info).y+=y;
  (*composite_info).y=(ssize_t) (scale_factor*(*composite_info).y+0.5);
  (*composite_info).height=(unsigned int) (scale_factor*
    (*composite_info).height+0.5);
}

static const char
  *const CompositeEditMenu[] =
  {
    "Operators",
    "Dissolve",
    "Displace",
    "Help",
    "Dismiss",
    (char *) NULL
  };

static const ModeType
  CompositeEditCommands[] =
  {
    CompositeOperatorsCommand,
    CompositeDissolveCommand,
    CompositeDisplaceCommand,
    CompositeHelpCommand,
    CompositeDismissCommand
  };

static MagickBooleanType XCompositeIntoImage(
  const CompositeCommandInput *input,Image *image,Image *composite_image,
  RectangleInfo composite_info)
{
  char
    *const displacement_geometry = input->displacement_geometry;

  CompositeOperator
    *const compose = input->targets.compose;

  Display
    *const display = input->display;

  double
    *const blend = input->targets.blend;

  ExceptionInfo
    *const exception = input->exception;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  const XImageColormapTarget
    cmap_target = { display, resource_info, windows };

  /*
    Image compositing is relative to image configuration.
  */
  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  XCompositeScaleLocation(image,windows,&composite_info);
  if ((composite_info.width != composite_image->columns) ||
      (composite_info.height != composite_image->rows))
    {
      Image
        *resize_image;

      /*
        Scale composite image.
      */
      resize_image=ResizeImage(composite_image,composite_info.width,
        composite_info.height,composite_image->filter,exception);
      composite_image=DestroyImage(composite_image);
      if (resize_image == (Image *) NULL)
        {
          XSetCursorState(display,windows,MagickFalse);
          return(MagickFalse);
        }
      composite_image=resize_image;
    }
  if ((*compose) == DisplaceCompositeOp)
    (void) SetImageArtifact(composite_image,"compose:args",
      displacement_geometry);
  if (XCreateBlendMattes(image,composite_image,(*blend),exception) == MagickFalse)
    return(MagickFalse);
  /*
    Composite image with X Image window.
  */
  (void) CompositeImage(image,composite_image,(*compose),MagickTrue,
    composite_info.x,composite_info.y,exception);
  composite_image=DestroyImage(composite_image);
  XSetCursorState(display,windows,MagickFalse);
  /*
    Update image configuration.
  */
  XConfigureImageColormap(&cmap_target,image,exception);
  (void) XConfigureImage(&cmap_target,image,exception);
  return(MagickTrue);
}

static Image *XReadCompositeImage(const CompositeCommandInput *input,
  const char *filename)
{
  Display
    *const display = input->display;

  ExceptionInfo
    *const exception = input->exception;

  Image
    *composite_image;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  (void) CopyMagickString(resource_info->image_info->filename,filename,
    MagickPathExtent);
  composite_image=ReadImage(resource_info->image_info,exception);
  CatchException(exception);
  XSetCursorState(display,windows,MagickFalse);
  return(composite_image);
}

static void XStartCompositeTracking(Display *display,XWindows *windows,
  RectangleInfo *composite_info)
{
  int
    x,
    y;

  XQueryPosition(display,windows->image.id,&x,&y);
  (void) XSelectInput(display,windows->image.id,
    windows->image.attributes.event_mask | PointerMotionMask);
  (*composite_info).x=(ssize_t) windows->image.x+x;
  (*composite_info).y=(ssize_t) windows->image.y+y;
  (*composite_info).width=0;
  (*composite_info).height=0;
}


/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X C o m p o s i t e I m a g e                                             %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XCompositeImage() requests an image name from the user, reads the image and
%  composites it with the X window image at a location the user chooses with
%  the pointer.
%
%  The format of the XCompositeImage method is:
%
%      MagickBooleanType XCompositeImage(Display *display,
%        XResourceInfo *resource_info,XWindows *windows,Image *image,
%        ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o display: Specifies a connection to an X server;  returned from
%      XOpenDisplay.
%
%    o resource_info: Specifies a pointer to a X11 XResourceInfo structure.
%
%    o windows: Specifies a pointer to a XWindows structure.
%
%    o image: the image; returned from ReadImage.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static MagickBooleanType XCompositeImage(const XImageColormapTarget *target,
  Image *image,ExceptionInfo *exception)
{
  Display
    *const display = target->display;

  XResourceInfo
    *const resource_info = target->resource_info;

  XWindows
    *const windows = target->windows;

  static char
    displacement_geometry[MagickPathExtent] = "30x30",
    filename[MagickPathExtent] = "\0";

  static CompositeOperator
    compose = CopyCompositeOp;

  Cursor
    cursor;

  Image
    *composite_image;

  double
    blend;

  RectangleInfo
    composite_info;

  size_t
    state;

  const CompositeTargets
    targets = { &blend, &compose };

  const CompositeEventTargets
    event_targets = { &composite_image, &state, &composite_info,
      &compose };

  const CompositeCommandInput
    command_input = { display, resource_info, windows, CompositeEditCommands,
      CompositeEditMenu, displacement_geometry, targets, exception };

  /*
    Request image file name from user.
  */
  XFileBrowserWidget(display,windows,"Composite",filename);
  if (*filename == '\0')
    return(MagickTrue);
  /*
    Read image.
  */
  composite_image=XReadCompositeImage(&command_input,filename);
  if (composite_image == (Image *) NULL)
    return(MagickFalse);
  /*
    Map Command widget.
  */
  (void) CloneString(&windows->command.name,"Composite");
  windows->command.data=1;
  (void) XCommandWidget(display,windows,CompositeEditMenu,(XEvent *) NULL);
  (void) XMapRaised(display,windows->command.id);
  {
    const XClientReason reason = { windows->im_update_widget, CurrentTime };

    XClientMessage(display,windows->image.id,windows->im_protocols,&reason);
  }
  /*
    Track pointer until button 1 is pressed.
  */
  XStartCompositeTracking(display,windows,&composite_info);
  cursor=XCreateFontCursor(display,XC_ul_angle);
  (void) XSetFunction(display,windows->image.highlight_context,GXinvert);
  blend=0.0;
  state=DefaultState;
  do
  {
    XCompositeStep(&command_input,cursor,&event_targets);
  } while ((state & ExitState) == 0);
  (void) XSelectInput(display,windows->image.id,
    windows->image.attributes.event_mask);
  (void) XSetFunction(display,windows->image.highlight_context,GXcopy);
  XSetCursorState(display,windows,MagickFalse);
  (void) XFreeCursor(display,cursor);
  if ((state & EscapeState) != 0)
    return(MagickTrue);
  return(XCompositeIntoImage(&command_input,image,composite_image,
    composite_info));
}

#endif
