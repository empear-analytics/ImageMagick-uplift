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

  MagickCore private methods of display-image.c: the region-of-interest
  command, from ROIMenuEntry to XROIWaitHead; included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_MATTE_ROI_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_MATTE_ROI_PRIVATE_H

typedef struct _ROIMenuEntry
{
  const char
    *const **Menus;

  const DisplayCommand
    **Commands;

  int
    id,
    entry;
} ROIMenuEntry;

static DisplayCommand XSelectROIMenuEntry(const ROIMenuEntry *menu_entry,
  char *command,DisplayCommand display_command)
{
  const char
    *const **const Menus = menu_entry->Menus;

  const DisplayCommand
    **const Commands = menu_entry->Commands;

  const int
    id = menu_entry->id,
    entry = menu_entry->entry;

  if (entry >= 0)
    {
      (void) CopyMagickString(command,Menus[id][entry],
        MagickPathExtent);
      display_command=Commands[id][entry];
    }
  return(display_command);
}

#define ApplyMenus  7

typedef struct _ROITargets
{
  int
    *x,
    *y;

  RectangleInfo
    *roi_info;

  size_t
    *state;

  XEvent
    *event;

  DisplayCommand
    *display_command;

  RectangleInfo
    *crop_info;
} ROITargets;

static void XROIButtonPress(const CropEventInput *event_input,
  const RectangleInfo crop_info,const ROITargets *targets)
{
  XWindows
    *const windows = event_input->windows;

  const XEvent
    *const event = event_input->event;

  int
    *const x = targets->x,
    *const y = targets->y;

  RectangleInfo
    *const roi_info = targets->roi_info;

  size_t
    *const state = targets->state;

  (*x)=windows->image.x;
  (*y)=windows->image.y;
  if ((*event).xbutton.button != Button1)
    return;
  if ((*event).xbutton.window != windows->image.id)
    return;
  (*x)=windows->image.x+(*event).xbutton.x;
  (*y)=windows->image.y+(*event).xbutton.y;
  if (IsNearTopLeftCorner((*x),(*y),(*roi_info)) != MagickFalse)
    {
      (*roi_info).x=(*roi_info).x+(int) (*roi_info).width;
      (*roi_info).y=(*roi_info).y+(int) (*roi_info).height;
      (*state)|=UpdateConfigurationState;
      return;
    }
  if (IsNearBottomLeftCorner((*x),(*y),(*roi_info)) != MagickFalse)
    {
      (*roi_info).x=(*roi_info).x+(int) (*roi_info).width;
      (*state)|=UpdateConfigurationState;
      return;
    }
  if (IsNearTopRightCorner((*x),(*y),(*roi_info)) != MagickFalse)
    {
      (*roi_info).y=(*roi_info).y+(int) (*roi_info).height;
      (*state)|=UpdateConfigurationState;
      return;
    }
  if (IsNearBottomRightCorner((*x),(*y),(*roi_info)) != MagickFalse)
    {
      (*state)|=UpdateConfigurationState;
      return;
    }
  XCropButtonRelease(event_input,crop_info);
}

typedef struct _ROIApplyInput
{
  Display
    *display;

  XWindows
    *windows;

  const XEvent
    *event;

  const char
    *const *ApplyMenu;
} ROIApplyInput;

static void XROIButtonRelease(const ROIApplyInput *apply_input,
  const ROITargets *targets)
{
  Display
    *const display = apply_input->display;

  XWindows
    *const windows = apply_input->windows;

  const XEvent
    *const event = apply_input->event;

  const char
    *const *const ApplyMenu = apply_input->ApplyMenu;

  RectangleInfo
    *const roi_info = targets->roi_info;

  size_t
    *const state = targets->state;

  /*
    User has committed to region of interest rectangle.
  */
  (*roi_info).x=(ssize_t) windows->image.x+(*event).xbutton.x;
  (*roi_info).y=(ssize_t) windows->image.y+(*event).xbutton.y;
  XSetCursorState(display,windows,MagickFalse);
  (*state)|=ExitState;
  if (LocaleCompare(windows->command.name,"Apply") == 0)
    return;
  (void) CloneString(&windows->command.name,"Apply");
  windows->command.data=ApplyMenus;
  (void) XCommandWidget(display,windows,ApplyMenu,(XEvent *) NULL);
}

typedef struct _ROIKeyInput
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  const XEvent
    *event;

  Image
    **image;

  ExceptionInfo
    *exception;
} ROIKeyInput;

typedef struct _ROIKeyTargets
{
  RectangleInfo
    *roi_info;

  DisplayCommand
    *display_command;

  size_t
    *state;
} ROIKeyTargets;

static void XROIDownHelpKey(const ROIKeyInput *key_input,
  const ROIKeyTargets *targets,const KeySym key_symbol)
{
  Display
    *const display = key_input->display;

  XWindows
    *const windows = key_input->windows;

  XResourceInfo
    *const resource_info = key_input->resource_info;

  const XEvent
    *const event = key_input->event;

  Image
    **const image = key_input->image;

  ExceptionInfo
    *const exception = key_input->exception;

  RectangleInfo
    *const roi_info = targets->roi_info;

  DisplayCommand
    *const display_command = targets->display_command;

  size_t
    *const state = targets->state;

  switch ((int) key_symbol)
  {
    case XK_Prior:
    case XK_Down:
    case XK_KP_Down:
    {
      (*roi_info).y++;
      break;
    }
    case XK_F1:
    case XK_Help:
    {
      (void) XSetFunction(display,windows->image.highlight_context,
        GXcopy);
      {
        const XHelpView view = { display, resource_info, windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Region of Interest",ImageROIHelp);
      }
      (void) XSetFunction(display,windows->image.highlight_context,
        GXinvert);
      break;
    }
    default:
    {
      const ImageWindowKeyInput
        input = { display, resource_info, windows, image, exception };

      (*display_command)=XImageWindowCommand(&input,(*event).xkey.state,
        key_symbol);
      if ((*display_command) != NullCommand)
        (*state)|=UpdateRegionState;
      break;
    }
  }
}

static void XROIUpRightKey(const ROIKeyInput *key_input,
  const ROIKeyTargets *targets,const KeySym key_symbol)
{
  RectangleInfo
    *const roi_info = targets->roi_info;

  switch ((int) key_symbol)
  {
    case XK_Up:
    case XK_KP_Up:
    case XK_Next:
    {
      (*roi_info).y--;
      break;
    }
    case XK_Right:
    case XK_KP_Right:
    {
      (*roi_info).x++;
      break;
    }
    default:
    {
      XROIDownHelpKey(key_input,targets,key_symbol);
      break;
    }
  }
}

static void XROIHomeLeftKey(const ROIKeyInput *key_input,
  const ROIKeyTargets *targets,const KeySym key_symbol)
{
  XWindows
    *const windows = key_input->windows;

  RectangleInfo
    *const roi_info = targets->roi_info;

  switch ((int) key_symbol)
  {
    case XK_Home:
    case XK_KP_Home:
    {
      (*roi_info).x=(ssize_t) (windows->image.width/2L-(*roi_info).width/2L);
      (*roi_info).y=(ssize_t) (windows->image.height/2L-
        (*roi_info).height/2L);
      break;
    }
    case XK_Left:
    case XK_KP_Left:
    {
      (*roi_info).x--;
      break;
    }
    default:
    {
      XROIUpRightKey(key_input,targets,key_symbol);
      break;
    }
  }
}

typedef struct _ROIRegionInput
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  Image
    **image;

  ExceptionInfo
    *exception;

  RectangleInfo
    roi_info;

  DisplayCommand
    display_command;

  const char
    *text;
} ROIRegionInput;

static void XROIScaleRegion(const ROIRegionInput *region_input,
  RectangleInfo *crop_info)
{
  XWindows
    *const windows = region_input->windows;

  Image
    **const image = region_input->image;

  const RectangleInfo
    roi_info = region_input->roi_info;

  double
    scale_factor;

  int
    x,
    y;

  unsigned int
    height,
    width;

  (*crop_info)=roi_info;
  width=(unsigned int) (*image)->columns;
  height=(unsigned int) (*image)->rows;
  x=0;
  y=0;
  if (windows->image.crop_geometry != (char *) NULL)
    (void) XParseGeometry(windows->image.crop_geometry,&x,&y,
      &width,&height);
  scale_factor=(double) width/windows->image.ximage->width;
  (*crop_info).x+=x;
  (*crop_info).x=(ssize_t) (scale_factor*(*crop_info).x+0.5);
  (*crop_info).width=(unsigned int) (scale_factor*(*crop_info).width+0.5);
  scale_factor=(double) height/windows->image.ximage->height;
  (*crop_info).y+=y;
  (*crop_info).y=(ssize_t) (scale_factor*(*crop_info).y+0.5);
  (*crop_info).height=(unsigned int) (scale_factor*(*crop_info).height+0.5);
}

static MagickBooleanType XROIApplyRegion(const ROIRegionInput *region_input,
  RectangleInfo *crop_info)
{
  Display
    *const display = region_input->display;

  XResourceInfo
    *const resource_info = region_input->resource_info;

  XWindows
    *const windows = region_input->windows;

  Image
    **const image = region_input->image;

  ExceptionInfo
    *const exception = region_input->exception;

  const DisplayCommand
    display_command = region_input->display_command;

  Image
    *roi_image;

  MagickProgressMonitor
    progress_monitor;

  const XImageCacheContext
    roi_context = { display, resource_info, windows, (&roi_image), exception },
    command_context = { display, resource_info, windows, image, exception };

  /*
    Region of interest is relative to image configuration.
  */
  progress_monitor=SetImageProgressMonitor(*image,
    (MagickProgressMonitor) NULL,(*image)->client_data);
  XROIScaleRegion(region_input,crop_info);
  roi_image=CropImage(*image,crop_info,exception);
  (void) SetImageProgressMonitor(*image,progress_monitor,
    (*image)->client_data);
  if (roi_image == (Image *) NULL)
    return(MagickTrue);
  /*
    Apply image processing technique to the region of interest.
  */
  windows->image.orphan=MagickTrue;
  (void) XMagickCommand(&roi_context,display_command);
  progress_monitor=SetImageProgressMonitor(*image,
    (MagickProgressMonitor) NULL,(*image)->client_data);
  (void) XMagickCommand(&command_context,SaveToUndoBufferCommand);
  windows->image.orphan=MagickFalse;
  (void) CompositeImage(*image,roi_image,CopyCompositeOp,
    MagickTrue,(*crop_info).x,(*crop_info).y,exception);
  roi_image=DestroyImage(roi_image);
  (void) SetImageProgressMonitor(*image,progress_monitor,
    (*image)->client_data);
  return(MagickFalse);
}

static void XROIConfigureRegion(const ROIRegionInput *region_input)
{
  Display
    *const display = region_input->display;

  XResourceInfo
    *const resource_info = region_input->resource_info;

  XWindows
    *const windows = region_input->windows;

  Image
    **const image = region_input->image;

  ExceptionInfo
    *const exception = region_input->exception;

  const DisplayCommand
    display_command = region_input->display_command;

  const XImageColormapTarget
    cmap_target = { display, resource_info, windows };

  if (display_command != InfoCommand)
    {
      XConfigureImageColormap(&cmap_target,*image,exception);
      (void) XConfigureImage(display,resource_info,windows,*image,
        exception);
    }
}

static MagickBooleanType XROIUpdateRegion(const ROIRegionInput *region_input,
  size_t *state,RectangleInfo *crop_info)
{
  Display
    *const display = region_input->display;

  XResourceInfo
    *const resource_info = region_input->resource_info;

  XWindows
    *const windows = region_input->windows;

  Image
    **const image = region_input->image;

  ExceptionInfo
    *const exception = region_input->exception;

  const DisplayCommand
    display_command = region_input->display_command;

  const char
    *const text = region_input->text;

  const XImageCacheContext
    command_context = { display, resource_info, windows, image, exception };

  if (((*state) & UpdateRegionState) != 0)
    {
      (void) XSetFunction(display,windows->image.highlight_context,GXcopy);
      switch (display_command)
      {
        case UndoCommand:
        case RedoCommand:
        {
          (void) XMagickCommand(&command_context,display_command);
          break;
        }
        default:
        {
          if (XROIApplyRegion(region_input,crop_info) != MagickFalse)
            return(MagickTrue);
          break;
        }
      }
      XROIConfigureRegion(region_input);
      XCheckRefreshWindows(display,windows);
      XInfoWidget(display,windows,text);
      (void) XSetFunction(display,windows->image.highlight_context,
        GXinvert);
      (*state)&=(unsigned int) (~UpdateRegionState);
    }
  return(MagickFalse);
}

static void XROIMotion(const CropEventInput *event_input,
  const ROITargets *targets)
{
  Display
    *const display = event_input->display;

  XWindows
    *const windows = event_input->windows;

  const XEvent
    *const event = event_input->event;

  int
    *const x = targets->x,
    *const y = targets->y;

  RectangleInfo
    *const roi_info = targets->roi_info;

  if ((*event).xbutton.window != windows->image.id)
    return;
  /*
    Map and unmap Info widget as text cursor crosses its boundaries.
  */
  (*x)=(*event).xmotion.x;
  (*y)=(*event).xmotion.y;
  XTrackInfoWidget(display,windows,(*x),(*y));
  (*roi_info).x=(ssize_t) windows->image.x+(*event).xmotion.x;
  (*roi_info).y=(ssize_t) windows->image.y+(*event).xmotion.y;
}

static void XROIKeyPress(const ROIKeyInput *key_input,XEvent *event,
  const ROIKeyTargets *targets)
{
  Display
    *const display = key_input->display;

  XWindows
    *const windows = key_input->windows;

  size_t
    *const state = targets->state;

  char
    command[MagickPathExtent];

  KeySym
    key_symbol;

  if ((*event).xkey.window != windows->image.id)
    return;
  /*
    Respond to a user key press.
  */
  (void) XLookupString((XKeyEvent *) &(*event).xkey,command,(int)
    sizeof(command),&key_symbol,(XComposeStatus *) NULL);
  switch ((int) key_symbol)
  {
    case XK_Shift_L:
    case XK_Shift_R:
      break;
    case XK_Escape:
    case XK_F20:
    {
      (*state)|=EscapeState;
      magick_fallthrough;
    }
    case XK_Return:
    {
      (*state)|=ExitState;
      break;
    }
    default:
    {
      XROIHomeLeftKey(key_input,targets,key_symbol);
      break;
    }
  }
  (void) XSetSelectionOwner(display,XA_PRIMARY,windows->image.id,
    (*event).xkey.time);
}

typedef struct _ROICommandInput
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  RectangleInfo
    highlight_info;

  const char
    *const *ApplyMenu;

  const DisplayCommand
    *ApplyCommands;

  const char
    *const **Menus;

  const DisplayCommand
    **Commands;
} ROICommandInput;

static void XSelectROIPopupEntry(const ROICommandInput *command_input,
  const int id,char *command,DisplayCommand *display_command)
{
  Display
    *const display = command_input->display;

  XWindows
    *const windows = command_input->windows;

  const char
    *const *const ApplyMenu = command_input->ApplyMenu;

  const char
    *const **const Menus = command_input->Menus;

  const DisplayCommand
    **const Commands = command_input->Commands;

  int
    entry;

  ROIMenuEntry
    menu_entry;

  /*
    Select a command from a pop-up menu.
  */
  {
    const XMenuRequest
      menu_request = { ApplyMenu[id], (const char **) Menus[id], command };

    entry=XMenuWidget(display,windows,&menu_request);
  }
  menu_entry.Menus=Menus;
  menu_entry.Commands=Commands;
  menu_entry.id=id;
  menu_entry.entry=entry;
  (*display_command)=XSelectROIMenuEntry(&menu_entry,command,
    (*display_command));
}

static void XROICommand(const ROICommandInput *command_input,XEvent *event,
  DisplayCommand *display_command,size_t *state)
{
  Display
    *const display = command_input->display;

  XResourceInfo
    *const resource_info = command_input->resource_info;

  XWindows
    *const windows = command_input->windows;

  const XHelpView
    view = { display, resource_info, windows, MagickFalse };

  const RectangleInfo
    highlight_info = command_input->highlight_info;

  const char
    *const *const ApplyMenu = command_input->ApplyMenu;

  const DisplayCommand
    *const ApplyCommands = command_input->ApplyCommands;

  char
    command[MagickPathExtent];

  int
    id;

  /*
    Select a command from the Command widget.
  */
  (void) XSetFunction(display,windows->image.highlight_context,GXcopy);
  (*display_command)=NullCommand;
  id=XCommandWidget(display,windows,ApplyMenu,event);
  if (id >= 0)
    {
      (void) CopyMagickString(command,ApplyMenu[id],MagickPathExtent);
      (*display_command)=ApplyCommands[id];
      if (id < ApplyMenus)
        XSelectROIPopupEntry(command_input,id,command,display_command);
    }
  (void) XSetFunction(display,windows->image.highlight_context,
    GXinvert);
  XHighlightRectangle(display,windows->image.id,
    windows->image.highlight_context,&highlight_info);
  if ((*display_command) == HelpCommand)
    {
      (void) XSetFunction(display,windows->image.highlight_context,
        GXcopy);
      XTextViewHelp(&view,"Help Viewer - Region of Interest",ImageROIHelp);
      (void) XSetFunction(display,windows->image.highlight_context,
        GXinvert);
      return;
    }
  if ((*display_command) == QuitCommand)
    {
      /*
        exit.
      */
      (*state)|=EscapeState;
      (*state)|=ExitState;
      return;
    }
  if ((*display_command) != NullCommand)
    (*state)|=UpdateRegionState;
}

static const char
  *const ROIMenu[] =
  {
    "Help",
    "Dismiss",
    (char *) NULL
  },
  *const ApplyMenu[] =
  {
    "File",
    "Edit",
    "Transform",
    "Enhance",
    "Effects",
    "F/X",
    "Miscellany",
    "Help",
    "Dismiss",
    (char *) NULL
  },
  *const ROIFileMenu[] =
  {
    "Save...",
    "Print...",
    (char *) NULL
  },
  *const ROIEditMenu[] =
  {
    "Undo",
    "Redo",
    (char *) NULL
  },
  *const ROITransformMenu[] =
  {
    "Flop",
    "Flip",
    "Rotate Right",
    "Rotate Left",
    (char *) NULL
  },
  *const ROIEnhanceMenu[] =
  {
    "Hue...",
    "Saturation...",
    "Brightness...",
    "Gamma...",
    "Spiff",
    "Dull",
    "Contrast Stretch...",
    "Sigmoidal Contrast...",
    "Normalize",
    "Equalize",
    "Negate",
    "Grayscale",
    "Map...",
    "Quantize...",
    (char *) NULL
  },
  *const ROIEffectsMenu[] =
  {
    "Despeckle",
    "Emboss",
    "Reduce Noise",
    "Add Noise",
    "Sharpen...",
    "Blur...",
    "Threshold...",
    "Edge Detect...",
    "Spread...",
    "Shade...",
    "Raise...",
    "Segment...",
    (char *) NULL
  },
  *const ROIFXMenu[] =
  {
    "Solarize...",
    "Sepia Tone...",
    "Swirl...",
    "Implode...",
    "Vignette...",
    "Wave...",
    "Oil Paint...",
    "Charcoal Draw...",
    (char *) NULL
  },
  *const ROIMiscellanyMenu[] =
  {
    "Image Info",
    "Zoom Image",
    "Show Preview...",
    "Show Histogram",
    "Show Matte",
    (char *) NULL
  };

static const char
  *const *ROIMenus[ApplyMenus] =
  {
    ROIFileMenu,
    ROIEditMenu,
    ROITransformMenu,
    ROIEnhanceMenu,
    ROIEffectsMenu,
    ROIFXMenu,
    ROIMiscellanyMenu
  };

static const DisplayCommand
  ApplyCommands[] =
  {
    NullCommand,
    NullCommand,
    NullCommand,
    NullCommand,
    NullCommand,
    NullCommand,
    NullCommand,
    HelpCommand,
    QuitCommand
  },
  ROIFileCommands[] =
  {
    SaveCommand,
    PrintCommand
  },
  ROIEditCommands[] =
  {
    UndoCommand,
    RedoCommand
  },
  ROITransformCommands[] =
  {
    FlopCommand,
    FlipCommand,
    RotateRightCommand,
    RotateLeftCommand
  },
  ROIEnhanceCommands[] =
  {
    HueCommand,
    SaturationCommand,
    BrightnessCommand,
    GammaCommand,
    SpiffCommand,
    DullCommand,
    ContrastStretchCommand,
    SigmoidalContrastCommand,
    NormalizeCommand,
    EqualizeCommand,
    NegateCommand,
    GrayscaleCommand,
    MapCommand,
    QuantizeCommand
  },
  ROIEffectsCommands[] =
  {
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
    SegmentCommand
  },
  ROIFXCommands[] =
  {
    SolarizeCommand,
    SepiaToneCommand,
    SwirlCommand,
    ImplodeCommand,
    VignetteCommand,
    WaveCommand,
    OilPaintCommand,
    CharcoalDrawCommand
  },
  ROIMiscellanyCommands[] =
  {
    InfoCommand,
    ZoomCommand,
    ShowPreviewCommand,
    ShowHistogramCommand,
    ShowMatteCommand
  },
  ROICommands[] =
  {
    ROIHelpCommand,
    ROIDismissCommand
  };

static const DisplayCommand
  *ROIMenuCommands[ApplyMenus] =
  {
    ROIFileCommands,
    ROIEditCommands,
    ROITransformCommands,
    ROIEnhanceCommands,
    ROIEffectsCommands,
    ROIFXCommands,
    ROIMiscellanyCommands
  };

typedef struct _ROIContext
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  Cursor
    cursor;

  ExceptionInfo
    *exception;

  char
    *text;

  Image
    **image;

  ROIKeyTargets
    key_targets;
} ROIContext;

static void XROIPointerCommand(const ROIContext *context,
  const ROITargets *targets)
{
  int
    id;

  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  /*
    Select a command from the Command widget.
  */
  id=XCommandWidget(context->display,context->windows,ROIMenu,event);
  if (id < 0)
    return;
  switch (ROICommands[id])
  {
    case ROIHelpCommand:
    {
      {
        const XHelpView view = { context->display, context->resource_info,
          context->windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Region of Interest",ImageROIHelp);
      }
      break;
    }
    case ROIDismissCommand:
    {
      /*
        Prematurely exit.
      */
      (*state)|=EscapeState;
      (*state)|=ExitState;
      break;
    }
    default:
      break;
  }
}

static void XROIPointerPress(const ROIContext *context,
  const ROITargets *targets)
{
  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  RectangleInfo
    *const roi_info = targets->roi_info;

  if ((*event).xbutton.button != Button1)
    return;
  if ((*event).xbutton.window != context->windows->image.id)
    return;
  /*
    Note first corner of region of interest rectangle-- exit loop.
  */
  (void) XCheckDefineCursor(context->display,context->windows->image.id,
    context->cursor);
  (*roi_info).x=(ssize_t) context->windows->image.x+(*event).xbutton.x;
  (*roi_info).y=(ssize_t) context->windows->image.y+(*event).xbutton.y;
  (*state)|=ExitState;
}

static void XROIShowHelp(const ROIContext *context)
{
  const XHelpView view = { context->display, context->resource_info,
    context->windows, MagickFalse };

  XTextViewHelp(&view,"Help Viewer - Region of Interest",ImageROIHelp);
}

static void XROIPointerKey(const ROIContext *context,
  const ROITargets *targets)
{
  char
    command[MagickPathExtent];

  KeySym
    key_symbol;

  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  if ((*event).xkey.window != context->windows->image.id)
    return;
  /*
    Respond to a user key press.
  */
  (void) XLookupString((XKeyEvent *) &(*event).xkey,command,(int)
    sizeof(command),&key_symbol,(XComposeStatus *) NULL);
  switch ((int) key_symbol)
  {
    case XK_Escape:
    case XK_F20:
    {
      /*
        Prematurely exit.
      */
      (*state)|=EscapeState;
      (*state)|=ExitState;
      break;
    }
    case XK_F1:
    case XK_Help:
    {
      XROIShowHelp(context);
      break;
    }
    default:
    {
      (void) XBell(context->display,0);
      break;
    }
  }
}

static void XROIPointerMotion(const ROIContext *context,
  const ROITargets *targets)
{
  XEvent
    *const event = targets->event;

  int
    *const x = targets->x,
    *const y = targets->y;

  RectangleInfo
    *const roi_info = targets->roi_info;

  /*
    Map and unmap Info widget as text cursor crosses its boundaries.
  */
  (*x)=(*event).xmotion.x;
  (*y)=(*event).xmotion.y;
  XTrackInfoWidget(context->display,context->windows,(*x),(*y));
  (*roi_info).x=(ssize_t) context->windows->image.x+(*x);
  (*roi_info).y=(ssize_t) context->windows->image.y+(*y);
}

static void XROIPointerEvent(const ROIContext *context,
  const ROITargets *targets)
{
  XEvent
    *const event = targets->event;

  switch ((*event).type)
  {
    case ButtonPress:
    {
      XROIPointerPress(context,targets);
      break;
    }
    case KeyPress:
    {
      XROIPointerKey(context,targets);
      break;
    }
    case MotionNotify:
    {
      XROIPointerMotion(context,targets);
      break;
    }
    default:
      break;
  }
}

static void XROIShowPointerText(const ROIContext *context,
  const RectangleInfo *roi_info)
{
  if (context->windows->info.mapped != MagickFalse)
    {
      /*
        Display pointer position.
      */
      (void) FormatLocaleString(context->text,MagickPathExtent," %+ld%+ld ",
        (long) (*roi_info).x,(long) (*roi_info).y);
      XInfoWidget(context->display,context->windows,context->text);
    }
}

static void XROITrackPointer(const ROIContext *context,
  const ROITargets *targets)
{
  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  RectangleInfo
    *const roi_info = targets->roi_info;

  do
  {
    XROIShowPointerText(context,roi_info);
    /*
      Wait for next event.
    */
    XScreenEvent(context->display,context->windows,event,context->exception);
    if ((*event).xany.window == context->windows->command.id)
      {
        XROIPointerCommand(context,targets);
        continue;
      }
    XROIPointerEvent(context,targets);
  } while (((*state) & ExitState) == 0);
}

static void XROISizeRelease(const ROIContext *context,
  const ROITargets *targets)
{
  XEvent
    *const event = targets->event;

  ROIApplyInput
    apply_input;

  apply_input.display=context->display;
  apply_input.windows=context->windows;
  apply_input.event=(event);
  apply_input.ApplyMenu=ApplyMenu;
  XROIButtonRelease(&apply_input,targets);
}

static void XROISizeEvent(const ROIContext *context,
  const ROITargets *targets)
{
  XEvent
    *const event = targets->event;

  RectangleInfo
    *const roi_info = targets->roi_info;

  switch ((*event).type)
  {
    case ButtonPress:
    {
      (*roi_info).x=(ssize_t) context->windows->image.x+(*event).xbutton.x;
      (*roi_info).y=(ssize_t) context->windows->image.y+(*event).xbutton.y;
      break;
    }
    case ButtonRelease:
    {
      XROISizeRelease(context,targets);
      break;
    }
    case MotionNotify:
    {
      (*roi_info).x=(ssize_t) context->windows->image.x+(*event).xmotion.x;
      (*roi_info).y=(ssize_t) context->windows->image.y+(*event).xmotion.y;
    }
    default:
      break;
  }
}

static void XROIShowRegionText(const ROIContext *context,
  const RectangleInfo *roi_info)
{
  (void) FormatLocaleString(context->text,MagickPathExtent,
    " %.17gx%.17g%+.20g%+.20g",(double) (*roi_info).width,(double)
    (*roi_info).height,(double) (*roi_info).x,(double) (*roi_info).y);
  XInfoWidget(context->display,context->windows,context->text);
}

static void XROIDrawRegion(const ROIContext *context,const ROITargets *targets,
  RectangleInfo *highlight_info)
{
  RectangleInfo
    *const roi_info = targets->roi_info;

  (*highlight_info)=(*roi_info);
  (*highlight_info).x=(*roi_info).x-context->windows->image.x;
  (*highlight_info).y=(*roi_info).y-context->windows->image.y;
  if (((*highlight_info).width > 3) && ((*highlight_info).height > 3))
    {
      /*
        Display info and draw region of interest rectangle.
      */
      XMapInfoWidget(context->display,context->windows);
      XROIShowRegionText(context,roi_info);
      XHighlightRectangle(context->display,context->windows->image.id,
        context->windows->image.highlight_context,highlight_info);
    }
  else
    if (context->windows->info.mapped != MagickFalse)
      (void) XWithdrawWindow(context->display,context->windows->info.id,
        context->windows->info.screen);
}

static void XROISizeRegion(const ROIContext *context,const ROITargets *targets)
{
  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  int
    *const x = targets->x,
    *const y = targets->y;

  RectangleInfo
    *const roi_info = targets->roi_info;

  RectangleInfo
    highlight_info;

  do
  {
    XROIDrawRegion(context,targets,&highlight_info);
    /*
      Wait for next event.
    */
    XScreenEvent(context->display,context->windows,event,context->exception);
    if ((highlight_info.width > 3) && (highlight_info.height > 3))
      XHighlightRectangle(context->display,context->windows->image.id,
        context->windows->image.highlight_context,&highlight_info);
    XROISizeEvent(context,targets);
    if (IsSelectionMovedOrDone((*roi_info),(*x),(*y),(*state)) != MagickFalse)
      XCheckSelectionBounds(context->windows,(*x),(*y),roi_info);
  } while (((*state) & ExitState) == 0);
}

static void XROIWaitCommand(const ROIContext *context,const ROITargets *targets,
  const RectangleInfo highlight_info)
{
  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  DisplayCommand
    *const display_command = targets->display_command;

  ROICommandInput
    command_input;

  command_input.display=context->display;
  command_input.resource_info=context->resource_info;
  command_input.windows=context->windows;
  command_input.highlight_info=highlight_info;
  command_input.ApplyMenu=ApplyMenu;
  command_input.ApplyCommands=ApplyCommands;
  command_input.Menus=ROIMenus;
  command_input.Commands=ROIMenuCommands;
  XROICommand(&command_input,event,display_command,state);
}

static void XROIWaitEvent(const ROIContext *context,const ROITargets *targets,
  const RectangleInfo highlight_info)
{
  CropEventInput
    event_input;

  ROIKeyInput
    key_input;

  XEvent
    *const event = targets->event;

  RectangleInfo
    *const roi_info = targets->roi_info;

  RectangleInfo
    *const crop_info = targets->crop_info;

  event_input.display=context->display;
  event_input.windows=context->windows;
  event_input.event=(event);
  event_input.highlight_info=highlight_info;
  event_input.text=context->text;
  key_input.display=context->display;
  key_input.resource_info=context->resource_info;
  key_input.windows=context->windows;
  key_input.event=(event);
  key_input.image=context->image;
  key_input.exception=context->exception;
  switch ((*event).type)
  {
    case ButtonPress:
    {
      XROIButtonPress(&event_input,(*crop_info),targets);
      break;
    }
    case ButtonRelease:
    {
      XCropButtonRelease(&event_input,(*crop_info));
      break;
    }
    case Expose:
    {
      XCropExpose(&event_input,event);
      break;
    }
    case KeyPress:
    {
      XROIKeyPress(&key_input,event,&context->key_targets);
      break;
    }
    case MotionNotify:
    {
      XROIMotion(&event_input,targets);
      break;
    }
    case SelectionRequest:
    {
      XCropSelectionRequest(event,(*roi_info),context->text);
    }
    default:
      break;
  }
}

static MagickBooleanType XROIWaitHead(const ROIContext *context,
  const ROITargets *targets,RectangleInfo *highlight_info)
{
  size_t
    *const state = targets->state;

  RectangleInfo
    *const roi_info = targets->roi_info;

  if (context->windows->info.mapped != MagickFalse)
    {
      /*
        Display pointer position.
      */
      (void) FormatLocaleString(context->text,MagickPathExtent,
        " %.17gx%.17g%+.20g%+.20g",(double) (*roi_info).width,(double)
        (*roi_info).height,(double) (*roi_info).x,(double) (*roi_info).y);
      XInfoWidget(context->display,context->windows,context->text);
    }
  (*highlight_info)=(*roi_info);
  (*highlight_info).x=(*roi_info).x-context->windows->image.x;
  (*highlight_info).y=(*roi_info).y-context->windows->image.y;
  if (((*highlight_info).width <= 3) || ((*highlight_info).height <= 3))
    {
      (*state)|=EscapeState;
      (*state)|=ExitState;
      return(MagickFalse);
    }
  return(MagickTrue);
}

#endif
