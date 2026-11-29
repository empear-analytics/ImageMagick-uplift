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

  MagickCore private methods of display-image.c: the open, pan, paste and
  print commands, from XSelectCommandLineFile to XPrintImage; included by that
  file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_OPEN_PASTE_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_OPEN_PASTE_PRIVATE_H

static MagickBooleanType XSelectCommandLineFile(Display *display,
  XWindows *windows,char *filename)
{
  char
    **filelist,
    **files;

  int
    count,
    status;

  int
    i,
    j;

  /*
    Select next image from the command line.
  */
  status=XGetCommand(display,windows->image.id,&files,&count);
  if (status == 0)
    {
      ThrowXWindowException(XServerError,"UnableToGetProperty","...");
      return(MagickFalse);
    }
  filelist=(char **) AcquireQuantumMemory((size_t) count,sizeof(*filelist));
  if (filelist == (char **) NULL)
    {
      ThrowXWindowException(ResourceLimitError,"MemoryAllocationFailed",
        "...");
      (void) XFreeStringList(files);
      return(MagickFalse);
    }
  j=0;
  for (i=1; i < count; i++)
    if (*files[i] != '-')
      filelist[j++]=files[i];
  filelist[j]=(char *) NULL;
  {
    const XListBrowserRequest
      browse_request = { (const char **) filelist, "Load",
        "Select Image to Load:", filename };

    XListBrowserWidget(display,windows,&windows->widget,&browse_request);
  }
  filelist=(char **) RelinquishMagickMemory(filelist);
  (void) XFreeStringList(files);
  return(MagickTrue);
}

static MagickBooleanType XSelectOpenFile(Display *display,XWindows *windows,
  const MagickBooleanType command,char *filename)
{
  if (command == MagickFalse)
    XFileBrowserWidget(display,windows,"Open",filename);
  else
    {
      if (XSelectCommandLineFile(display,windows,filename) == MagickFalse)
        return(MagickFalse);
    }
  return(MagickTrue);
}

static MagickBooleanType XGrabDelay(Display *display,XWindows *windows,
  const ImageInfo *image_info)
{
  if (LocaleCompare(image_info->magick,"X") == 0)
    {
      char
        seconds[MagickPathExtent];

      /*
        User may want to delay the X server screen grab.
      */
      (void) CopyMagickString(seconds,"0",MagickPathExtent);
      {
        const XDialogRequest
          dialog_request = { "Grab", "Enter any delay in seconds:", seconds };

        (void) XDialogWidget(display,windows,&dialog_request);
      }
      if (*seconds == '\0')
        return(MagickFalse);
      XDelay(display,(size_t) (1000*StringToLong(seconds)));
    }
  return(MagickTrue);
}

static void XRequestImageSize(Display *display,XWindows *windows,
  ImageInfo *image_info,const MagickInfo *magick_info)
{
  if ((magick_info != (const MagickInfo *) NULL) &&
      GetMagickRawSupport(magick_info) == MagickTrue)
    {
      char
        geometry[MagickPathExtent];

      /*
        Request image size from the user.
      */
      (void) CopyMagickString(geometry,"512x512",MagickPathExtent);
      if (image_info->size != (char *) NULL)
        (void) CopyMagickString(geometry,image_info->size,MagickPathExtent);
      {
        const XDialogRequest
          dialog_request = { "Load", "Enter the image geometry:", geometry };

        (void) XDialogWidget(display,windows,&dialog_request);
      }
      (void) CloneString(&image_info->size,geometry);
    }
}

static void XDestroyTextList(char **textlist)
{
  int
    i;

  for (i=0; textlist[i] != (char *) NULL; i++)
    textlist[i]=DestroyString(textlist[i]);
  textlist=(char **) RelinquishMagickMemory(textlist);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X O p e n I m a g e                                                       %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XOpenImage() loads an image from a file.
%
%  The format of the XOpenImage method is:
%
%     Image *XOpenImage(Display *display,XResourceInfo *resource_info,
%       XWindows *windows,const unsigned int command)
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
%    o command: A value other than zero indicates that the file is selected
%      from the command line argument list.
%
*/
static Image *XOpenImage(Display *display,XResourceInfo *resource_info,
  XWindows *windows,const MagickBooleanType command)
{
  const MagickInfo
    *magick_info;

  ExceptionInfo
    *exception;

  Image
    *nexus;

  ImageInfo
    *image_info;

  static char
    filename[MagickPathExtent] = "\0";

  /*
    Request file name from user.
  */
  if (XSelectOpenFile(display,windows,command,filename) == MagickFalse)
    return((Image *) NULL);
  if (*filename == '\0')
    return((Image *) NULL);
  image_info=CloneImageInfo(resource_info->image_info);
  (void) SetImageInfoProgressMonitor(image_info,(MagickProgressMonitor) NULL,
    (void *) NULL);
  (void) CopyMagickString(image_info->filename,filename,MagickPathExtent);
  exception=AcquireExceptionInfo();
  (void) SetImageInfo(image_info,0,exception);
  if (XGrabDelay(display,windows,image_info) == MagickFalse)
    return((Image *) NULL);
  magick_info=GetMagickInfo(image_info->magick,exception);
  XRequestImageSize(display,windows,image_info,magick_info);
  /*
    Load the image.
  */
  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  (void) CopyMagickString(image_info->filename,filename,MagickPathExtent);
  nexus=ReadImage(image_info,exception);
  CatchException(exception);
  XSetCursorState(display,windows,MagickFalse);
  if (nexus != (Image *) NULL)
    {
      const XClientReason
        reason = { windows->im_next_image, CurrentTime };

      XClientMessage(display,windows->image.id,windows->im_protocols,&reason);
    }
  else
    {
      char
        *text,
        **textlist;

      /*
        Unknown image format.
      */
      text=FileToString(filename,~0UL,exception);
      if (text == (char *) NULL)
        return((Image *) NULL);
      textlist=StringToList(text);
      if (textlist != (char **) NULL)
        {
          char
            title[MagickPathExtent];

          const XHelpView
            view = { display, resource_info, windows, MagickTrue };

          (void) FormatLocaleString(title,MagickPathExtent,
            "Unknown format: %s",filename);
          XTextViewWidget(&view,title,(const char **) textlist);
          XDestroyTextList(textlist);
        }
      text=DestroyString(text);
    }
  exception=DestroyExceptionInfo(exception);
  image_info=DestroyImageInfo(image_info);
  return(nexus);
}

static Cursor XSelectPanCursor(Display *display,XWindows *windows)
{
  Cursor
    cursor;

  if ((windows->image.ximage->width > (int) windows->image.width) &&
      (windows->image.ximage->height > (int) windows->image.height))
    cursor=XCreateFontCursor(display,XC_fleur);
  else
    if (windows->image.ximage->width > (int) windows->image.width)
      cursor=XCreateFontCursor(display,XC_sb_h_double_arrow);
    else
      if (windows->image.ximage->height > (int) windows->image.height)
        cursor=XCreateFontCursor(display,XC_sb_v_double_arrow);
      else
        cursor=XCreateFontCursor(display,XC_arrow);
  return(cursor);
}

static void XClampPanOffsetY(RectangleInfo *pan_info,XWindows *windows)
{
  if ((*pan_info).y < 0)
    (*pan_info).y=0;
  else
    if ((int) ((*pan_info).y+windows->image.height) >
        windows->image.ximage->height)
      (*pan_info).y=(ssize_t) (windows->image.ximage->height-(int)
        windows->image.height);
}

static void XClampPanOffset(XWindows *windows,RectangleInfo *pan_info,
  const double x_factor,const double y_factor)
{
  if ((*pan_info).x < (ssize_t) ((*pan_info).width/2))
    (*pan_info).x=0;
  else
    (*pan_info).x=(ssize_t) (x_factor*((*pan_info).x-((int)
      (*pan_info).width/2)));
  if ((*pan_info).x < 0)
    (*pan_info).x=0;
  else
    if ((int) ((*pan_info).x+windows->image.width) >
        windows->image.ximage->width)
      (*pan_info).x=(ssize_t) (windows->image.ximage->width-(int)
        windows->image.width);
  if ((*pan_info).y < (ssize_t) ((*pan_info).height/2))
    (*pan_info).y=0;
  else
    (*pan_info).y=(ssize_t) (y_factor*((*pan_info).y-((int)
      (*pan_info).height/2)));
  XClampPanOffsetY(pan_info,windows);
}

static void XDisplayPanOffset(Display *display,XWindows *windows,
  const RectangleInfo pan_info)
{
  char
    text[MagickPathExtent];

  if ((windows->image.x != (int) pan_info.x) ||
      (windows->image.y != (int) pan_info.y))
    {
      /*
        Display image pan offset.
      */
      windows->image.x=(int) pan_info.x;
      windows->image.y=(int) pan_info.y;
      (void) FormatLocaleString(text,MagickPathExtent," %ux%u%+d%+d ",
        windows->image.width,windows->image.height,windows->image.x,
        windows->image.y);
      XInfoWidget(display,windows,text);
      /*
        Refresh Image window.
      */
      XDrawPanRectangle(display,windows);
      XRefreshWindow(display,&windows->image,(XEvent *) NULL);
    }
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X P a n I m a g e                                                         %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XPanImage() pans the image until the mouse button is released.
%
%  The format of the XPanImage method is:
%
%      void XPanImage(Display *display,XWindows *windows,XEvent *event,
%        ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o display: Specifies a connection to an X server;  returned from
%      XOpenDisplay.
%
%    o windows: Specifies a pointer to a XWindows structure.
%
%    o event: Specifies a pointer to a XEvent structure.  If it is NULL,
%      the entire image is refreshed.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static void XTrackPanPointer(XWindows *windows,XEvent *event,Display *display,
  ExceptionInfo *exception)
{
  double
    x_factor,
    y_factor;

  RectangleInfo
    pan_info;

  size_t
    state;

  x_factor=(double) windows->image.ximage->width/windows->pan.width;
  y_factor=(double) windows->image.ximage->height/windows->pan.height;
  pan_info.width=windows->pan.width*windows->image.width/
    (unsigned int) windows->image.ximage->width;
  pan_info.height=windows->pan.height*windows->image.height/
    (unsigned int) windows->image.ximage->height;
  pan_info.x=0;
  pan_info.y=0;
  state=UpdateConfigurationState;
  do
  {
    switch (event->type)
    {
      case ButtonPress:
      {
        /*
          User choose an initial pan location.
        */
        pan_info.x=(ssize_t) event->xbutton.x;
        pan_info.y=(ssize_t) event->xbutton.y;
        state|=UpdateConfigurationState;
        break;
      }
      case ButtonRelease:
      {
        /*
          User has finished panning the image.
        */
        pan_info.x=(ssize_t) event->xbutton.x;
        pan_info.y=(ssize_t) event->xbutton.y;
        state|=UpdateConfigurationState | ExitState;
        break;
      }
      case MotionNotify:
      {
        pan_info.x=(ssize_t) event->xmotion.x;
        pan_info.y=(ssize_t) event->xmotion.y;
        state|=UpdateConfigurationState;
      }
      default:
        break;
    }
    if ((state & UpdateConfigurationState) != 0)
      {
        /*
          Check boundary conditions.
        */
        XClampPanOffset(windows,&pan_info,x_factor,y_factor);
        XDisplayPanOffset(display,windows,pan_info);
        state&=(unsigned int) (~UpdateConfigurationState);
      }
    /*
      Wait for next event.
    */
    if ((state & ExitState) == 0)
      XScreenEvent(display,windows,event,exception);
  } while ((state & ExitState) == 0);
}

static void XRestorePanCursor(Display *display,XWindows *windows,Cursor cursor)
{
  (void) XCheckDefineCursor(display,windows->pan.id,windows->pan.cursor);
  (void) XFreeCursor(display,cursor);
  (void) XWithdrawWindow(display,windows->info.id,windows->info.screen);
}

static void XPanImage(Display *display,XWindows *windows,XEvent *event,
  ExceptionInfo *exception)
{
  Cursor
    cursor;

  /*
    Define cursor.
  */
  cursor=XSelectPanCursor(display,windows);
  (void) XCheckDefineCursor(display,windows->pan.id,cursor);
  /*
    Pan image as pointer moves until the mouse button is released.
  */
  XTrackPanPointer(windows,event,display,exception);
  /*
    Restore cursor.
  */
  XRestorePanCursor(display,windows,cursor);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X P a s t e I m a g e                                                     %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XPasteImage() pastes an image previously saved with XCropImage in the X
%  window image at a location the user chooses with the pointer.
%
%  The format of the XPasteImage method is:
%
%      MagickBooleanType XPasteImage(Display *display,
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
static CompositeOperator XSelectPasteOperator(const ComposeMenuInfo *menu_info,
  const char *const *PasteMenu,CompositeOperator compose)
{
  Display
    *const display = menu_info->display;

  XWindows
    *const windows = menu_info->windows;

  const int
    id = menu_info->id;

  char
    command[MagickPathExtent],
    **operators;

  int
    entry;

  /*
    Select a command from the pop-up menu.
  */
  operators=GetCommandOptions(MagickComposeOptions);
  if (operators == (char **) NULL)
    return(compose);
  {
    const XMenuRequest
      menu_request = { PasteMenu[id], (const char **) operators, command };

    entry=XMenuWidget(display,windows,&menu_request);
  }
  if (entry >= 0)
    compose=(CompositeOperator) ParseCommandOption(
      MagickComposeOptions,MagickFalse,operators[entry]);
  operators=DestroyStringList(operators);
  return(compose);
}

typedef struct _PasteCommandInput
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  const char
    *const *PasteMenu;

  const ModeType
    *PasteCommands;

  Image
    *image;

  ExceptionInfo
    *exception;
} PasteCommandInput;

static void XShowPasteHelp(Display *display,XResourceInfo *resource_info,
  XWindows *windows)
{
  const XHelpView view = { display, resource_info, windows,
    MagickFalse };

  XTextViewHelp(&view,"Help Viewer - Image Composite",ImagePasteHelp);
}

static MagickBooleanType XPasteCommand(const PasteCommandInput *input,
  XEvent *event,CompositeOperator *compose,size_t *state)
{
  Display
    *const display = input->display;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  const char
    *const *const PasteMenu = input->PasteMenu;

  const ModeType
    *const PasteCommands = input->PasteCommands;

  int
    id;

  if ((*event).xany.window == windows->command.id)
    {
      /*
        Select a command from the Command widget.
      */
      id=XCommandWidget(display,windows,PasteMenu,event);
      if (id < 0)
        return(MagickTrue);
      switch (PasteCommands[id])
      {
        case PasteOperatorsCommand:
        {
          ComposeMenuInfo
            menu_info;

          menu_info.display=display;
          menu_info.windows=windows;
          menu_info.id=id;
          (*compose)=XSelectPasteOperator(&menu_info,PasteMenu,(*compose));
          break;
        }
        case PasteHelpCommand:
        {
          XShowPasteHelp(display,resource_info,windows);
          break;
        }
        case PasteDismissCommand:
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
      return(MagickTrue);
    }
  return(MagickFalse);
}

typedef struct _PasteFinishInput
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  Image
    *image;

  ExceptionInfo
    *exception;

  Cursor
    cursor;

  size_t
    state;

  Image
    *paste_image;

  RectangleInfo
    paste_info;

  CompositeOperator
    compose;
} PasteFinishInput;

static MagickBooleanType XPasteFinish(const PasteFinishInput *input)
{
  Display
    *const display = input->display;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  Image
    *const image = input->image;

  ExceptionInfo
    *const exception = input->exception;

  const Cursor
    cursor = input->cursor;

  const size_t
    state = input->state;

  const CompositeOperator
    compose = input->compose;

  Image
    *paste_image = input->paste_image;

  RectangleInfo
    paste_info = input->paste_info;

  double
    scale_factor;

  int
    x,
    y;

  unsigned int
    height,
    width;

  const XImageColormapTarget
    cmap_target = { display, resource_info, windows };

  (void) XSelectInput(display,windows->image.id,
    windows->image.attributes.event_mask);
  (void) XSetFunction(display,windows->image.highlight_context,GXcopy);
  XSetCursorState(display,windows,MagickFalse);
  (void) XFreeCursor(display,cursor);
  if ((state & EscapeState) != 0)
    return(MagickTrue);
  /*
    Image pasting is relative to image configuration.
  */
  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  width=(unsigned int) image->columns;
  height=(unsigned int) image->rows;
  x=0;
  y=0;
  if (windows->image.crop_geometry != (char *) NULL)
    (void) XParseGeometry(windows->image.crop_geometry,&x,&y,&width,&height);
  scale_factor=(double) width/windows->image.ximage->width;
  paste_info.x+=x;
  paste_info.x=(ssize_t) (scale_factor*paste_info.x+0.5);
  paste_info.width=(unsigned int) (scale_factor*paste_info.width+0.5);
  scale_factor=(double) height/windows->image.ximage->height;
  paste_info.y+=y;
  paste_info.y=(ssize_t) (scale_factor*paste_info.y*scale_factor+0.5);
  paste_info.height=(unsigned int) (scale_factor*paste_info.height+0.5);
  /*
    Paste image with X Image window.
  */
  (void) CompositeImage(image,paste_image,compose,MagickTrue,paste_info.x,
    paste_info.y,exception);
  paste_image=DestroyImage(paste_image);
  XSetCursorState(display,windows,MagickFalse);
  /*
    Update image colormap.
  */
  XConfigureImageColormap(&cmap_target,image,exception);
  (void) XConfigureImage(&cmap_target,image,exception);
  return(MagickTrue);
}

typedef struct _PasteTargets
{
  Image
    **paste_image;

  size_t
    *state;

  RectangleInfo
    *paste_info;

  CompositeOperator
    *compose;
} PasteTargets;

static void XPasteKeyPress(const PasteCommandInput *input,XEvent *event,
  const PasteTargets *targets)
{
  Display
    *const display = input->display;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  Image
    **const paste_image = targets->paste_image;

  size_t
    *const state = targets->state;

  char
    command[MagickPathExtent];

  KeySym
    key_symbol;

  int
    length;

  if ((*event).xkey.window != windows->image.id)
    return;
  /*
    Respond to a user key press.
  */
  length=XLookupString((XKeyEvent *) &(*event).xkey,command,(int)
    sizeof(command),&key_symbol,(XComposeStatus *) NULL);
  *(command+length)='\0';
  if (resource_info->debug != MagickFalse)
    (void) LogMagickEvent(X11Event,GetMagickModule(),
      "Key press: 0x%lx (%s)",(long) key_symbol,command);
  switch ((int) key_symbol)
  {
    case XK_Escape:
    case XK_F20:
    {
      /*
        Prematurely exit.
      */
      (*paste_image)=DestroyImage((*paste_image));
      (*state)|=EscapeState;
      (*state)|=ExitState;
      break;
    }
    case XK_F1:
    case XK_Help:
    {
      (void) XSetFunction(display,windows->image.highlight_context,
        GXcopy);
      {
        const XHelpView view = { display, resource_info, windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Image Composite",ImagePasteHelp);
      }
      (void) XSetFunction(display,windows->image.highlight_context,
        GXinvert);
      break;
    }
    default:
    {
      (void) XBell(display,0);
      break;
    }
  }
}

static void XPastePress(const PasteCommandInput *input,const XEvent *event,
  const Cursor cursor,const PasteTargets *targets)
{
  Display
    *const display = input->display;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  Image
    *const image = input->image;

  Image
    **const paste_image = targets->paste_image;

  RectangleInfo
    *const paste_info = targets->paste_info;

  double
    scale_factor;

  int
    x,
    y;

  unsigned int
    height,
    width;

  if (resource_info->debug != MagickFalse)
    (void) LogMagickEvent(X11Event,GetMagickModule(),
      "Button Press: 0x%lx %u +%d+%d",(*event).xbutton.window,
      (*event).xbutton.button,(*event).xbutton.x,(*event).xbutton.y);
  if ((*event).xbutton.button != Button1)
    return;
  if ((*event).xbutton.window != windows->image.id)
    return;
  /*
    Paste rectangle is relative to image configuration.
  */
  width=(unsigned int) image->columns;
  height=(unsigned int) image->rows;
  x=0;
  y=0;
  if (windows->image.crop_geometry != (char *) NULL)
    (void) XParseGeometry(windows->image.crop_geometry,&x,&y,
      &width,&height);
  scale_factor=(double) windows->image.ximage->width/width;
  (*paste_info).width=(unsigned int) (scale_factor*(*paste_image)->columns+
    0.5);
  scale_factor=(double) windows->image.ximage->height/height;
  (*paste_info).height=(unsigned int) (scale_factor*(*paste_image)->rows+
    0.5);
  (void) XCheckDefineCursor(display,windows->image.id,cursor);
  (*paste_info).x=(ssize_t) windows->image.x+(*event).xbutton.x;
  (*paste_info).y=(ssize_t) windows->image.y+(*event).xbutton.y;
}

static void XPasteRelease(const PasteCommandInput *input,const XEvent *event,
  const PasteTargets *targets)
{
  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  RectangleInfo
    *const paste_info = targets->paste_info;

  size_t
    *const state = targets->state;

  if (resource_info->debug != MagickFalse)
    (void) LogMagickEvent(X11Event,GetMagickModule(),
      "Button Release: 0x%lx %u +%d+%d",(*event).xbutton.window,
      (*event).xbutton.button,(*event).xbutton.x,(*event).xbutton.y);
  if ((*event).xbutton.button != Button1)
    return;
  if ((*event).xbutton.window != windows->image.id)
    return;
  if (((*paste_info).width != 0) && ((*paste_info).height != 0))
    {
      /*
        User has selected the location of the paste image.
      */
      (*paste_info).x=(ssize_t) windows->image.x+(*event).xbutton.x;
      (*paste_info).y=(ssize_t) windows->image.y+(*event).xbutton.y;
      (*state)|=ExitState;
    }
}

static void XPasteEvent(const PasteCommandInput *input,XEvent *event,
  const Cursor cursor,const PasteTargets *targets)
{
  Display
    *const display = input->display;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  RectangleInfo
    *const paste_info = targets->paste_info;

  int
    x,
    y;

  switch ((*event).type)
  {
    case ButtonPress:
    {
      XPastePress(input,event,cursor,targets);
      break;
    }
    case ButtonRelease:
    {
      XPasteRelease(input,event,targets);
      break;
    }
    case Expose:
      break;
    case KeyPress:
    {
      XPasteKeyPress(input,event,targets);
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
      (*paste_info).x=(ssize_t) windows->image.x+x;
      (*paste_info).y=(ssize_t) windows->image.y+y;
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

static void XPasteStep(const PasteCommandInput *input,const Cursor cursor,
  const PasteTargets *targets)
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
    *const paste_info = targets->paste_info;

  size_t
    *const state = targets->state;

  char
    text[MagickPathExtent];

  RectangleInfo
    highlight_info;

  XEvent
    event;

  if (windows->info.mapped != MagickFalse)
    {
      /*
        Display pointer position.
      */
      (void) FormatLocaleString(text,MagickPathExtent," %+ld%+ld ",
        (long) (*paste_info).x,(long) (*paste_info).y);
      XInfoWidget(display,windows,text);
    }
  highlight_info=(*paste_info);
  highlight_info.x=(*paste_info).x-windows->image.x;
  highlight_info.y=(*paste_info).y-windows->image.y;
  XHighlightRectangle(display,windows->image.id,
    windows->image.highlight_context,&highlight_info);
  /*
    Wait for next event.
  */
  XScreenEvent(display,windows,&event,exception);
  XHighlightRectangle(display,windows->image.id,
    windows->image.highlight_context,&highlight_info);
  if (XPasteCommand(input,&event,compose,state) != MagickFalse)
    return;
  XPasteEvent(input,&event,cursor,targets);
}

static const ModeType
  PasteCommandTable[] =
  {
    PasteOperatorsCommand,
    PasteHelpCommand,
    PasteDismissCommand
  };

static void XMapPasteCommand(Display *display,XWindows *windows,
  const char *const *PasteMenu)
{
  (void) CloneString(&windows->command.name,"Paste");
  windows->command.data=1;
  (void) XCommandWidget(display,windows,PasteMenu,(XEvent *) NULL);
  (void) XMapRaised(display,windows->command.id);
  {
    const XClientReason
      reason = { windows->im_update_widget, CurrentTime };

    XClientMessage(display,windows->image.id,windows->im_protocols,&reason);
  }
}

static MagickBooleanType XPasteImage(const XImageColormapTarget *target,
  Image *image,ExceptionInfo *exception)
{
  Display
    *const display = target->display;

  XResourceInfo
    *const resource_info = target->resource_info;

  XWindows
    *const windows = target->windows;

  const char
    *const PasteMenu[] =
    {
      "Operator",
      "Help",
      "Dismiss",
      (char *) NULL
    };

  static CompositeOperator
    compose = CopyCompositeOp;

  Cursor
    cursor;

  Image
    *paste_image;

  int
    x,
    y;

  RectangleInfo
    paste_info;

  size_t
    state;

  const PasteTargets
    paste_targets = { &paste_image, &state, &paste_info, &compose };

  const PasteCommandInput
    command_input = { display, resource_info, windows, PasteMenu,
      PasteCommandTable, image, exception };

  /*
    Copy image.
  */
  if (resource_info->copy_image == (Image *) NULL)
    return(MagickFalse);
  paste_image=CloneImage(resource_info->copy_image,0,0,MagickTrue,exception);
  if (paste_image == (Image *) NULL)
    return(MagickFalse);
  /*
    Map Command widget.
  */
  XMapPasteCommand(display,windows,PasteMenu);
  /*
    Track pointer until button 1 is pressed.
  */
  XSetCursorState(display,windows,MagickFalse);
  XQueryPosition(display,windows->image.id,&x,&y);
  (void) XSelectInput(display,windows->image.id,
    windows->image.attributes.event_mask | PointerMotionMask);
  paste_info.x=(ssize_t) windows->image.x+x;
  paste_info.y=(ssize_t) windows->image.y+y;
  paste_info.width=0;
  paste_info.height=0;
  cursor=XCreateFontCursor(display,XC_ul_angle);
  (void) XSetFunction(display,windows->image.highlight_context,GXinvert);
  state=DefaultState;
  do
  {
    XPasteStep(&command_input,cursor,&paste_targets);
  } while ((state & ExitState) == 0);
  {
    const PasteFinishInput
      finish = { display, resource_info, windows, image, exception, cursor,
        state, paste_image, paste_info, compose };

    return(XPasteFinish(&finish));
  }
}

static MagickStatusType XWritePrintImage(ImageInfo *image_info,
  Image *print_image,ExceptionInfo *exception)
{
  char
    filename[MagickPathExtent];

  MagickStatusType
    status;

  (void) AcquireUniqueFilename(filename);
  (void) FormatLocaleString(print_image->filename,MagickPathExtent,"print:%s",
    filename);
  status=WriteImage(image_info,print_image,exception);
  (void) RelinquishUniqueFileResource(filename);
  return(status);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X P r i n t I m a g e                                                     %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XPrintImage() prints an image to a Postscript printer.
%
%  The format of the XPrintImage method is:
%
%      MagickBooleanType XPrintImage(Display *display,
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
*/
static MagickBooleanType XPrintImage(const XImageColormapTarget *target,
  Image *image,ExceptionInfo *exception)
{
  Display
    *const display = target->display;

  XResourceInfo
    *const resource_info = target->resource_info;

  XWindows
    *const windows = target->windows;

  char
    geometry[MagickPathExtent];

  const char
    *const PageSizes[] =
    {
      "Letter",
      "Tabloid",
      "Ledger",
      "Legal",
      "Statement",
      "Executive",
      "A3",
      "A4",
      "A5",
      "B4",
      "B5",
      "Folio",
      "Quarto",
      "10x14",
      (char *) NULL
    };

  Image
    *print_image;

  ImageInfo
    *image_info;

  MagickStatusType
    status;

  /*
    Request Postscript page geometry from user.
  */
  image_info=CloneImageInfo(resource_info->image_info);
  (void) FormatLocaleString(geometry,MagickPathExtent,"Letter");
  if (image_info->page != (char *) NULL)
    (void) CopyMagickString(geometry,image_info->page,MagickPathExtent);
  {
    const XListBrowserRequest
      browse_request = { PageSizes, "Select",
        "Select Postscript Page Geometry:", geometry };

    XListBrowserWidget(display,windows,&windows->widget,&browse_request);
  }
  if (*geometry == '\0')
    return(MagickTrue);
  image_info->page=GetPageGeometry(geometry);
  /*
    Apply image transforms.
  */
  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  print_image=CloneImage(image,0,0,MagickTrue,exception);
  if (print_image == (Image *) NULL)
    return(MagickFalse);
  (void) FormatLocaleString(geometry,MagickPathExtent,"%dx%d!",
    windows->image.ximage->width,windows->image.ximage->height);
  (void) TransformImage(&print_image,windows->image.crop_geometry,geometry,
    exception);
  /*
    Print image.
  */
  status=XWritePrintImage(image_info,print_image,exception);
  print_image=DestroyImage(print_image);
  image_info=DestroyImageInfo(image_info);
  XSetCursorState(display,windows,MagickFalse);
  return((MagickBooleanType) (status != 0));
}

#endif
