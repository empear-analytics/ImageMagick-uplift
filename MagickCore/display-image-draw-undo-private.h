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

  MagickCore private methods of display-image.c: the draw-edit command and
  the undo cache; included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_DRAW_UNDO_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_DRAW_UNDO_PRIVATE_H

static void XErasePreviewElement(const DrawEditContext *context,
  const DrawPreviewInput *preview,const ElementType element)
{
  switch (element)
  {
    default:
    {
      XErasePointLineBox(context,preview,element);
      break;
    }
    case CircleElement:
    case FillCircleElement:
    case EllipseElement:
    case FillEllipseElement:
    {
      XPreviewEllipseErase(context,preview);
      break;
    }
    case PolygonElement:
    case FillPolygonElement:
    {
      XPreviewPolyline(context,preview);
      XPreviewLongLine(context,preview);
      break;
    }
  }
}

static void XStartDrawElement(const DrawPointerTargets *pointer_targets,
  const DrawShapeTargets *shape_targets)
{
  int
    *const x = pointer_targets->x;

  int
    *const y = pointer_targets->y;

  XSegment
    *const line_info = shape_targets->line_info;

  RectangleInfo
    *const rectangle_info = shape_targets->rectangle_info;

  XPoint
    **const coordinate_info = shape_targets->coordinate_info;

  int
    *const number_coordinates = shape_targets->number_coordinates;

  (*line_info).x1=(*x);
  (*line_info).y1=(*y);
  (*line_info).x2=(*x);
  (*line_info).y2=(*y);
  (*rectangle_info).x=(ssize_t) (*x);
  (*rectangle_info).y=(ssize_t) (*y);
  (*rectangle_info).width=0;
  (*rectangle_info).height=0;
  (*number_coordinates)=1;
  (*coordinate_info)->x=(*x);
  (*coordinate_info)->y=(*y);
}

static void XTrackDrawElement(const DrawEditContext *context,
  const DrawPointerTargets *pointer_targets,
  const DrawShapeTargets *shape_targets,unsigned int *distance)
{
  Display
    *const display = context->display;

  ExceptionInfo
    *const exception = context->exception;

  XWindows
    *const windows = context->windows;

  int
    *const x = pointer_targets->x;

  int
    *const y = pointer_targets->y;

  size_t
    *const state = pointer_targets->state;

  XEvent
    *const event = pointer_targets->event;

  ElementType
    *const element = pointer_targets->element;

  XSegment
    *const line_info = shape_targets->line_info;

  RectangleInfo
    *const rectangle_info = shape_targets->rectangle_info;

  XPoint
    **const coordinate_info = shape_targets->coordinate_info;

  int
    *const number_coordinates = shape_targets->number_coordinates;

  double
    degrees;

  DrawPreviewInput
    preview_input;

  DrawShapeInput
    shape_input;

  degrees=0.0;
  (void) XSetFunction(display,windows->image.highlight_context,GXinvert);
  (*state)=DefaultState;
  do
  {
    preview_input.element=(*element);
    preview_input.number_coordinates=(*number_coordinates);
    preview_input.coordinate_info=(*coordinate_info);
    preview_input.distance=(*distance);
    preview_input.line_info=(*line_info);
    preview_input.rectangle_info=(*rectangle_info);
    XPreviewElement(context,&preview_input,(*element),&degrees);
    /*
      Wait for next event.
    */
    XScreenEvent(display,windows,event,exception);
    XErasePreviewElement(context,&preview_input,(*element));
    shape_input.element=(*element);
    shape_input.distance=(*distance);
    XDrawShapeEvent(context,&shape_input,(*event),shape_targets);
    /*
      Check boundary conditions.
    */
    XClampLineEnd(windows,line_info);
    (*distance)=(unsigned int)
      ((((*line_info).x2-(*line_info).x1+1)*
        ((*line_info).x2-(*line_info).x1+1))+
       (((*line_info).y2-(*line_info).y1+1)*
        ((*line_info).y2-(*line_info).y1+1)));
    if (IsSelectionMovedOrDone((*rectangle_info),(*x),(*y),(*state)) !=
        MagickFalse)
      {
        (*rectangle_info)=XFitSelectionRectangle(windows,(*x),(*y),
          (*rectangle_info));
      }
  } while (((*state) & ExitState) == 0);
  (void) XSetFunction(display,windows->image.highlight_context,GXcopy);
}

static MagickStatusType XDrawElementImage(const DrawEditContext *context,
  XDrawInfo *draw_info)
{
  Display
    *const display = context->display;

  ExceptionInfo
    *const exception = context->exception;

  Image
    **const image = context->image;

  MagickStatusType
    status;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  const XImageColormapTarget
    cmap_target = { display, resource_info, windows };

  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  {
    const XImageRenderTarget
      target = { display, windows->pixel_info };

    status=XDrawImage(&target,draw_info,*image,exception);
  }
  XSetCursorState(display,windows,MagickFalse);
  /*
    Update image colormap and return to image drawing.
  */
  XConfigureImageColormap(&cmap_target,*image,exception);
  (void) XConfigureImage(display,resource_info,windows,*image,exception);
  return(status);
}

static MagickBooleanType XFitDrawBounds(
  const DrawPointerTargets *pointer_targets,
  const DrawShapeTargets *shape_targets,const unsigned int distance)
{
  ElementType
    *const element = pointer_targets->element;

  RectangleInfo
    *const rectangle_info = shape_targets->rectangle_info;

  XPoint
    **const coordinate_info = shape_targets->coordinate_info;

  int
    *const number_coordinates = shape_targets->number_coordinates;

  if (IsPolygonElement((*element)) != MagickFalse)
    {
      (*rectangle_info)=XDrawPolygonBounds((*coordinate_info),
        (*number_coordinates),(*rectangle_info));
    }
  else
    if (distance <= 9)
      return(MagickTrue);
    else
      if (IsBoxedElement((*element)) != MagickFalse)
        {
          (*rectangle_info).width--;
          (*rectangle_info).height--;
        }
  return(MagickFalse);
}

static void XPrepareDrawInfo(const DrawEditContext *context,
  const DrawPointerTargets *pointer_targets,
  const DrawShapeTargets *shape_targets,const DrawStyleTargets *style_targets)
{
  Display
    *const display = context->display;

  ExceptionInfo
    *const exception = context->exception;

  Image
    **const image = context->image;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  ElementType
    *const element = pointer_targets->element;

  XSegment
    *const line_info = shape_targets->line_info;

  RectangleInfo
    *const rectangle_info = shape_targets->rectangle_info;

  XPoint
    **const coordinate_info = shape_targets->coordinate_info;

  int
    *const number_coordinates = shape_targets->number_coordinates;

  XDrawInfo
    *const draw_info = style_targets->draw_info;

  unsigned int
    *const pen_id = style_targets->pen_id;

  unsigned int
    *const line_width = style_targets->line_width;

  Pixmap
    *const stipple = style_targets->stipple;

  const XImageCacheContext
    command_context = { display, resource_info, windows, image, exception };

  (*draw_info).x=(int) (*rectangle_info).x;
  (*draw_info).y=(int) (*rectangle_info).y;
  (void) XMagickCommand(&command_context,SaveToUndoBufferCommand);
  XSizeDrawRegion(context,draw_info,(*line_width),rectangle_info);
  /*
    Initialize drawing attributes.
  */
  (*draw_info).degrees=0.0;
  (*draw_info).element=(*element);
  (*draw_info).stipple=(*stipple);
  (*draw_info).line_width=(*line_width);
  XSetDrawLineInfo(draw_info,line_info,(*line_width));
  (*draw_info).rectangle_info=(*rectangle_info);
  if ((*draw_info).rectangle_info.x > (ssize_t) ((*line_width)/2))
    (*draw_info).rectangle_info.x=(ssize_t) (*line_width)/2;
  if ((*draw_info).rectangle_info.y > (ssize_t) ((*line_width)/2))
    (*draw_info).rectangle_info.y=(ssize_t) (*line_width)/2;
  (*draw_info).number_coordinates=(unsigned int) (*number_coordinates);
  (*draw_info).coordinate_info=(*coordinate_info);
  windows->pixel_info->pen_color=windows->pixel_info->pen_colors[(*pen_id)];
}

static void XMapDrawCommandWidget(Display *display,XWindows *windows,
  const char *const *DrawMenu)
{
  (void) CloneString(&windows->command.name,"Draw");
  windows->command.data=4;
  (void) XCommandWidget(display,windows,DrawMenu,(XEvent *) NULL);
  (void) XMapRaised(display,windows->command.id);
  {
    const XClientReason
      reason = { windows->im_update_widget, CurrentTime };

    XClientMessage(display,windows->image.id,windows->im_protocols,&reason);
  }
}

static MagickBooleanType XAcquireDrawCoordinates(ExceptionInfo *exception,
  const DrawShapeTargets *targets)
{
  XPoint
    **const coordinate_info = targets->coordinate_info;

  unsigned int
    *const max_coordinates = targets->max_coordinates;

  (*max_coordinates)=2048;
  (*coordinate_info)=(XPoint *) AcquireQuantumMemory((size_t) (*max_coordinates),
    sizeof(*(*coordinate_info)));
  if ((*coordinate_info) == (XPoint *) NULL)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),
        ResourceLimitError,"MemoryAllocationFailed","`%s'","...");
      return(MagickFalse);
    }
  return(MagickTrue);
}

static const char
  *const DrawEditMenu[] =
  {
    "Element",
    "Color",
    "Stipple",
    "Width",
    "Undo",
    "Help",
    "Dismiss",
    (char *) NULL
  };

static const ModeType
  DrawEditCommands[] =
  {
    DrawElementCommand,
    DrawColorCommand,
    DrawStippleCommand,
    DrawWidthCommand,
    DrawUndoCommand,
    DrawHelpCommand,
    DrawDismissCommand
  };

static MagickBooleanType XTrackDrawStroke(const DrawEditContext *context,
  const DrawPointerTargets *pointer_targets,
  const DrawShapeTargets *shape_targets,const DrawStyleTargets *style_targets)
{
  unsigned int
    distance;

  /*
    Draw element as pointer moves until the button is released.
  */
  distance=0;
  XStartDrawElement(pointer_targets,shape_targets);
  XTrackDrawElement(context,pointer_targets,shape_targets,&distance);
  if (XFitDrawBounds(pointer_targets,shape_targets,distance) != MagickFalse)
    return(MagickTrue);
  /*
    Drawing is relative to image configuration.
  */
  XPrepareDrawInfo(context,pointer_targets,shape_targets,style_targets);
  return(MagickFalse);
}

static MagickBooleanType XDrawEditStep(const DrawEditContext *context,
  const DrawPointerTargets *pointer_targets,
  const DrawShapeTargets *shape_targets,const DrawStyleTargets *style_targets)
{
  MagickStatusType
    *const status = style_targets->status;

  size_t
    *const state = pointer_targets->state;

  XDrawInfo
    *const draw_info = style_targets->draw_info;

  XWaitForDrawStart(context,pointer_targets,style_targets);
  if (((*state) & EscapeState) != 0)
    return(MagickTrue);
  if (XTrackDrawStroke(context,pointer_targets,shape_targets,style_targets) !=
      MagickFalse)
    return(MagickFalse);
  /*
    Draw element on image.
  */
  (*status)=XDrawElementImage(context,draw_info);
  return(MagickFalse);
}


/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X D r a w I m a g e                                                       %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XDrawEditImage() draws a graphic element (point, line, rectangle, etc.) on
%  the image.
%
%  The format of the XDrawEditImage method is:
%
%      MagickBooleanType XDrawEditImage(const XImageCacheContext *edit)
%
%  A description of each parameter follows:
%
%    o edit: the X server and image context, in these members:
%
%      o display: Specifies a connection to an X server; returned from
%        XOpenDisplay.
%
%      o resource_info: Specifies a pointer to a X11 XResourceInfo structure.
%
%      o windows: Specifies a pointer to a XWindows structure.
%
%      o image: the image.
%
%      o exception: return any errors or warnings in this structure.
%
*/
static MagickBooleanType XDrawEditImage(const XImageCacheContext *edit)
{
  static ElementType
    element = PointElement;

  static Pixmap
    stipple = (Pixmap) NULL;

  static unsigned int
    pen_id = 0,
    line_width = 1;

  char
    command[MagickPathExtent];

  Cursor
    cursor;

  int
    number_coordinates,
    x,
    y;

  MagickStatusType
    status;

  RectangleInfo
    rectangle_info;

  unsigned int
    max_coordinates;

  size_t
    state;

  Window
    root_window;

  XDrawInfo
    draw_info;

  XEvent
    event;

  XPoint
    *coordinate_info;

  XSegment
    line_info;

  const DrawShapeTargets
    shape_targets = { &line_info, &rectangle_info, &coordinate_info, &state,
      &number_coordinates, &max_coordinates };

  const DrawPointerTargets
    pointer_targets = { &x, &y, &state, &event, &element };

  const DrawStyleTargets
    style_targets = { &draw_info, &pen_id, &line_width, &stipple, &x, &y,
      &status };

  /*
    Allocate polygon info.
  */
  if (XAcquireDrawCoordinates(edit->exception,&shape_targets) ==
      MagickFalse)
    return(MagickFalse);
  /*
    Map Command widget.
  */
  XMapDrawCommandWidget(edit->display,edit->windows,DrawEditMenu);
  /*
    Wait for first button press.
  */
  root_window=XRootWindow(edit->display,XDefaultScreen(edit->display));
  draw_info.stencil=OpaqueStencil;
  status=MagickTrue;
  cursor=XCreateFontCursor(edit->display,XC_tcross);
  {
    const DrawEditContext
      draw_context = { edit->display, edit->resource_info, edit->windows,
        DrawEditMenu, command, root_window, edit->exception, edit->image,
        cursor, DrawEditCommands };

    for ( ; ; )
    {
      if (XDrawEditStep(&draw_context,&pointer_targets,&shape_targets,
          &style_targets) != MagickFalse)
        break;
    }
  }
  XSetCursorState(edit->display,edit->windows,MagickFalse);
  coordinate_info=(XPoint *) RelinquishMagickMemory(coordinate_info);
  return((MagickBooleanType) (status != 0));
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X D r a w P a n R e c t a n g l e                                         %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XDrawPanRectangle() draws a rectangle in the pan window.  The pan window
%  displays a zoom image and the rectangle shows which portion of the image is
%  displayed in the Image window.
%
%  The format of the XDrawPanRectangle method is:
%
%      XDrawPanRectangle(Display *display,XWindows *windows)
%
%  A description of each parameter follows:
%
%    o display: Specifies a connection to an X server;  returned from
%      XOpenDisplay.
%
%    o windows: Specifies a pointer to a XWindows structure.
%
*/
static void XDrawPanRectangle(Display *display,XWindows *windows)
{
  double
    scale_factor;

  RectangleInfo
    highlight_info;

  /*
    Determine dimensions of the panning rectangle.
  */
  scale_factor=(double) windows->pan.width/windows->image.ximage->width;
  highlight_info.x=(ssize_t) (scale_factor*windows->image.x+0.5);
  highlight_info.width=(unsigned int) (scale_factor*windows->image.width+0.5);
  scale_factor=(double)
    windows->pan.height/windows->image.ximage->height;
  highlight_info.y=(ssize_t) (scale_factor*windows->image.y+0.5);
  highlight_info.height=(unsigned int) (scale_factor*windows->image.height+0.5);
  /*
    Display the panning rectangle.
  */
  (void) XClearWindow(display,windows->pan.id);
  XHighlightRectangle(display,windows->pan.id,windows->pan.annotate_context,
    &highlight_info);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X I m a g e C a c h e                                                     %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XImageCache() handles the creation, manipulation, and destruction of the
%  image cache (undo and redo buffers).
%
%  The format of the XImageCache method is:
%
%      void XImageCache(Display *display,XResourceInfo *resource_info,
%        XWindows *windows,const DisplayCommand command,Image **image,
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
%    o command: Specifies a command to perform.
%
%    o image: the image;  XImageCache may transform the image and return a new
%      image pointer.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static void XTrimUndoCache(const XResourceInfo *resource_info,size_t *bytes,
  Image **undo_image)
{
  Image
    *cache_image,
    *previous_image;

  if (*undo_image != (Image *) NULL)
    {
      /*
        Ensure the undo cache has enough memory available.
      */
      previous_image=*undo_image;
      while (previous_image != (Image *) NULL)
      {
        *bytes+=previous_image->list->columns*previous_image->list->rows*
          sizeof(PixelInfo);
        if (*bytes <= (resource_info->undo_cache << 20))
          {
            previous_image=GetPreviousImageInList(previous_image);
            continue;
          }
        *bytes-=previous_image->list->columns*previous_image->list->rows*
          sizeof(PixelInfo);
        if (previous_image == *undo_image)
          *undo_image=NewImageList();
        else
          previous_image->next->previous=NewImageList();
        break;
      }
      while (previous_image != (Image *) NULL)
      {
        /*
          Delete any excess memory from undo cache.
        */
        cache_image=previous_image;
        previous_image=GetPreviousImageInList(previous_image);
        cache_image->list=DestroyImage(cache_image->list);
        cache_image=DestroyImage(cache_image);
      }
    }
}

static void XCopyCropGeometryToCache(XWindows *windows,Image *cache_image)
{
  if (windows->image.crop_geometry != (char *) NULL)
    {
      cache_image->geometry=AcquireString((char *) NULL);
      (void) CopyMagickString(cache_image->geometry,
        windows->image.crop_geometry,MagickPathExtent);
    }
}

static Image *XSaveUndoImage(const XImageCacheContext *cache_context,
  Image *undo_image)
{
  Display
    *const display = cache_context->display;

  XResourceInfo
    *const resource_info = cache_context->resource_info;

  XWindows
    *const windows = cache_context->windows;

  Image
    **const image = cache_context->image;

  ExceptionInfo
    *const exception = cache_context->exception;

  Image
    *cache_image;

  size_t
    bytes;

  bytes=(*image)->columns*(*image)->rows*sizeof(PixelInfo);
  XTrimUndoCache(resource_info,&bytes,&undo_image);
  if (bytes > (resource_info->undo_cache << 20))
    return(undo_image);
  /*
    Save image before transformations are applied.
  */
  cache_image=AcquireImage((ImageInfo *) NULL,exception);
  if (cache_image == (Image *) NULL)
    return(undo_image);
  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  cache_image->list=CloneImage(*image,0,0,MagickTrue,exception);
  XSetCursorState(display,windows,MagickFalse);
  if (cache_image->list == (Image *) NULL)
    {
      cache_image=DestroyImage(cache_image);
      return(undo_image);
    }
  cache_image->columns=(size_t) windows->image.ximage->width;
  cache_image->rows=(size_t) windows->image.ximage->height;
  cache_image->geometry=windows->image.crop_geometry;
  XCopyCropGeometryToCache(windows,cache_image);
  if (undo_image == (Image *) NULL)
    {
      undo_image=cache_image;
      return(undo_image);
    }
  undo_image->next=cache_image;
  undo_image->next->previous=undo_image;
  undo_image=undo_image->next;
  return(undo_image);
}

static const DisplayCommand
  UndoCacheCommands[] =
  {
    CutCommand,
    PasteCommand,
    ApplyCommand,
    HalfSizeCommand,
    OriginalSizeCommand,
    DoubleSizeCommand,
    ResizeCommand,
    TrimCommand,
    CropCommand,
    ChopCommand,
    FlipCommand,
    FlopCommand,
    RotateRightCommand,
    RotateLeftCommand,
    RotateCommand,
    ShearCommand,
    RollCommand,
    NegateCommand,
    ContrastStretchCommand,
    SigmoidalContrastCommand,
    NormalizeCommand,
    EqualizeCommand,
    HueCommand,
    SaturationCommand,
    BrightnessCommand,
    GammaCommand,
    SpiffCommand,
    DullCommand,
    GrayscaleCommand,
    MapCommand,
    QuantizeCommand,
    DespeckleCommand,
    EmbossCommand,
    ReduceNoiseCommand,
    AddNoiseCommand,
    SharpenCommand,
    BlurCommand,
    ThresholdCommand,
    EdgeDetectCommand,
    SpreadCommand,
    ShadeCommand,
    RaiseCommand,
    SegmentCommand,
    SolarizeCommand,
    SepiaToneCommand,
    SwirlCommand,
    ImplodeCommand,
    VignetteCommand,
    WaveCommand,
    OilPaintCommand,
    CharcoalDrawCommand,
    AnnotateCommand,
    AddBorderCommand,
    AddFrameCommand,
    CompositeCommand,
    CommentCommand,
    LaunchCommand,
    RegionOfInterestCommand,
    SaveToUndoBufferCommand,
    RedoCommand
  };

static MagickBooleanType IsUndoCacheCommand(const DisplayCommand command)
{
  size_t
    i;

  for (i=0; i < (sizeof(UndoCacheCommands)/sizeof(*UndoCacheCommands)); i++)
    if (UndoCacheCommands[i] == command)
      return(MagickTrue);
  return(MagickFalse);
}

static void XUndoImageCache(const XImageCacheContext *cache_context,
  Image **undo_image,Image **redo_image)
{
  Display
    *const display = cache_context->display;

  XResourceInfo
    *const resource_info = cache_context->resource_info;

  XWindows
    *const windows = cache_context->windows;

  Image
    **const image = cache_context->image;

  ExceptionInfo
    *const exception = cache_context->exception;

  char
    image_geometry[MagickPathExtent];

  Image
    *cache_image;

  const XImageColormapTarget
    cmap_target = { display, resource_info, windows };

  /*
    Undo the last image transformation.
  */
  if ((*undo_image) == (Image *) NULL)
    {
      (void) XBell(display,0);
      ThrowXWindowException(ImageError,"NoImagesWereFound",
        (*image)->filename);
      return;
    }
  cache_image=(*undo_image);
  (*undo_image)=GetPreviousImageInList((*undo_image));
  windows->image.window_changes.width=(int) cache_image->columns;
  windows->image.window_changes.height=(int) cache_image->rows;
  (void) FormatLocaleString(image_geometry,MagickPathExtent,"%dx%d!",
    windows->image.ximage->width,windows->image.ximage->height);
  (void) TransformImage(image,windows->image.crop_geometry,image_geometry,
    exception);
  if (windows->image.crop_geometry != (char *) NULL)
    windows->image.crop_geometry=(char *) RelinquishMagickMemory(
      windows->image.crop_geometry);
  windows->image.crop_geometry=cache_image->geometry;
  if ((*redo_image) != (Image *) NULL)
    (*redo_image)=DestroyImage((*redo_image));
  (*redo_image)=(*image);
  *image=cache_image->list;
  cache_image=DestroyImage(cache_image);
  if (windows->image.orphan != MagickFalse)
    return;
  XConfigureImageColormap(&cmap_target,*image,exception);
  (void) XConfigureImage(display,resource_info,windows,*image,exception);
}

static void XShowImageCacheInfo(const XImageCacheContext *cache_context,
  Image *undo_image)
{
  Display
    *const display = cache_context->display;

  XWindows
    *const windows = cache_context->windows;

  XResourceInfo
    *const resource_info = cache_context->resource_info;

  Image
    **const image = cache_context->image;

  ExceptionInfo
    *const exception = cache_context->exception;

  const XDisplayImageInfoTarget
    target = { display, resource_info, windows };

  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  XDisplayImageInfo(&target,undo_image,*image,exception);
  XSetCursorState(display,windows,MagickFalse);
}

static void XRedoOrShowImageCache(const XImageCacheContext *cache_context,
  const DisplayCommand command,Image **redo_image,Image *undo_image)
{
  Display
    *const display = cache_context->display;

  XResourceInfo
    *const resource_info = cache_context->resource_info;

  XWindows
    *const windows = cache_context->windows;

  Image
    **const image = cache_context->image;

  ExceptionInfo
    *const exception = cache_context->exception;

  const XImageColormapTarget
    cmap_target = { display, resource_info, windows };

  if (command == RedoCommand)
    {
      /*
        Redo the last image transformation.
      */
      if ((*redo_image) == (Image *) NULL)
        {
          (void) XBell(display,0);
          return;
        }
      windows->image.window_changes.width=(int) (*redo_image)->columns;
      windows->image.window_changes.height=(int) (*redo_image)->rows;
      if (windows->image.crop_geometry != (char *) NULL)
        windows->image.crop_geometry=(char *)
          RelinquishMagickMemory(windows->image.crop_geometry);
      windows->image.crop_geometry=(*redo_image)->geometry;
      *image=DestroyImage(*image);
      *image=(*redo_image);
      (*redo_image)=NewImageList();
      if (windows->image.orphan != MagickFalse)
        return;
      XConfigureImageColormap(&cmap_target,*image,exception);
      (void) XConfigureImage(display,resource_info,windows,*image,exception);
      return;
    }
  if (command != InfoCommand)
    return;
  /*
    Display image info.
  */
  XShowImageCacheInfo(cache_context,undo_image);
}

static void XImageCache(const XImageCacheContext *cache_context,
  const DisplayCommand command)
{
  Image
    *cache_image;

  static Image
    *redo_image = (Image *) NULL,
    *undo_image = (Image *) NULL;

  switch (command)
  {
    case FreeBuffersCommand:
    {
      /*
        Free memory from the undo and redo cache.
      */
      while (undo_image != (Image *) NULL)
      {
        cache_image=undo_image;
        undo_image=GetPreviousImageInList(undo_image);
        cache_image->list=DestroyImage(cache_image->list);
        cache_image=DestroyImage(cache_image);
      }
      undo_image=NewImageList();
      if (redo_image != (Image *) NULL)
        redo_image=DestroyImage(redo_image);
      redo_image=NewImageList();
      return;
    }
    case UndoCommand:
    {
      XUndoImageCache(cache_context,&undo_image,&redo_image);
      return;
    }
    default:
      break;
  }
  if (IsUndoCacheCommand(command) != MagickFalse)
    undo_image=XSaveUndoImage(cache_context,undo_image);
  XRedoOrShowImageCache(cache_context,command,&redo_image,undo_image);
}

#endif
