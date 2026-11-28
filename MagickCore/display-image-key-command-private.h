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

  MagickCore private methods of display-image.c: the image-window key
  commands and the command appliers from XApplyOpenCommand to
  XApplyFlopToImage; included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_KEY_COMMAND_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_KEY_COMMAND_PRIVATE_H


/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X I m a g e W i n d o w C o m m a n d                                     %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XImageWindowCommand() makes a transform to the image or Image window as
%  specified by a user menu button or keyboard command.
%
%  The format of the XImageWindowCommand method is:
%
%      DisplayCommand XImageWindowCommand(Display *display,
%        XResourceInfo *resource_info,XWindows *windows,
%        const MagickStatusType state,KeySym key_symbol,Image **image,
%        ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o nexus:  Method XImageWindowCommand returns an image when the
%      user chooses 'Open Image' from the command menu.  Otherwise a null
%      image is returned.
%
%    o display: Specifies a connection to an X server; returned from
%      XOpenDisplay.
%
%    o resource_info: Specifies a pointer to a X11 XResourceInfo structure.
%
%    o windows: Specifies a pointer to a XWindows structure.
%
%    o state: key mask.
%
%    o key_symbol: Specifies a command to perform.
%
%    o image: the image;  XImageWIndowCommand may transform the image and
%      return a new image pointer.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static void XClampTrimTopQuantum(XResourceInfo *resource_info,
  const RectangleInfo crop_info)
{
  if (resource_info->quantum >= (int) crop_info.height)
    resource_info->quantum=(int) crop_info.height-1;
}

static void XClampTrimBottomQuantum(XResourceInfo *resource_info,
  const RectangleInfo crop_info)
{
  if (resource_info->quantum >= (int) (crop_info.height-(ssize_t) crop_info.y))
    resource_info->quantum=(int) (crop_info.height-(ssize_t) crop_info.y-1);
}

static void XClampTrimLeftQuantum(XResourceInfo *resource_info,
  const RectangleInfo crop_info)
{
  if (resource_info->quantum >= (int) crop_info.width)
    resource_info->quantum=(int) crop_info.width-1;
}

static void XClampTrimRightQuantum(XResourceInfo *resource_info,
  const RectangleInfo crop_info)
{
  if (resource_info->quantum >= (int) (crop_info.width-(ssize_t) crop_info.x))
    resource_info->quantum=(int) (crop_info.width-(ssize_t) crop_info.x-1);
}

typedef struct _XKeyCommandInfo
{
  int
    key;

  MagickStatusType
    first_mask;

  DisplayCommand
    first_command;

  MagickStatusType
    second_mask;

  DisplayCommand
    second_command,
    plain_command,
    control_command;
} XKeyCommandInfo;

static const XKeyCommandInfo
  ImageWindowKeyCommands[] =
  {
    { XK_o, ControlMask, OpenCommand, ControlMask, OpenCommand, NullCommand,
      OpenCommand },
    { XK_space, ControlMask, NextCommand, ControlMask, NextCommand,
      NextCommand, NextCommand },
    { XK_BackSpace, ControlMask, FormerCommand, ControlMask, FormerCommand,
      FormerCommand, FormerCommand },
    { XK_s, Mod1Mask, SwirlCommand, ControlMask, SaveCommand, ShearCommand,
      SaveCommand },
    { XK_p, Mod1Mask, OilPaintCommand, Mod4Mask, ColorCommand, NullCommand,
      PrintCommand },
    { XK_Print, Mod1Mask, OilPaintCommand, Mod4Mask, ColorCommand,
      NullCommand, PrintCommand },
    { XK_d, Mod4Mask, DrawCommand, ControlMask, DeleteCommand, NullCommand,
      DeleteCommand },
    { XK_Select, ControlMask, SelectCommand, ControlMask, SelectCommand,
      NullCommand, SelectCommand },
    { XK_n, ControlMask, NewCommand, ControlMask, NewCommand, NullCommand,
      NewCommand },
    { XK_q, ControlMask, QuitCommand, ControlMask, QuitCommand, QuitCommand,
      QuitCommand },
    { XK_Escape, ControlMask, QuitCommand, ControlMask, QuitCommand,
      QuitCommand, QuitCommand },
    { XK_z, ControlMask, UndoCommand, ControlMask, UndoCommand, NullCommand,
      UndoCommand },
    { XK_Undo, ControlMask, UndoCommand, ControlMask, UndoCommand,
      NullCommand, UndoCommand },
    { XK_r, ControlMask, RedoCommand, ControlMask, RedoCommand, RollCommand,
      RedoCommand },
    { XK_Redo, ControlMask, RedoCommand, ControlMask, RedoCommand,
      RollCommand, RedoCommand },
    { XK_x, ControlMask, CutCommand, ControlMask, CutCommand, NullCommand,
      CutCommand },
    { XK_c, Mod1Mask, CharcoalDrawCommand, ControlMask, CopyCommand,
      CropCommand, CopyCommand },
    { XK_v, Mod4Mask, CompositeCommand, ControlMask, PasteCommand,
      FlipCommand, PasteCommand },
    { XK_Insert, Mod4Mask, CompositeCommand, ControlMask, PasteCommand,
      FlipCommand, PasteCommand },
    { XK_less, ControlMask, HalfSizeCommand, ControlMask, HalfSizeCommand,
      HalfSizeCommand, HalfSizeCommand },
    { XK_minus, ControlMask, OriginalSizeCommand, ControlMask,
      OriginalSizeCommand, OriginalSizeCommand, OriginalSizeCommand },
    { XK_greater, ControlMask, DoubleSizeCommand, ControlMask,
      DoubleSizeCommand, DoubleSizeCommand, DoubleSizeCommand },
    { XK_percent, ControlMask, ResizeCommand, ControlMask, ResizeCommand,
      ResizeCommand, ResizeCommand },
    { XK_at, ControlMask, RefreshCommand, ControlMask, RefreshCommand,
      RefreshCommand, RefreshCommand },
    { XK_bracketleft, ControlMask, ChopCommand, ControlMask, ChopCommand,
      ChopCommand, ChopCommand },
    { XK_h, ControlMask, FlopCommand, ControlMask, FlopCommand, FlopCommand,
      FlopCommand },
    { XK_slash, ControlMask, RotateRightCommand, ControlMask,
      RotateRightCommand, RotateRightCommand, RotateRightCommand },
    { XK_backslash, ControlMask, RotateLeftCommand, ControlMask,
      RotateLeftCommand, RotateLeftCommand, RotateLeftCommand },
    { XK_asterisk, ControlMask, RotateCommand, ControlMask, RotateCommand,
      RotateCommand, RotateCommand },
    { XK_t, ControlMask, TrimCommand, ControlMask, TrimCommand, TrimCommand,
      TrimCommand },
    { XK_H, ControlMask, HueCommand, ControlMask, HueCommand, HueCommand,
      HueCommand },
    { XK_S, ControlMask, SaturationCommand, ControlMask, SaturationCommand,
      SaturationCommand, SaturationCommand },
    { XK_L, ControlMask, BrightnessCommand, ControlMask, BrightnessCommand,
      BrightnessCommand, BrightnessCommand },
    { XK_G, ControlMask, GammaCommand, ControlMask, GammaCommand,
      GammaCommand, GammaCommand },
    { XK_C, ControlMask, SpiffCommand, ControlMask, SpiffCommand,
      SpiffCommand, SpiffCommand },
    { XK_Z, ControlMask, DullCommand, ControlMask, DullCommand, DullCommand,
      DullCommand },
    { XK_N, ControlMask, NormalizeCommand, ControlMask, NormalizeCommand,
      NormalizeCommand, NormalizeCommand },
    { XK_equal, ControlMask, EqualizeCommand, ControlMask, EqualizeCommand,
      EqualizeCommand, EqualizeCommand },
    { XK_asciitilde, ControlMask, NegateCommand, ControlMask, NegateCommand,
      NegateCommand, NegateCommand },
    { XK_period, ControlMask, GrayscaleCommand, ControlMask, GrayscaleCommand,
      GrayscaleCommand, GrayscaleCommand },
    { XK_numbersign, ControlMask, QuantizeCommand, ControlMask,
      QuantizeCommand, QuantizeCommand, QuantizeCommand },
    { XK_F2, ControlMask, DespeckleCommand, ControlMask, DespeckleCommand,
      DespeckleCommand, DespeckleCommand },
    { XK_F3, ControlMask, EmbossCommand, ControlMask, EmbossCommand,
      EmbossCommand, EmbossCommand },
    { XK_F4, ControlMask, ReduceNoiseCommand, ControlMask, ReduceNoiseCommand,
      ReduceNoiseCommand, ReduceNoiseCommand },
    { XK_F5, ControlMask, AddNoiseCommand, ControlMask, AddNoiseCommand,
      AddNoiseCommand, AddNoiseCommand },
    { XK_F6, ControlMask, SharpenCommand, ControlMask, SharpenCommand,
      SharpenCommand, SharpenCommand },
    { XK_F7, ControlMask, BlurCommand, ControlMask, BlurCommand, BlurCommand,
      BlurCommand },
    { XK_F8, ControlMask, ThresholdCommand, ControlMask, ThresholdCommand,
      ThresholdCommand, ThresholdCommand },
    { XK_F9, ControlMask, EdgeDetectCommand, ControlMask, EdgeDetectCommand,
      EdgeDetectCommand, EdgeDetectCommand },
    { XK_F10, ControlMask, SpreadCommand, ControlMask, SpreadCommand,
      SpreadCommand, SpreadCommand },
    { XK_F11, ControlMask, ShadeCommand, ControlMask, ShadeCommand,
      ShadeCommand, ShadeCommand },
    { XK_F12, ControlMask, RaiseCommand, ControlMask, RaiseCommand,
      RaiseCommand, RaiseCommand },
    { XK_F13, ControlMask, SegmentCommand, ControlMask, SegmentCommand,
      SegmentCommand, SegmentCommand },
    { XK_i, Mod1Mask, ImplodeCommand, ControlMask, NullCommand, NullCommand,
      NullCommand },
    { XK_w, Mod1Mask, WaveCommand, ControlMask, NullCommand, NullCommand,
      NullCommand },
    { XK_m, Mod4Mask, MatteCommand, ControlMask, NullCommand, NullCommand,
      NullCommand },
    { XK_b, Mod4Mask, AddBorderCommand, ControlMask, NullCommand, NullCommand,
      NullCommand },
    { XK_f, Mod4Mask, AddFrameCommand, ControlMask, NullCommand, NullCommand,
      NullCommand },
    { XK_exclam, Mod4Mask, CommentCommand, ControlMask, NullCommand,
      NullCommand, NullCommand },
    { XK_a, Mod1Mask, ApplyCommand, Mod4Mask, AnnotateCommand, NullCommand,
      RegionOfInterestCommand },
    { XK_question, ControlMask, InfoCommand, ControlMask, InfoCommand,
      InfoCommand, InfoCommand },
    { XK_plus, ControlMask, ZoomCommand, ControlMask, ZoomCommand,
      ZoomCommand, ZoomCommand },
    { XK_Execute, ControlMask, LaunchCommand, ControlMask, LaunchCommand,
      LaunchCommand, LaunchCommand },
    { XK_F1, ControlMask, HelpCommand, ControlMask, HelpCommand, HelpCommand,
      HelpCommand },
    { XK_Find, ControlMask, BrowseDocumentationCommand, ControlMask,
      BrowseDocumentationCommand, BrowseDocumentationCommand,
      BrowseDocumentationCommand }
  };

static DisplayCommand XLookupKeyCommand(const int key,
  const MagickStatusType state)
{
  size_t
    i;

  for (i=0; i < (sizeof(ImageWindowKeyCommands)/
       sizeof(*ImageWindowKeyCommands)); i++)
  {
    if (ImageWindowKeyCommands[i].key != key)
      continue;
    if ((state & ImageWindowKeyCommands[i].first_mask) != 0)
      return(ImageWindowKeyCommands[i].first_command);
    if ((state & ImageWindowKeyCommands[i].second_mask) != 0)
      return(ImageWindowKeyCommands[i].second_command);
    if ((state & ControlMask) == 0)
      return(ImageWindowKeyCommands[i].plain_command);
    return(ImageWindowKeyCommands[i].control_command);
  }
  return(NullCommand);
}

static DisplayCommand XImmutableWindowCommand(const KeySym key_symbol)
{
  /*
    Virtual image window has a restricted command set.
  */
  switch (key_symbol)
  {
    case XK_question:
      return(InfoCommand);
    case XK_p:
    case XK_Print:
      return(PrintCommand);
    case XK_space:
      return(NextCommand);
    case XK_q:
    case XK_Escape:
      return(QuitCommand);
    default:
      break;
  }
  return(NullCommand);
}

static void XTrimBottomEdge(const KeySym key_symbol,
  XResourceInfo *resource_info,RectangleInfo *crop_info)
{
  if ((key_symbol == XK_Down) || (key_symbol == XK_KP_Down))
    {
      XClampTrimBottomQuantum(resource_info,(*crop_info));
      (*crop_info).y+=resource_info->quantum;
      (*crop_info).height-=(size_t) resource_info->quantum;
    }
}

static void XTrimVerticalEdges(XResourceInfo *resource_info,
  const KeySym key_symbol,RectangleInfo *crop_info)
{
  if ((key_symbol == XK_Up) || (key_symbol == XK_KP_Up))
    {
      XClampTrimTopQuantum(resource_info,(*crop_info));
      (*crop_info).height-=(size_t) resource_info->quantum;
    }
  XTrimBottomEdge(key_symbol,resource_info,crop_info);
}

static DisplayCommand XTrimImageWindowEdge(const ImageWindowKeyInput *input,
  const KeySym key_symbol)
{
  Display
    *const display = input->display;

  ExceptionInfo
    *const exception = input->exception;

  Image
    **const image = input->image;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  RectangleInfo
    crop_info;

  /*
    Trim one pixel from edge of image.
  */
  crop_info.x=0;
  crop_info.y=0;
  crop_info.width=(size_t) windows->image.ximage->width;
  crop_info.height=(size_t) windows->image.ximage->height;
  XTrimVerticalEdges(resource_info,key_symbol,&crop_info);
  if ((key_symbol == XK_Left) || (key_symbol == XK_KP_Left))
    {
      XClampTrimLeftQuantum(resource_info,crop_info);
      crop_info.width-=(size_t) resource_info->quantum;
    }
  if ((key_symbol == XK_Right) || (key_symbol == XK_KP_Right))
    {
      XClampTrimRightQuantum(resource_info,crop_info);
      crop_info.x+=resource_info->quantum;
      crop_info.width-=(size_t) resource_info->quantum;
    }
  if ((windows->image.x+(int) windows->image.width) > (int) crop_info.width)
    windows->image.x=(int) (crop_info.width-windows->image.width);
  if ((windows->image.y+(int) windows->image.height) > (int) crop_info.height)
    windows->image.y=(int) (crop_info.height-windows->image.height);
  XSetCropGeometry(display,windows,&crop_info,*image);
  windows->image.window_changes.width=(int) crop_info.width;
  windows->image.window_changes.height=(int) crop_info.height;
  (void) XSetWindowBackgroundPixmap(display,windows->image.id,None);
  (void) XConfigureImage(display,resource_info,windows,*image,
    exception);
  return(NullCommand);
}

static const char
  Digits[] = "01234567890";

static void XEnterWindowDigit(XResourceInfo *resource_info,
  const KeySym key_symbol,char *delta,KeySym *last_symbol)
{
  size_t
    length;

  if ((((*last_symbol) < XK_0) || ((*last_symbol) > XK_9)))
    {
      *delta='\0';
      resource_info->quantum=1;
    }
  (*last_symbol)=key_symbol;
  length=strlen(delta);
  if (length < MagickPathExtent)
    {
      delta[length]=Digits[key_symbol-XK_0];
      delta[length+1]='\0';
    }
  resource_info->quantum=StringToLong(delta);
}

static MagickBooleanType IsImageWindowTranslateKey(const KeySym key_symbol)
{
  switch ((int) key_symbol)
  {
    case XK_Next:
    case XK_Prior:
    case XK_Home:
    case XK_KP_Home:
      return(MagickTrue);
    default:
      break;
  }
  return(MagickFalse);
}

static DisplayCommand XImageWindowArrowCommand(const ImageWindowKeyInput *input,
  const MagickStatusType state,const KeySym key_symbol)
{
  Display
    *const display = input->display;

  Image
    **const image = input->image;

  XWindows
    *const windows = input->windows;

  if ((state & Mod1Mask) != 0)
    return(XTrimImageWindowEdge(input,key_symbol));
  XTranslateImage(display,windows,*image,key_symbol);
  return(NullCommand);
}

static MagickBooleanType IsImageWindowHorizontalKey(const KeySym key_symbol)
{
  switch ((int) key_symbol)
  {
    case XK_Left:
    case XK_KP_Left:
    case XK_Right:
    case XK_KP_Right:
      return(MagickTrue);
    default:
      break;
  }
  return(MagickFalse);
}

static MagickBooleanType IsImageWindowArrowKey(const KeySym key_symbol)
{
  switch ((int) key_symbol)
  {
    case XK_Up:
    case XK_KP_Up:
    case XK_Down:
    case XK_KP_Down:
      return(MagickTrue);
    default:
      break;
  }
  return(IsImageWindowHorizontalKey(key_symbol));
}

static DisplayCommand XImageWindowKeyCommand(const ImageWindowKeyInput *input,
  const MagickStatusType state,const KeySym key_symbol)
{
  Display
    *const display = input->display;

  Image
    **const image = input->image;

  XWindows
    *const windows = input->windows;

  switch ((int) key_symbol)
  {
    case XK_P:
    {
      if ((state & ShiftMask) == 0)
        return(NullCommand);
      return(ShowPreviewCommand);
    }
    case XK_Menu:
    {
      (void) XMapRaised(display,windows->command.id);
      return(NullCommand);
    }
    default:
      break;
  }
  if (IsImageWindowArrowKey(key_symbol) != MagickFalse)
    return(XImageWindowArrowCommand(input,state,key_symbol));
  if (IsImageWindowTranslateKey(key_symbol) != MagickFalse)
    {
      XTranslateImage(display,windows,*image,key_symbol);
      return(NullCommand);
    }
  return(XLookupKeyCommand((int) key_symbol,state));
}

static DisplayCommand XImageWindowCommand(const ImageWindowKeyInput *input,
  const MagickStatusType state,KeySym key_symbol)
{
  XResourceInfo
    *const resource_info = input->resource_info;

  static char
    delta[MagickPathExtent+1] = "";

  static KeySym
    last_symbol = XK_0;

  if ((key_symbol >= XK_0) && (key_symbol <= XK_9))
    {
      XEnterWindowDigit(resource_info,key_symbol,delta,&last_symbol);
      return(NullCommand);
    }
  last_symbol=key_symbol;
  if (resource_info->immutable)
    return(XImmutableWindowCommand(key_symbol));
  return(XImageWindowKeyCommand(input,state,key_symbol));
}
static inline MagickBooleanType IsImageWindowUncropped(
  const XWindows *windows,Image **image)
{
  return((MagickBooleanType) ((windows->image.crop_geometry == (char *) NULL) &&
    ((int) (*image)->columns == windows->image.ximage->width) &&
    ((int) (*image)->rows == windows->image.ximage->height)));
}

static inline MagickBooleanType IsImageWindowOriginalSize(
  const XWindows *windows,Image **image)
{
  return((MagickBooleanType) ((windows->image.width == (unsigned int)
    (*image)->columns) && (windows->image.height == (unsigned int)
    (*image)->rows) && (windows->image.crop_geometry == (char *) NULL)));
}

typedef struct _XMagickCommandContext
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  Image
    **image;

  ImageInfo
    *image_info;

  ExceptionInfo
    *exception;

  char
    *color;

  QuantizeInfo
    *quantize_info;
} XMagickCommandContext;

static Image *XApplyOpenCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  Image
    *nexus;

  /*
    Load image.
  */
  nexus=XOpenImage(display,resource_info,windows,MagickFalse);
  return(nexus);
}

static void XApplyNextCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  int
    i;

  /*
    Display next image.
  */
  for (i=0; i < resource_info->quantum; i++)
    {
      const XClientReason
        reason = { windows->im_next_image, CurrentTime };

      XClientMessage(display,windows->image.id,windows->im_protocols,&reason);
    }
}

static void XApplyFormerCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  int
    i;

  /*
    Display former image.
  */
  for (i=0; i < resource_info->quantum; i++)
    {
      const XClientReason
        reason = { windows->im_former_image, CurrentTime };

      XClientMessage(display,windows->image.id,windows->im_protocols,&reason);
    }
}

static Image *XApplySelectCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  ExceptionInfo
    *const exception = context->exception;

  Image
    *nexus;

  int
    status;

  /*
    Select image.
  */
  if (*resource_info->home_directory == '\0')
    (void) CopyMagickString(resource_info->home_directory,".",
      MagickPathExtent);
  status=chdir(resource_info->home_directory);
  if (status == -1)
    (void) ThrowMagickException(exception,GetMagickModule(),FileOpenError,
      "UnableToOpenFile","%s",resource_info->home_directory);
  nexus=XOpenImage(display,resource_info,windows,MagickTrue);
  return(nexus);
}

static void XApplyPrintCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  Image
    **const image = context->image;

  ExceptionInfo
    *const exception = context->exception;

  MagickStatusType
    status;

  /*
    Print image.
  */
  status=XPrintImage(display,resource_info,windows,*image,exception);
  if (status == MagickFalse)
    {
      char
        message[MagickPathExtent];

      (void) FormatLocaleString(message,MagickPathExtent,"%s:%s",
        exception->reason != (char *) NULL ? exception->reason : "",
        exception->description != (char *) NULL ? exception->description :
        "");
      XNoticeWidget(display,windows,"Unable to print file:",message);
      return;
    }
}

static void XApplyDeleteCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XWindows
    *const windows = context->windows;

  MagickStatusType
    status;

  static char
    filename[MagickPathExtent] = "\0";

  /*
    Delete image file.
  */
  XFileBrowserWidget(display,windows,"Delete",filename);
  if (*filename == '\0')
    return;
  status=ShredFile(filename);
  if (remove_utf8(filename) < 0)
    status=MagickTrue;
  if (status != MagickFalse)
    XNoticeWidget(display,windows,"Unable to delete image file:",filename);
}

static Image *XApplyVisualDirectoryCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  ExceptionInfo
    *const exception = context->exception;

  Image
    *nexus;

  /*
    Visual Image directory.
  */
  nexus=XVisualDirectoryImage(display,resource_info,windows,exception);
  return(nexus);
}

static void XApplyCutCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  Image
    **const image = context->image;

  ExceptionInfo
    *const exception = context->exception;

  /*
    Cut image.
  */
  (void) XCropImage(display,resource_info,windows,*image,CutMode,exception);
}

static void XApplyCopyCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  Image
    **const image = context->image;

  ExceptionInfo
    *const exception = context->exception;

  /*
    Copy image.
  */
  (void) XCropImage(display,resource_info,windows,*image,CopyMode,
    exception);
}

static void XApplyPasteCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  Image
    **const image = context->image;

  ExceptionInfo
    *const exception = context->exception;

  MagickStatusType
    status;

  /*
    Paste image.
  */
  status=XPasteImage(display,resource_info,windows,*image,exception);
  if (status == MagickFalse)
    {
      XNoticeWidget(display,windows,"Unable to paste X image",
        (*image)->filename);
      return;
    }
}

static void XApplyHalfSizeCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  Image
    **const image = context->image;

  ExceptionInfo
    *const exception = context->exception;

  /*
    Half image size.
  */
  windows->image.window_changes.width=windows->image.ximage->width/2;
  windows->image.window_changes.height=windows->image.ximage->height/2;
  (void) XConfigureImage(display,resource_info,windows,*image,exception);
}

static void XApplyOriginalSizeCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  Image
    **const image = context->image;

  ExceptionInfo
    *const exception = context->exception;

  /*
    Original image size.
  */
  windows->image.window_changes.width=(int) (*image)->columns;
  windows->image.window_changes.height=(int) (*image)->rows;
  (void) XConfigureImage(display,resource_info,windows,*image,exception);
}

static void XApplyDoubleSizeCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  Image
    **const image = context->image;

  ExceptionInfo
    *const exception = context->exception;

  /*
    Double the image size.
  */
  windows->image.window_changes.width=windows->image.ximage->width << 1;
  windows->image.window_changes.height=windows->image.ximage->height << 1;
  (void) XConfigureImage(display,resource_info,windows,*image,exception);
}

static void XApplyRefreshCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  Image
    **const image = context->image;

  ExceptionInfo
    *const exception = context->exception;

  (void) XConfigureImage(display,resource_info,windows,*image,exception);
}

static void XApplyCropCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  Image
    **const image = context->image;

  ExceptionInfo
    *const exception = context->exception;

  /*
    Crop image.
  */
  (void) XCropImage(display,resource_info,windows,*image,CropMode,
    exception);
}

static void XApplyChopCommand(const XMagickCommandContext *context)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  Image
    **const image = context->image;

  ExceptionInfo
    *const exception = context->exception;

  MagickStatusType
    status;

  /*
    Chop image.
  */
  status=XChopImage(display,resource_info,windows,image,exception);
  if (status == MagickFalse)
    {
      XNoticeWidget(display,windows,"Unable to cut X image",
        (*image)->filename);
      return;
    }
}

static void XApplyFlopToImage(Display *display,XWindows *windows,Image **image,
  ExceptionInfo *exception)
{
  Image
    *flop_image;

  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  flop_image=FlopImage(*image,exception);
  if (flop_image != (Image *) NULL)
    {
      *image=DestroyImage(*image);
      *image=flop_image;
    }
}

#endif
