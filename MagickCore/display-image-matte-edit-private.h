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

  MagickCore private methods of display-image.c: the magnify window, pan
  thumbnail and matte-edit commands, from XMoveMagnifyPosition to
  XMatteEditImage; included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_MATTE_EDIT_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_MATTE_EDIT_PRIVATE_H

static void XMoveMagnifyLeft(XWindows *windows,const unsigned int quantum)
{
  if (windows->magnify.x > 0)
    windows->magnify.x-=(int) quantum;
}

static void XMoveMagnifyPosition(XWindows *windows,const unsigned int quantum,
  const KeySym key_symbol)
{
  switch ((int) key_symbol)
  {
    case XK_Left:
    case XK_KP_Left:
    {
      XMoveMagnifyLeft(windows,quantum);
      break;
    }
    case XK_Up:
    case XK_KP_Up:
    {
      if (windows->magnify.y > 0)
        windows->magnify.y-=(int) quantum;
      break;
    }
    default:
    {
      XMoveMagnifyRightDown(windows,quantum,key_symbol);
      break;
    }
  }
}

static void XApplyMagnifyKey(const KeySym key_symbol,Display *display,
  XWindows *windows,unsigned int quantum)
{
  switch ((int) key_symbol)
  {
    case QuitCommand:
    {
      (void) XWithdrawWindow(display,windows->magnify.id,
        windows->magnify.screen);
      break;
    }
    case XK_Home:
    case XK_KP_Home:
    {
      windows->magnify.x=(int) windows->image.width/2;
      windows->magnify.y=(int) windows->image.height/2;
      break;
    }
    default:
    {
      XMoveMagnifyPosition(windows,quantum,key_symbol);
      break;
    }
  }
}


/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X M a g n i f y W i n d o w C o m m a n d                                 %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XMagnifyWindowCommand() moves the image within an Magnify window by one
%  pixel as specified by the key symbol.
%
%  The format of the XMagnifyWindowCommand method is:
%
%      void XMagnifyWindowCommand(Display *display,XWindows *windows,
%        const MagickStatusType state,const KeySym key_symbol,
%        ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o display: Specifies a connection to an X server; returned from
%      XOpenDisplay.
%
%    o windows: Specifies a pointer to a XWindows structure.
%
%    o state: key mask.
%
%    o key_symbol: Specifies a KeySym which indicates which side of the image
%      to trim.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static void XMagnifyWindowCommand(const MagnifyWindowInput *input,
  const MagickStatusType state,const KeySym key_symbol)
{
  Display
    *const display = input->display;

  ExceptionInfo
    *const exception = input->exception;

  XWindows
    *const windows = input->windows;

  unsigned int
    quantum;

  /*
    User specified a magnify factor or position.
  */
  quantum=1;
  if ((state & Mod1Mask) != 0)
    quantum=10;
  XApplyMagnifyKey(key_symbol,display,windows,quantum);
  XMakeMagnifyImage(display,windows,exception);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X M a k e P a n I m a g e                                                 %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XMakePanImage() creates a thumbnail of the image and displays it in the Pan
%  icon window.
%
%  The format of the XMakePanImage method is:
%
%        void XMakePanImage(Display *display,XResourceInfo *resource_info,
%          XWindows *windows,Image *image,ExceptionInfo *exception)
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
%    o image: the image.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static void XMakePanImage(const XImageColormapTarget *target,Image *image,
  ExceptionInfo *exception)
{
  Display
    *const display = target->display;

  XResourceInfo
    *const resource_info = target->resource_info;

  XWindows
    *const windows = target->windows;

  MagickStatusType
    status;

  /*
    Create and display image for panning icon.
  */
  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  windows->pan.x=(int) windows->image.x;
  windows->pan.y=(int) windows->image.y;
  {
    const XMakeImageRequest
      image_request = { &windows->pan, image, windows->pan.width,
        windows->pan.height };

    status=XMakeImage(display,resource_info,&image_request,exception);
  }
  if (status == MagickFalse)
    ThrowXWindowException(ResourceLimitError,"MemoryAllocationFailed",
      image->filename);
  (void) XSetWindowBackgroundPixmap(display,windows->pan.id,
    windows->pan.pixmap);
  (void) XClearWindow(display,windows->pan.id);
  XDrawPanRectangle(display,windows);
  XSetCursorState(display,windows,MagickFalse);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X M a t t a E d i t I m a g e                                             %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XMatteEditImage() allows the user to interactively change the Matte channel
%  of an image.  If the image is PseudoClass it is promoted to DirectClass
%  before the matte information is stored.
%
%  The format of the XMatteEditImage method is:
%
%      MagickBooleanType XMatteEditImage(Display *display,
%        XResourceInfo *resource_info,XWindows *windows,Image **image,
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
static void XReplaceRowAlpha(Image **image,Quantum *q,const PixelInfo target,
  const char *matte)
{
  int
    x;

  PixelInfo
    pixel;

  for (x=0; x < (int) (*image)->columns; x++)
  {
    GetPixelInfoPixel(*image,q,&pixel);
    if (IsFuzzyEquivalencePixelInfo(&pixel,&target))
      SetPixelAlpha(*image,(Quantum) StringToLong(matte),q);
    q+=(ptrdiff_t) GetPixelChannels(*image);
  }
}

static void XDiscardMagnifyKeys(Display *display,XWindows *windows,
  XEvent *event)
{
  if ((*event).xkey.window == windows->magnify.id)
    {
      Window
        window;

      window=windows->magnify.id;
      while (XCheckWindowEvent(display,window,KeyPressMask,event)) ;
    }
}

static void XSelectPaintMethod(const EditMenuInput *menu,
  const PaintMethodTargets *targets)
{
  Display
    *const display = menu->display;

  XWindows
    *const windows = menu->windows;

  const char
    *const *const MatteEditMenu = menu->MatteEditMenu;

  const int
    id = menu->id;

  char
    *const command = menu->command;

  PaintMethod
    *const method = targets->method;

  char
    **methods;

  int
    entry;

  /*
    Select a method from the pop-up menu.
  */
  methods=GetCommandOptions(MagickMethodOptions);
  if (methods == (char **) NULL)
    return;
  {
    const XMenuRequest
      menu_request = { MatteEditMenu[id], (const char **) methods, command };

    entry=XMenuWidget(display,windows,&menu_request);
  }
  if (entry >= 0)
    (*method)=(PaintMethod) ParseCommandOption(MagickMethodOptions,
      MagickFalse,methods[entry]);
  methods=DestroyStringList(methods);
}

static void XSelectFuzzFactor(const EditMenuInput *menu,
  const char *const *FuzzMenu,char *fuzz,Image **image)
{
  Display
    *const display = menu->display;

  XWindows
    *const windows = menu->windows;

  const char
    *const *const MatteEditMenu = menu->MatteEditMenu;

  const int
    id = menu->id;

  char
    *const command = menu->command;

  int
    entry;

  /*
    Select a command from the pop-up menu.
  */
  {
    const XMenuRequest
      menu_request = { MatteEditMenu[id], FuzzMenu, command };

    entry=XMenuWidget(display,windows,&menu_request);
  }
  if (entry < 0)
    return;
  if (entry != 5)
    {
      (*image)->fuzz=StringToDoubleInterval(FuzzMenu[entry],(double)
        QuantumRange+1.0);
      return;
    }
  (void) CopyMagickString(fuzz,"20%",MagickPathExtent);
  {
    const XDialogRequest
      dialog_request = { "Ok", "Enter fuzz factor (0.0 - 99.9%):", fuzz };

    (void) XDialogWidget(display,windows,&dialog_request);
  }
  if (*fuzz == '\0')
    return;
  (void) ConcatenateMagickString(fuzz,"%",MagickPathExtent);
  (*image)->fuzz=StringToDoubleInterval(fuzz,(double) QuantumRange+
    1.0);
}

typedef struct _MatteEditPixelInput
{
  Image
    **image;

  CacheView
    *image_view;

  int
    x_offset,
    y_offset;

  const char
    *matte;

  ExceptionInfo
    *exception;

  XResourceInfo
    *resource_info;

  PaintMethod
    method;

  XColor
    border_color;
} MatteEditPixelInput;

static void XMattePoint(const MatteEditPixelInput *pixel_input)
{
  Image
    **const image = pixel_input->image;

  CacheView
    *const image_view = pixel_input->image_view;

  const int
    x_offset = pixel_input->x_offset,
    y_offset = pixel_input->y_offset;

  const char
    *const matte = pixel_input->matte;

  ExceptionInfo
    *const exception = pixel_input->exception;

  Quantum
    *q;

  /*
    Update matte information using point algorithm.
  */
  q=GetCacheViewAuthenticPixels(image_view,(ssize_t) x_offset,
    (ssize_t) y_offset,1,1,exception);
  if (q == (Quantum *) NULL)
    return;
  SetPixelAlpha(*image,(Quantum) StringToLong(matte),q);
  (void) SyncCacheViewAuthenticPixels(image_view,exception);
}

static void XMatteReplace(const MatteEditPixelInput *pixel_input)
{
  Image
    **const image = pixel_input->image;

  CacheView
    *const image_view = pixel_input->image_view;

  const int
    x_offset = pixel_input->x_offset,
    y_offset = pixel_input->y_offset;

  const char
    *const matte = pixel_input->matte;

  ExceptionInfo
    *const exception = pixel_input->exception;

  int
    y;

  PixelInfo
    target;

  Quantum
    *q;

  /*
    Update matte information using replace algorithm.
  */
  (void) GetOneCacheViewVirtualPixelInfo(image_view,(ssize_t)
    x_offset,(ssize_t) y_offset,&target,exception);
  for (y=0; y < (int) (*image)->rows; y++)
  {
    q=GetCacheViewAuthenticPixels(image_view,0,(ssize_t) y,
      (*image)->columns,1,exception);
    if (q == (Quantum *) NULL)
      break;
    XReplaceRowAlpha(image,q,target,matte);
    if (SyncCacheViewAuthenticPixels(image_view,exception) == MagickFalse)
      break;
  }
}

static void XResetRowAlpha(Image **image,Quantum *q,const char *matte)
{
  int
    x;

  for (x=0; x < (int) (*image)->columns; x++)
  {
    SetPixelAlpha(*image,(Quantum) StringToLong(matte),q);
    q+=(ptrdiff_t) GetPixelChannels(*image);
  }
}

static void XMatteReset(const MatteEditPixelInput *pixel_input)
{
  Image
    **const image = pixel_input->image;

  CacheView
    *const image_view = pixel_input->image_view;

  const char
    *const matte = pixel_input->matte;

  ExceptionInfo
    *const exception = pixel_input->exception;

  int
    y;

  Quantum
    *q;

  for (y=0; y < (int) (*image)->rows; y++)
  {
    q=QueueCacheViewAuthenticPixels(image_view,0,(ssize_t) y,
      (*image)->columns,1,exception);
    if (q == (Quantum *) NULL)
      break;
    XResetRowAlpha(image,q,matte);
    if (SyncCacheViewAuthenticPixels(image_view,exception) == MagickFalse)
      break;
  }
  if (StringToLong(matte) == (long) OpaqueAlpha)
    (*image)->alpha_trait=UndefinedPixelTrait;
}

static void XMatteFloodfill(const MatteEditPixelInput *pixel_input)
{
  Image
    **const image = pixel_input->image;

  const int
    x_offset = pixel_input->x_offset,
    y_offset = pixel_input->y_offset;

  const char
    *const matte = pixel_input->matte;

  ExceptionInfo
    *const exception = pixel_input->exception;

  XResourceInfo
    *const resource_info = pixel_input->resource_info;

  const PaintMethod
    method = pixel_input->method;

  const XColor
    border_color = pixel_input->border_color;

  ChannelType
    channel_mask;

  DrawInfo
    *draw_info;

  PixelInfo
    target;

  /*
    Update matte information using floodfill algorithm.
  */
  (void) GetOneVirtualPixelInfo(*image,
    GetPixelCacheVirtualMethod(*image),(ssize_t) x_offset,(ssize_t)
    y_offset,&target,exception);
  if (method == FillToBorderMethod)
    {
      target.red=(double) ScaleShortToQuantum(
        border_color.red);
      target.green=(double) ScaleShortToQuantum(
        border_color.green);
      target.blue=(double) ScaleShortToQuantum(
        border_color.blue);
    }
  draw_info=CloneDrawInfo(resource_info->image_info,
    (DrawInfo *) NULL);
  draw_info->fill.alpha=(double) ClampToQuantum(
    StringToDouble(matte,(char **) NULL));
  channel_mask=SetImageChannelMask(*image,AlphaChannel);
  (void) FloodfillPaintImage(*image,draw_info,&target,(ssize_t)
    x_offset,(ssize_t) y_offset,
    (MagickBooleanType) (method != FloodfillMethod),exception);
  (void) SetPixelChannelMask(*image,channel_mask);
  draw_info=DestroyDrawInfo(draw_info);
}

static MagickBooleanType XMatteEditPixels(
  const MatteEditPixelInput pixel_input,const PaintMethod method,
  Image **image,ExceptionInfo *exception)
{
  switch (method)
  {
    case PointMethod:
    default:
    {
      XMattePoint(&pixel_input);
      break;
    }
    case ReplaceMethod:
    {
      XMatteReplace(&pixel_input);
      break;
    }
    case FloodfillMethod:
    case FillToBorderMethod:
    {
      XMatteFloodfill(&pixel_input);
      break;
    }
    case ResetMethod:
    {
      /*
        Update matte information using reset algorithm.
      */
      if (SetImageStorageClass(*image,DirectClass,exception) == MagickFalse)
        return(MagickFalse);
      XMatteReset(&pixel_input);
      break;
    }
  }
  return(MagickTrue);
}

typedef struct _BorderColorTargets
{
  XColor
    *border_color;
} BorderColorTargets;

static void XSelectBorderColor(const EditMenuInput *menu,
  XResourceInfo *resource_info,const BorderColorTargets *targets)
{
  Display
    *const display = menu->display;

  XWindows
    *const windows = menu->windows;

  const char
    *const *const MatteEditMenu = menu->MatteEditMenu;

  const int
    id = menu->id;

  char
    *const command = menu->command;

  XColor
    *const border_color = targets->border_color;

  const char
    *ColorMenu[MaxNumberPens];

  int
    pen_number;

  int
    i;

  /*
    Initialize menu selections.
  */
  for (i=0; i < (int) (MaxNumberPens-2); i++)
    ColorMenu[i]=resource_info->pen_colors[i];
  ColorMenu[MaxNumberPens-2]="Browser...";
  ColorMenu[MaxNumberPens-1]=(const char *) NULL;
  /*
    Select a pen color from the pop-up menu.
  */
  {
    const XMenuRequest
      menu_request = { MatteEditMenu[id], (const char **) ColorMenu, command };

    pen_number=XMenuWidget(display,windows,&menu_request);
  }
  if (pen_number < 0)
    return;
  if (pen_number == (MaxNumberPens-2))
    {
      static char
        color_name[MagickPathExtent] = "gray";

      /*
        Select a pen color from a dialog.
      */
      resource_info->pen_colors[pen_number]=color_name;
      XColorBrowserWidget(display,windows,"Select",color_name);
      if (*color_name == '\0')
        return;
    }
  /*
    Set border color.
  */
  (void) XParseColor(display,windows->map_info->colormap,
    resource_info->pen_colors[pen_number],border_color);
}

static void XSelectMatteValue(const EditMenuInput *menu,
  const char *const *MatteMenu,char *message,char *matte)
{
  Display
    *const display = menu->display;

  XWindows
    *const windows = menu->windows;

  const char
    *const *const MatteEditMenu = menu->MatteEditMenu;

  const int
    id = menu->id;

  char
    *const command = menu->command;

  int
    entry;

  /*
    Select a command from the pop-up menu.
  */
  {
    const XMenuRequest
      menu_request = { MatteEditMenu[id], MatteMenu, command };

    entry=XMenuWidget(display,windows,&menu_request);
  }
  if (entry < 0)
    return;
  if (entry != 2)
    {
      (void) FormatLocaleString(matte,MagickPathExtent,"%g",
        (double) OpaqueAlpha);
      if (LocaleCompare(MatteMenu[entry],"Transparent") == 0)
        (void) FormatLocaleString(matte,MagickPathExtent,"%g",
          (double) TransparentAlpha);
      return;
    }
  (void) FormatLocaleString(message,MagickPathExtent,
    "Enter matte value (0 - " "%g" "):",(double) QuantumRange);
  {
    const XDialogRequest
      dialog_request = { "Matte", message, matte };

    (void) XDialogWidget(display,windows,&dialog_request);
  }
  if (*matte == '\0')
    return;
}

typedef struct _MatteCommandInput
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  const ModeType
    *MatteEditCommands;

  Image
    **image;

  ExceptionInfo
    *exception;

  const char
    *const *MatteEditMenu;

  char
    *command,
    *matte;

  PaintMethodTargets
    method_targets;

  BorderColorTargets
    border_targets;

  char
    *text;
} MatteCommandInput;

static void XMatteEditControl(const MatteCommandInput *input,const int id,
  size_t *state)
{
  Display
    *const display = input->display;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  const ModeType
    *const MatteEditCommands = input->MatteEditCommands;

  Image
    **const image = input->image;

  ExceptionInfo
    *const exception = input->exception;

  const XImageCacheContext
    command_context = { display, resource_info, windows, image, exception };

  switch (MatteEditCommands[id])
  {
    case MatteEditUndoCommand:
    {
      (void) XMagickCommand(&command_context,UndoCommand);
      break;
    }
    case MatteEditHelpCommand:
    {
      {
        const XHelpView view = { display, resource_info, windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Matte Edit",ImageMatteEditHelp);
      }
      break;
    }
    case MatteEditDismissCommand:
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

static void XMatteEditValues(const MatteCommandInput *input,const int id,
  size_t *state)
{
  Display
    *const display = input->display;

  XWindows
    *const windows = input->windows;

  const ModeType
    *const MatteEditCommands = input->MatteEditCommands;

  Image
    **const image = input->image;

  const char
    *const *const MatteEditMenu = input->MatteEditMenu;

  EditMenuInput
    menu_input;

  switch (MatteEditCommands[id])
  {
    case MatteEditFuzzCommand:
    {
      const char
        *const FuzzMenu[] =
        {
          "0%",
          "2%",
          "5%",
          "10%",
          "15%",
          "Dialog...",
          (char *) NULL,
        };

      static char
        fuzz[MagickPathExtent];

      menu_input.display=display;
      menu_input.windows=windows;
      menu_input.MatteEditMenu=MatteEditMenu;
      menu_input.id=id;
      menu_input.command=input->command;
      XSelectFuzzFactor(&menu_input,FuzzMenu,fuzz,image);
      break;
    }
    case MatteEditValueCommand:
    {
      const char
        *const MatteMenu[] =
        {
          "Opaque",
          "Transparent",
          "Dialog...",
          (char *) NULL,
        };

      static char
        message[MagickPathExtent];

      menu_input.display=display;
      menu_input.windows=windows;
      menu_input.MatteEditMenu=MatteEditMenu;
      menu_input.id=id;
      menu_input.command=input->command;
      XSelectMatteValue(&menu_input,MatteMenu,message,input->matte);
      break;
    }
    default:
    {
      XMatteEditControl(input,id,state);
      break;
    }
  }
}

static MagickBooleanType XMatteCommandBlock(const MatteCommandInput *input,
  XEvent *event,const Cursor cursor,size_t *state)
{
  Display
    *const display = input->display;

  XWindows
    *const windows = input->windows;

  const char
    *const *const MatteEditMenu = input->MatteEditMenu;

  const ModeType
    *const MatteEditCommands = input->MatteEditCommands;

  const PaintMethodTargets
    method_targets = input->method_targets;

  const BorderColorTargets
    border_targets = input->border_targets;

  int
    id;

  if ((*event).xany.window == windows->command.id)
    {
      EditMenuInput
        menu_input;

      /*
        Select a command from the Command widget.
      */
      id=XCommandWidget(display,windows,MatteEditMenu,event);
      if (id < 0)
        {
          (void) XCheckDefineCursor(display,windows->image.id,cursor);
          return(MagickTrue);
        }
      switch (MatteEditCommands[id])
      {
        case MatteEditMethod:
        {
          menu_input.display=display;
          menu_input.windows=windows;
          menu_input.MatteEditMenu=MatteEditMenu;
          menu_input.id=id;
          menu_input.command=input->command;
          XSelectPaintMethod(&menu_input,&method_targets);
          break;
        }
        case MatteEditBorderCommand:
        {
          menu_input.display=display;
          menu_input.windows=windows;
          menu_input.MatteEditMenu=MatteEditMenu;
          menu_input.id=id;
          menu_input.command=input->command;
          XSelectBorderColor(&menu_input,input->resource_info,&border_targets);
          break;
        }
        default:
        {
          XMatteEditValues(input,id,state);
          break;
        }
      }
      (void) XCheckDefineCursor(display,windows->image.id,cursor);
      return(MagickTrue);
    }
  return(MagickFalse);
}

static MagickBooleanType XMatteWritePixels(const MatteCommandInput *input,
  const int x_offset,const int y_offset)
{
  Image
    **const image = input->image;

  ExceptionInfo
    *const exception = input->exception;

  const PaintMethod
    method = *input->method_targets.method;

  const XColor
    border_color = *input->border_targets.border_color;

  CacheView
    *image_view;

  MatteEditPixelInput
    pixel_input;

  if (SetImageStorageClass(*image,DirectClass,exception) == MagickFalse)
    return(MagickFalse);
  if ((*image)->alpha_trait == UndefinedPixelTrait)
    (void) SetImageAlphaChannel(*image,OpaqueAlphaChannel,exception);
  image_view=AcquireAuthenticCacheView(*image,exception);
  pixel_input.image=image;
  pixel_input.image_view=image_view;
  pixel_input.x_offset=x_offset;
  pixel_input.y_offset=y_offset;
  pixel_input.matte=input->matte;
  pixel_input.exception=exception;
  pixel_input.resource_info=input->resource_info;
  pixel_input.method=method;
  pixel_input.border_color=border_color;
  if (XMatteEditPixels(pixel_input,method,image,exception) == MagickFalse)
    return(MagickFalse);
  image_view=DestroyCacheView(image_view);
  return(MagickTrue);
}

static void XClearMattePixel(const MatteCommandInput *input,XWindows *windows,
  int x_offset,int y_offset)
{
  (void) XClearArea(input->display,windows->image.id,x_offset,y_offset,1,1,
    MagickTrue);
  XPutPixel(windows->image.ximage,x_offset,y_offset,
    windows->pixel_info->background_color.pixel);
}

static MagickBooleanType XMatteUpdatePixels(const MatteCommandInput *input,
  int x_offset,int y_offset,size_t *state)
{
  XWindows
    *const windows = input->windows;

  Image
    **const image = input->image;

  unsigned int
    height,
    width;

  if (((*state) & UpdateConfigurationState) != 0)
    {
      int
        x,
        y;

      /*
        Matte edit is relative to image configuration.
      */
      XClearMattePixel(input,windows,x_offset,y_offset);
      width=(unsigned int) (*image)->columns;
      height=(unsigned int) (*image)->rows;
      x=0;
      y=0;
      if (windows->image.crop_geometry != (char *) NULL)
        (void) XParseGeometry(windows->image.crop_geometry,&x,&y,&width,
          &height);
      x_offset=((int) width*(windows->image.x+x_offset)/
        windows->image.ximage->width+x);
      y_offset=((int) height*(windows->image.y+y_offset)/
        windows->image.ximage->height+y);
      if ((x_offset < 0) || (y_offset < 0))
        return(MagickTrue);
      if ((x_offset >= (int) (*image)->columns) ||
          (y_offset >= (int) (*image)->rows))
        return(MagickTrue);
      if (XMatteWritePixels(input,x_offset,y_offset) == MagickFalse)
        return(MagickFalse);
      (*state)&=(unsigned int) (~UpdateConfigurationState);
    }
  return(MagickTrue);
}

static size_t XMatteKeyPress(const MatteCommandInput *input,XEvent *event,
  size_t state)
{
  Display
    *const display = input->display;

  XWindows
    *const windows = input->windows;

  char
    command[MagickPathExtent];

  KeySym
    key_symbol;

  XDiscardMagnifyKeys(display,windows,event);
  if ((*event).xkey.window != windows->image.id)
    return(state);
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
      state|=ExitState;
      break;
    }
    case XK_F1:
    case XK_Help:
    {
      {
        const XHelpView view = { display, input->resource_info, windows,
          MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Matte Edit",ImageMatteEditHelp);
      }
      break;
    }
    default:
    {
      (void) XBell(display,0);
      break;
    }
  }
  return(state);
}

typedef struct _MatteEventTargets
{
  int
    *x,
    *y;

  size_t
    *state;
} MatteEventTargets;

static void XMattePress(const MatteCommandInput *input,const XEvent *event,
  const MatteEventTargets *targets)
{
  Display
    *const display = input->display;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  Image
    **const image = input->image;

  ExceptionInfo
    *const exception = input->exception;

  int
    *const x = targets->x,
    *const y = targets->y;

  size_t
    *const state = targets->state;

  const XImageCacheContext
    command_context = { display, resource_info, windows, image, exception };

  if ((*event).xbutton.button != Button1)
    return;
  if (((*event).xbutton.window != windows->image.id) &&
      ((*event).xbutton.window != windows->magnify.id))
    return;
  /*
    Update matte data.
  */
  (*x)=(*event).xbutton.x;
  (*y)=(*event).xbutton.y;
  (void) XMagickCommand(&command_context,SaveToUndoBufferCommand);
  (*state)|=UpdateConfigurationState;
}

static void XMatteRelease(const MatteCommandInput *input,const XEvent *event,
  const Cursor cursor,const MatteEventTargets *targets)
{
  Display
    *const display = input->display;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  Image
    **const image = input->image;

  ExceptionInfo
    *const exception = input->exception;

  int
    *const x = targets->x,
    *const y = targets->y;

  size_t
    *const state = targets->state;

  const XImageColormapTarget
    cmap_target = { display, resource_info, windows };

  if ((*event).xbutton.button != Button1)
    return;
  if (((*event).xbutton.window != windows->image.id) &&
      ((*event).xbutton.window != windows->magnify.id))
    return;
  /*
    Update colormap information.
  */
  (*x)=(*event).xbutton.x;
  (*y)=(*event).xbutton.y;
  XConfigureImageColormap(&cmap_target,*image,exception);
  (void) XConfigureImage(&cmap_target,*image,exception);
  XInfoWidget(display,windows,input->text);
  (void) XCheckDefineCursor(display,windows->image.id,cursor);
  (*state)&=(unsigned int) (~UpdateConfigurationState);
}

static void XMatteEditEvent(const MatteCommandInput *input,XEvent *event,
  const Cursor cursor,const MatteEventTargets *targets)
{
  Display
    *const display = input->display;

  XWindows
    *const windows = input->windows;

  int
    *const x = targets->x,
    *const y = targets->y;

  size_t
    *const state = targets->state;

  switch ((*event).type)
  {
    case ButtonPress:
    {
      XMattePress(input,event,targets);
      break;
    }
    case ButtonRelease:
    {
      XMatteRelease(input,event,cursor,targets);
      break;
    }
    case Expose:
      break;
    case KeyPress:
    {
      (*state)=XMatteKeyPress(input,event,(*state));
      break;
    }
    case MotionNotify:
    {
      /*
        Map and unmap Info widget as cursor crosses its boundaries.
      */
      (*x)=(*event).xmotion.x;
      (*y)=(*event).xmotion.y;
      XTrackInfoWidget(display,windows,(*x),(*y));
      break;
    }
    default:
      break;
  }
}

static MagickBooleanType XMatteEditStep(const MatteCommandInput *input,
  const Cursor cursor,const MatteEventTargets *targets)
{
  Display
    *const display = input->display;

  ExceptionInfo
    *const exception = input->exception;

  XWindows
    *const windows = input->windows;

  int
    *const x = targets->x,
    *const y = targets->y;

  size_t
    *const state = targets->state;

  int
    x_offset,
    y_offset;

  XEvent
    event;

  if (windows->info.mapped != MagickFalse)
    {
      /*
        Display pointer position.
      */
      (void) FormatLocaleString(input->text,MagickPathExtent," %+d%+d ",
        (*x)+windows->image.x,(*y)+windows->image.y);
      XInfoWidget(display,windows,input->text);
    }
  /*
    Wait for next event.
  */
  XScreenEvent(display,windows,&event,exception);
  if (XMatteCommandBlock(input,&event,cursor,state) != MagickFalse)
    return(MagickTrue);
  XMatteEditEvent(input,&event,cursor,targets);
  if (event.xany.window == windows->magnify.id)
    {
      (*x)=windows->magnify.x-windows->image.x;
      (*y)=windows->magnify.y-windows->image.y;
    }
  x_offset=(*x);
  y_offset=(*y);
  if (XMatteUpdatePixels(input,x_offset,y_offset,state) == MagickFalse)
    return(MagickFalse);
  return(MagickTrue);
}

static const ModeType
  MatteEditCommandTable[] =
  {
    MatteEditMethod,
    MatteEditBorderCommand,
    MatteEditFuzzCommand,
    MatteEditValueCommand,
    MatteEditUndoCommand,
    MatteEditHelpCommand,
    MatteEditDismissCommand
  };

static void XMapMatteEditCommand(Display *display,XWindows *windows,
  const char *const *MatteEditMenu)
{
  (void) CloneString(&windows->command.name,"Matte Edit");
  windows->command.data=4;
  (void) XCommandWidget(display,windows,MatteEditMenu,(XEvent *) NULL);
  (void) XMapRaised(display,windows->command.id);
  {
    const XClientReason
      reason = { windows->im_update_widget, CurrentTime };

    XClientMessage(display,windows->image.id,windows->im_protocols,&reason);
  }
}

static Cursor XMakeMatteCursor(Display *display,XResourceInfo *resource_info,
  XWindows *windows)
{
  Cursor
    cursor;

  {
    const XCursorColors
      cursor_colors = { resource_info->background_color,
        resource_info->foreground_color };

    cursor=XMakeCursor(display,windows->image.id,windows->map_info->colormap,
      &cursor_colors);
  }
  return(cursor);
}

static MagickBooleanType XMatteEditImage(const XImageCacheContext *edit)
{
  Display
    *const display = edit->display;

  XResourceInfo
    *const resource_info = edit->resource_info;

  XWindows
    *const windows = edit->windows;

  Image
    **const image = edit->image;

  ExceptionInfo
    *const exception = edit->exception;

  const char
    *const MatteEditMenu[] =
    {
      "Method",
      "Border Color",
      "Fuzz",
      "Matte Value",
      "Undo",
      "Help",
      "Dismiss",
      (char *) NULL
    };

  static char
    matte[MagickPathExtent] = "0";

  static PaintMethod
    method = PointMethod;

  static XColor
    border_color = { 0, 0, 0, 0, 0, 0 };

  char
    command[MagickPathExtent],
    text[MagickPathExtent];

  Cursor
    cursor;

  int
    x,
    y;

  size_t
    state;

  const PaintMethodTargets
    method_targets = { &method };

  const BorderColorTargets
    border_targets = { &border_color };

  const MatteEventTargets
    event_targets = { &x, &y, &state };

  const MatteCommandInput
    command_input = { display, resource_info, windows, MatteEditCommandTable,
      image, exception, MatteEditMenu, command, matte, method_targets,
      border_targets, text };

  /*
    Map Command widget.
  */
  XMapMatteEditCommand(display,windows,MatteEditMenu);
  /*
    Make cursor.
  */
  cursor=XMakeMatteCursor(display,resource_info,windows);
  (void) XCheckDefineCursor(display,windows->image.id,cursor);
  /*
    Track pointer until button 1 is pressed.
  */
  XQueryPosition(display,windows->image.id,&x,&y);
  (void) XSelectInput(display,windows->image.id,
    windows->image.attributes.event_mask | PointerMotionMask);
  state=DefaultState;
  do
  {
    if (XMatteEditStep(&command_input,cursor,&event_targets) == MagickFalse)
      return(MagickFalse);
  } while ((state & ExitState) == 0);
  (void) XSelectInput(display,windows->image.id,
    windows->image.attributes.event_mask);
  XSetCursorState(display,windows,MagickFalse);
  (void) XFreeCursor(display,cursor);
  return(MagickTrue);
}

#endif
