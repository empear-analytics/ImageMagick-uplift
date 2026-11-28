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

  MagickCore private methods of display-image.c: the annotate, background and
  chop commands and the colour replacement helpers, from IsSelectionUnusable
  to XReplaceImageColor; included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_CHOP_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_CHOP_PRIVATE_H

static inline MagickBooleanType IsSelectionUnusable(const int status,
  const Atom type,const int format,const unsigned long length)
{
  return((MagickBooleanType) ((status != Success) || (type != XA_STRING) ||
    (format == 32) || (length == 0)));
}

typedef struct _AnnotateTargets
{
  XAnnotateInfo
    **annotate_info;

  char
    **p;

  int
    *x,
    *y;

  XEvent
    *text_event;

  size_t
    *state;

  XEvent
    *event;

  Cursor
    *cursor;
} AnnotateTargets;

static void XGoToPreviousTextLine(const AnnotateTargets *targets)
{
  XAnnotateInfo
    **const annotate_info = targets->annotate_info;

  char
    **const p = targets->p;

  int
    *const x = targets->x,
    *const y = targets->y;

  /*
    Go to end of the previous line of text.
  */
  (*annotate_info)=(*annotate_info)->previous;
  (*p)=(*annotate_info)->text;
  (*x)=(*annotate_info)->x+(int) (*annotate_info)->width;
  (*y)=(*annotate_info)->y;
  if ((*annotate_info)->width != 0)
    (*p)+=(ptrdiff_t) strlen((*annotate_info)->text);
}

typedef struct _AnnotateMenuInput
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  const char
    *const *AnnotateMenu;

  int
    id;

  char
    *command;
} AnnotateMenuInput;

typedef struct _AnnotateFontTargets
{
  unsigned int
    *font_id;
} AnnotateFontTargets;

static void XSelectAnnotateFont(const AnnotateMenuInput *menu,
  const AnnotateFontTargets *targets)
{
  Display
    *const display = menu->display;

  XResourceInfo
    *const resource_info = menu->resource_info;

  XWindows
    *const windows = menu->windows;

  const char
    *const *const AnnotateMenu = menu->AnnotateMenu;

  const int
    id = menu->id;

  char
    *const command = menu->command;

  unsigned int
    *const font_id = targets->font_id;

  const char
    *FontMenu[MaxNumberFonts];

  int
    font_number;

  ssize_t
    i;

  XFontStruct
    *font_info;

  /*
    Initialize menu selections.
  */
  for (i=0; i < MaxNumberFonts; i++)
    FontMenu[i]=resource_info->font_name[i];
  FontMenu[MaxNumberFonts-2]="Browser...";
  FontMenu[MaxNumberFonts-1]=(const char *) NULL;
  /*
    Select a font name from the pop-up menu.
  */
  {
    const XMenuRequest
      menu_request = { AnnotateMenu[id], (const char **) FontMenu, command };

    font_number=XMenuWidget(display,windows,&menu_request);
  }
  if (font_number < 0)
    return;
  if (font_number == (MaxNumberFonts-2))
    {
      static char
        font_name[MagickPathExtent] = "fixed";

      /*
        Select a font name from a browser.
      */
      resource_info->font_name[font_number]=font_name;
      XFontBrowserWidget(display,windows,"Select",font_name);
      if (*font_name == '\0')
        return;
    }
  /*
    Initialize font info.
  */
  font_info=XLoadQueryFont(display,resource_info->font_name[
    font_number]);
  if (font_info == (XFontStruct *) NULL)
    {
      XNoticeWidget(display,windows,"Unable to load font:",
        resource_info->font_name[font_number]);
      return;
    }
  (*font_id)=(unsigned int) font_number;
  (void) XFreeFont(display,font_info);
}

typedef struct _AnnotateFontColorTargets
{
  MagickBooleanType
    *transparent_pen;

  XColor
    *color;

  unsigned int
    *pen_id;
} AnnotateFontColorTargets;

static void XSelectAnnotateFontColor(const AnnotateMenuInput *menu,
  const AnnotateFontColorTargets *targets)
{
  Display
    *const display = menu->display;

  XResourceInfo
    *const resource_info = menu->resource_info;

  XWindows
    *const windows = menu->windows;

  const char
    *const *const AnnotateMenu = menu->AnnotateMenu;

  const int
    id = menu->id;

  char
    *const command = menu->command;

  MagickBooleanType
    *const transparent_pen = targets->transparent_pen;

  XColor
    *const color = targets->color;

  unsigned int
    *const pen_id = targets->pen_id;

  const char
    *ColorMenu[MaxNumberPens+1];

  int
    pen_number;

  ssize_t
    i;

  /*
    Initialize menu selections.
  */
  for (i=0; i < (int) (MaxNumberPens-2); i++)
    ColorMenu[i]=resource_info->pen_colors[i];
  ColorMenu[MaxNumberPens-2]="transparent";
  ColorMenu[MaxNumberPens-1]="Browser...";
  ColorMenu[MaxNumberPens]=(const char *) NULL;
  /*
    Select a pen color from the pop-up menu.
  */
  {
    const XMenuRequest
      menu_request = { AnnotateMenu[id], (const char **) ColorMenu, command };

    pen_number=XMenuWidget(display,windows,&menu_request);
  }
  if (pen_number < 0)
    return;
  (*transparent_pen)=(MagickBooleanType) (pen_number == (MaxNumberPens-2));
  if ((*transparent_pen) != MagickFalse)
    return;
  if (pen_number == (MaxNumberPens-1))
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
    Set pen color.
  */
  (void) XParseColor(display,windows->map_info->colormap,
    resource_info->pen_colors[pen_number],color);
  {
    const XBestPixelTarget
      pixel_target = { display, windows->map_info->colormap };

    XBestPixel(&pixel_target,(XColor *) NULL,(unsigned int) MaxColors,color);
  }
  windows->pixel_info->pen_colors[pen_number]=(*color);
  (*pen_id)=(unsigned int) pen_number;
}

typedef struct _AnnotateBoxColorTargets
{
  MagickBooleanType
    *transparent_box;

  XColor
    *color;

  unsigned int
    *box_id;
} AnnotateBoxColorTargets;

static void XSelectAnnotateBoxColor(const AnnotateMenuInput *menu,
  const AnnotateBoxColorTargets *targets)
{
  Display
    *const display = menu->display;

  XResourceInfo
    *const resource_info = menu->resource_info;

  XWindows
    *const windows = menu->windows;

  const char
    *const *const AnnotateMenu = menu->AnnotateMenu;

  const int
    id = menu->id;

  char
    *const command = menu->command;

  MagickBooleanType
    *const transparent_box = targets->transparent_box;

  XColor
    *const color = targets->color;

  unsigned int
    *const box_id = targets->box_id;

  const char
    *ColorMenu[MaxNumberPens+1];

  int
    pen_number;

  ssize_t
    i;

  /*
    Initialize menu selections.
  */
  for (i=0; i < (int) (MaxNumberPens-2); i++)
    ColorMenu[i]=resource_info->pen_colors[i];
  ColorMenu[MaxNumberPens-2]="transparent";
  ColorMenu[MaxNumberPens-1]="Browser...";
  ColorMenu[MaxNumberPens]=(const char *) NULL;
  /*
    Select a pen color from the pop-up menu.
  */
  {
    const XMenuRequest
      menu_request = { AnnotateMenu[id], (const char **) ColorMenu, command };

    pen_number=XMenuWidget(display,windows,&menu_request);
  }
  if (pen_number < 0)
    return;
  (*transparent_box)=(MagickBooleanType) (pen_number == (MaxNumberPens-2));
  if ((*transparent_box) != MagickFalse)
    return;
  if (pen_number == (MaxNumberPens-1))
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
    Set pen color.
  */
  (void) XParseColor(display,windows->map_info->colormap,
    resource_info->pen_colors[pen_number],color);
  {
    const XBestPixelTarget
      pixel_target = { display, windows->map_info->colormap };

    XBestPixel(&pixel_target,(XColor *) NULL,(unsigned int) MaxColors,color);
  }
  windows->pixel_info->pen_colors[pen_number]=(*color);
  (*box_id)=(unsigned int) pen_number;
}

typedef struct _AnnotateRotateTargets
{
  double
    *degrees;
} AnnotateRotateTargets;

static void XSelectAnnotateRotation(const AnnotateMenuInput *menu,
  const AnnotateRotateTargets *targets)
{
  Display
    *const display = menu->display;

  XWindows
    *const windows = menu->windows;

  const char
    *const *const AnnotateMenu = menu->AnnotateMenu;

  const int
    id = menu->id;

  char
    *const command = menu->command;

  double
    *const degrees = targets->degrees;

  int
    entry;

  const char
    *const RotateMenu[] =
    {
      "-90",
      "-45",
      "-30",
      "0",
      "30",
      "45",
      "90",
      "180",
      "Dialog...",
      (char *) NULL,
    };

  static char
    angle[MagickPathExtent] = "30.0";

  /*
    Select a command from the pop-up menu.
  */
  {
    const XMenuRequest
      menu_request = { AnnotateMenu[id], RotateMenu, command };

    entry=XMenuWidget(display,windows,&menu_request);
  }
  if (entry < 0)
    return;
  if (entry != 8)
    {
      (*degrees)=StringToDouble(RotateMenu[entry],(char **) NULL);
      return;
    }
  {
    const XDialogRequest
      dialog_request = { "OK", "Enter rotation angle:", angle };

    (void) XDialogWidget(display,windows,&dialog_request);
  }
  if (*angle == '\0')
    return;
  (*degrees)=StringToDouble(angle,(char **) NULL);
}

static void XRedrawTextLines(Display *display,XWindows *windows,
  XAnnotateInfo *annotate_info,GC annotate_context)
{
  XAnnotateInfo
    *text_info;

  text_info=annotate_info;
  while (text_info != (XAnnotateInfo *) NULL)
  {
    if (annotate_info->stencil == ForegroundStencil)
      (void) XDrawString(display,windows->image.id,annotate_context,
        text_info->x,text_info->y,text_info->text,
        (int) strlen(text_info->text));
    else
      (void) XDrawImageString(display,windows->image.id,
        annotate_context,text_info->x,text_info->y,text_info->text,
        (int) strlen(text_info->text));
    text_info=text_info->previous;
  }
}

static void XEraseTextCharacter(Display *display,XWindows *windows,
  XFontStruct *font_info,const AnnotateTargets *targets)
{
  XAnnotateInfo
    **const annotate_info = targets->annotate_info;

  char
    **const p = targets->p;

  int
    *const x = targets->x,
    *const y = targets->y;

  XEvent
    *const text_event = targets->text_event;

  /*
    Erase one character.
  */
  if ((*p) == (*annotate_info)->text)
    {
      if ((*annotate_info)->previous == (XAnnotateInfo *) NULL)
        return;
      else
        {
          XGoToPreviousTextLine(targets);
          return;
        }
    }
  (*p)--;
  (*x)-=XTextWidth(font_info,(*p),1);
  (*text_event).xexpose.x=(*x);
  (*text_event).xexpose.y=(*y)-font_info->max_bounds.ascent;
  XRefreshWindow(display,&windows->image,text_event);
}

static void XEraseTextLine(Display *display,XWindows *windows,
  XFontStruct *font_info,const AnnotateTargets *targets)
{
  XAnnotateInfo
    **const annotate_info = targets->annotate_info;

  char
    **const p = targets->p;

  int
    *const x = targets->x;

  XEvent
    *const text_event = targets->text_event;

  /*
    Erase the entire line of text.
  */
  while ((*p) != (*annotate_info)->text)
  {
    (*p)--;
    (*x)-=XTextWidth(font_info,(*p),1);
    (*text_event).xexpose.x=(*x);
    XRefreshWindow(display,&windows->image,text_event);
  }
}

static MagickBooleanType XAdvanceTextLine(XWindows *windows,
  XFontStruct *font_info,const AnnotateTargets *targets)
{
  XAnnotateInfo
    **const annotate_info = targets->annotate_info;

  char
    **const p = targets->p;

  int
    *const x = targets->x,
    *const y = targets->y;

  /*
    Advance to the next line of text.
  */
  *(*p)='\0';
  (*annotate_info)->width=(unsigned int) XTextWidth(font_info,
    (*annotate_info)->text,(int) strlen((*annotate_info)->text));
  if ((*annotate_info)->next != (XAnnotateInfo *) NULL)
    {
      /*
        Line of text already exists.
      */
      (*annotate_info)=(*annotate_info)->next;
      (*x)=(*annotate_info)->x;
      (*y)=(*annotate_info)->y;
      (*p)=(*annotate_info)->text;
      return(MagickTrue);
    }
  (*annotate_info)->next=(XAnnotateInfo *) AcquireQuantumMemory(1,
    sizeof(*(*annotate_info)->next));
  if ((*annotate_info)->next == (XAnnotateInfo *) NULL)
    return(MagickFalse);
  *(*annotate_info)->next=(*(*annotate_info));
  (*annotate_info)->next->previous=(*annotate_info);
  (*annotate_info)=(*annotate_info)->next;
  (*annotate_info)->text=(char *) AcquireQuantumMemory((size_t) (
   (ssize_t)  windows->image.width/MagickMax((ssize_t)
   font_info->min_bounds.width,1)+2L),sizeof(*(*annotate_info)->text));
  if ((*annotate_info)->text == (char *) NULL)
    return(MagickFalse);
  (*annotate_info)->y+=(ssize_t) (*annotate_info)->height;
  if ((*annotate_info)->y > (int) windows->image.height)
    (*annotate_info)->y=(int) (*annotate_info)->height;
  (*annotate_info)->next=(XAnnotateInfo *) NULL;
  (*x)=(*annotate_info)->x;
  (*y)=(*annotate_info)->y;
  (*p)=(*annotate_info)->text;
  return(MagickTrue);
}

typedef struct _AnnotateTextInput
{
  Display
    *display;

  XWindows
    *windows;

  GC
    annotate_context;

  XFontStruct
    *font_info;

  char
    *command;

  size_t
    state;
} AnnotateTextInput;

static MagickBooleanType XInsertTextCharacter(
  const AnnotateTextInput *text_input,const AnnotateTargets *targets)
{
  Display
    *const display = text_input->display;

  XWindows
    *const windows = text_input->windows;

  const GC
    annotate_context = text_input->annotate_context;

  XFontStruct
    *const font_info = text_input->font_info;

  char
    *const command = text_input->command;

  const size_t
    state = text_input->state;

  XAnnotateInfo
    **const annotate_info = targets->annotate_info;

  char
    **const p = targets->p;

  int
    *const x = targets->x,
    *const y = targets->y;

  /*
    Draw a single character on the Image window.
  */
  if ((state & ModifierState) != 0)
    return(MagickTrue);
  if (*command == '\0')
    return(MagickTrue);
  *(*p)=(*command);
  if ((*annotate_info)->stencil == ForegroundStencil)
    (void) XDrawString(display,windows->image.id,annotate_context,
      (*x),(*y),(*p),1);
  else
    (void) XDrawImageString(display,windows->image.id,
      annotate_context,(*x),(*y),(*p),1);
  (*x)+=XTextWidth(font_info,(*p),1);
  (*p)++;
  if (((*x)+font_info->max_bounds.width) < (int) windows->image.width)
    return(MagickTrue);
  if (XAdvanceTextLine(windows,font_info,targets) == MagickFalse)
    return(MagickFalse);
  return(MagickTrue);
}

static KeySym XModifyKeySymbol(const size_t state,KeySym key_symbol)
{
  if ((state & ModifierState) != 0)
    switch ((int) key_symbol)
    {
      case XK_u:
      case XK_U:
      {
        key_symbol=DeleteCommand;
        break;
      }
      default:
        break;
    }
  return(key_symbol);
}

static MagickBooleanType XTypeTextKey(const AnnotateTextInput *text_input,
  const AnnotateTargets *targets,const KeySym key_symbol)
{
  XWindows
    *const windows = text_input->windows;

  XFontStruct
    *const font_info = text_input->font_info;

  switch ((int) key_symbol)
  {
    default:
    {
      if (XInsertTextCharacter(text_input,targets) == MagickFalse)
        return(MagickFalse);
      break;
    }
    case XK_Return:
    case XK_KP_Enter:
    {
      if (XAdvanceTextLine(windows,font_info,targets) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
}

static MagickBooleanType XAnnotateKeyPress(
  const AnnotateTextInput *text_input,const AnnotateTargets *targets,
  KeySym key_symbol)
{
  Display
    *const display = text_input->display;

  XWindows
    *const windows = text_input->windows;

  XFontStruct
    *const font_info = text_input->font_info;

  XAnnotateInfo
    **const annotate_info = targets->annotate_info;

  XEvent
    *const text_event = targets->text_event;

  size_t
    *const state = targets->state;

  switch ((int) key_symbol)
  {
    case XK_BackSpace:
    {
      XEraseTextCharacter(display,windows,font_info,targets);
      break;
    }
    case XK_bracketleft:
    {
      key_symbol=XK_Escape;
      break;
    }
    case DeleteCommand:
    {
      XEraseTextLine(display,windows,font_info,targets);
      break;
    }
    case XK_Escape:
    case XK_F20:
    {
      /*
        Finished annotating.
      */
      (*annotate_info)->width=(unsigned int) XTextWidth(font_info,
        (*annotate_info)->text,(int) strlen((*annotate_info)->text));
      XRefreshWindow(display,&windows->image,text_event);
      (*state)|=ExitState;
      break;
    }
    default:
    {
      if (XTypeTextKey(text_input,targets,key_symbol) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
}

static MagickBooleanType XPasteSelectionCharacter(
  const AnnotateTextInput *text_input,const AnnotateTargets *targets,
  unsigned char *data,const ssize_t i)
{
  Display
    *const display = text_input->display;

  XWindows
    *const windows = text_input->windows;

  const GC
    annotate_context = text_input->annotate_context;

  XFontStruct
    *const font_info = text_input->font_info;

  XAnnotateInfo
    **const annotate_info = targets->annotate_info;

  char
    **const p = targets->p;

  int
    *const x = targets->x,
    *const y = targets->y;

  if ((char) data[i] != '\n')
    {
      /*
        Draw a single character on the Image window.
      */
      *(*p)=(char) data[i];
      (void) XDrawString(display,windows->image.id,annotate_context,
        (*x),(*y),(*p),1);
      (*x)+=XTextWidth(font_info,(*p),1);
      (*p)++;
      if (((*x)+font_info->max_bounds.width) < (int) windows->image.width)
        return(MagickTrue);
    }
  /*
    Advance to the next line of text.
  */
  *(*p)='\0';
  (*annotate_info)->width=(unsigned int) XTextWidth(font_info,
    (*annotate_info)->text,(int) strlen((*annotate_info)->text));
  if ((*annotate_info)->next != (XAnnotateInfo *) NULL)
    {
      /*
        Line of text already exists.
      */
      (*annotate_info)=(*annotate_info)->next;
      (*x)=(*annotate_info)->x;
      (*y)=(*annotate_info)->y;
      (*p)=(*annotate_info)->text;
      return(MagickTrue);
    }
  (*annotate_info)->next=(XAnnotateInfo *) AcquireQuantumMemory(1,
    sizeof(*(*annotate_info)->next));
  if ((*annotate_info)->next == (XAnnotateInfo *) NULL)
    return(MagickFalse);
  *(*annotate_info)->next=(*(*annotate_info));
  (*annotate_info)->next->previous=(*annotate_info);
  (*annotate_info)=(*annotate_info)->next;
  (*annotate_info)->text=(char *) AcquireQuantumMemory((size_t)
    (windows->image.width/MagickMax((ssize_t)
    font_info->min_bounds.width,1)+2L),sizeof(*(*annotate_info)->text));
  if ((*annotate_info)->text == (char *) NULL)
    return(MagickFalse);
  (*annotate_info)->y+=(ssize_t) (*annotate_info)->height;
  if ((*annotate_info)->y > (int) windows->image.height)
    (*annotate_info)->y=(int) (*annotate_info)->height;
  (*annotate_info)->next=(XAnnotateInfo *) NULL;
  (*x)=(*annotate_info)->x;
  (*y)=(*annotate_info)->y;
  (*p)=(*annotate_info)->text;
  return(MagickTrue);
}

static MagickBooleanType XPasteSelectionText(
  const AnnotateTextInput *text_input,const XEvent *event,
  const AnnotateTargets *targets)
{
  Display
    *const display = text_input->display;

  Atom
    type;

  int
    format;

  unsigned char
    *data;

  unsigned long
    after,
    length;

  int
    status;

  ssize_t
    i;

  /*
    Obtain response from primary selection.
  */
  if ((*event).xselection.property == (Atom) None)
    return(MagickTrue);
  status=XGetWindowProperty(display,(*event).xselection.requestor,
    (*event).xselection.property,0L,(long) MagickPathExtent,True,XA_STRING,
    &type,&format,&length,&after,&data);
  if (IsSelectionUnusable(status,type,format,length) != MagickFalse)
    return(MagickTrue);
  /*
    Annotate Image window with primary selection.
  */
  for (i=0; i < (ssize_t) length; i++)
  {
    if (XPasteSelectionCharacter(text_input,targets,data,i) ==
        MagickFalse)
      return(MagickFalse);
  }
  (void) XFree((void *) data);
  return(MagickTrue);
}

static void XFindBoxPixelIndex(XWindows *windows,const unsigned int box_id)
{
  ssize_t
    i;

  if (windows->pixel_info->colors != 0)
    for (i=0; i < (ssize_t) windows->pixel_info->colors; i++)
      if (windows->pixel_info->pixels[i] ==
          windows->pixel_info->pen_colors[box_id].pixel)
        {
          windows->pixel_info->box_index=(unsigned short) i;
          break;
        }
}

static void XSetBoxPixelIndex(XWindows *windows,const unsigned int box_id)
{
  windows->pixel_info->box_color=windows->pixel_info->pen_colors[box_id];
  XFindBoxPixelIndex(windows,box_id);
}

static void XSetPenPixelIndex(XWindows *windows,const unsigned int pen_id)
{
  ssize_t
    i;

  windows->pixel_info->pen_color=windows->pixel_info->pen_colors[pen_id];
  if (windows->pixel_info->colors != 0)
    for (i=0; i < (ssize_t) windows->pixel_info->colors; i++)
      if (windows->pixel_info->pixels[i] ==
          windows->pixel_info->pen_colors[pen_id].pixel)
        {
          windows->pixel_info->pen_index=(unsigned short) i;
          break;
        }
}

static void
  XTrackInfoWidget(Display *,XWindows *,const int,const int);

static const char
  *const AnnotateMenu[] =
  {
    "Font Name",
    "Font Color",
    "Box Color",
    "Rotate Text",
    "Help",
    "Dismiss",
    (char *) NULL
  },
  *const TextMenu[] =
  {
    "Help",
    "Apply",
    (char *) NULL
  };

static const ModeType
  AnnotateCommands[] =
  {
    AnnotateNameCommand,
    AnnotateFontColorCommand,
    AnnotateBackgroundColorCommand,
    AnnotateRotateCommand,
    AnnotateHelpCommand,
    AnnotateDismissCommand
  },
  TextCommands[] =
  {
    TextHelpCommand,
    TextApplyCommand
  };

typedef struct _AnnotateContext
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  char
    *command;

  const AnnotateFontTargets
    *font_targets;

  const AnnotateFontColorTargets
    *font_color_targets;

  const AnnotateBoxColorTargets
    *box_color_targets;

  const AnnotateRotateTargets
    *rotate_targets;

  Cursor
    cursor;

  ExceptionInfo
    *exception;

  char
    *text;

  GC
    annotate_context;

  XFontStruct
    *font_info;

  unsigned int
    box_id;

  unsigned int
    pen_id;
} AnnotateContext;

static void XSetAnnotateMenuInput(const AnnotateContext *context,const int id,
  AnnotateMenuInput *annotate_input)
{
  (*annotate_input).display=context->display;
  (*annotate_input).resource_info=context->resource_info;
  (*annotate_input).windows=context->windows;
  (*annotate_input).AnnotateMenu=AnnotateMenu;
  (*annotate_input).id=id;
  (*annotate_input).command=context->command;
}

static void XAnnotatePointerCommand(const AnnotateContext *context,
  const AnnotateTargets *targets,const int id)
{
  size_t
    *const state = targets->state;

  switch (AnnotateCommands[id])
  {
    case AnnotateNameCommand:
    {
      AnnotateMenuInput
        annotate_input;

      XSetAnnotateMenuInput(context,id,&annotate_input);
      XSelectAnnotateFont(&annotate_input,context->font_targets);
      break;
    }
    case AnnotateFontColorCommand:
    {
      AnnotateMenuInput
        annotate_input;

      XSetAnnotateMenuInput(context,id,&annotate_input);
      XSelectAnnotateFontColor(&annotate_input,context->font_color_targets);
      break;
    }
    case AnnotateBackgroundColorCommand:
    {
      AnnotateMenuInput
        annotate_input;

      XSetAnnotateMenuInput(context,id,&annotate_input);
      XSelectAnnotateBoxColor(&annotate_input,context->box_color_targets);
      break;
    }
    case AnnotateRotateCommand:
    {
      AnnotateMenuInput
        annotate_input;

      XSetAnnotateMenuInput(context,id,&annotate_input);
      XSelectAnnotateRotation(&annotate_input,context->rotate_targets);
      break;
    }
    case AnnotateHelpCommand:
    {
      {
        const XHelpView view = { context->display, context->resource_info,
          context->windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Image Annotation",ImageAnnotateHelp);
      }
      break;
    }
    case AnnotateDismissCommand:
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

static void XAnnotatePointerPress(const AnnotateContext *context,
  const AnnotateTargets *targets)
{
  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  int
    *const x = targets->x,
    *const y = targets->y;

  if ((*event).xbutton.button != Button1)
    return;
  if ((*event).xbutton.window != context->windows->image.id)
    return;
  /*
    Change to text entering mode.
  */
  (*x)=(*event).xbutton.x;
  (*y)=(*event).xbutton.y;
  (*state)|=ExitState;
}

static void XAnnotatePointerKey(const AnnotateContext *context,
  const AnnotateTargets *targets)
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
      {
        const XHelpView view = { context->display, context->resource_info,
          context->windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Image Annotation",ImageAnnotateHelp);
      }
      break;
    }
    default:
    {
      (void) XBell(context->display,0);
      break;
    }
  }
}

static void XAnnotatePointerEvent(const AnnotateContext *context,
  const AnnotateTargets *targets)
{
  XEvent
    *const event = targets->event;

  int
    *const x = targets->x,
    *const y = targets->y;

  switch ((*event).type)
  {
    case ButtonPress:
    {
      XAnnotatePointerPress(context,targets);
      break;
    }
    case ButtonRelease:
      break;
    case Expose:
      break;
    case KeyPress:
    {
      XAnnotatePointerKey(context,targets);
      break;
    }
    case MotionNotify:
    {
      /*
        Map and unmap Info widget as cursor crosses its boundaries.
      */
      (*x)=(*event).xmotion.x;
      (*y)=(*event).xmotion.y;
      XTrackInfoWidget(context->display,context->windows,(*x),(*y));
      break;
    }
    default:
      break;
  }
}

static void XAnnotateCommandBranch(const AnnotateContext *context,
  const AnnotateTargets *targets)
{
  int
    id;

  XEvent
    *const event = targets->event;

  /*
    Select a command from the Command widget.
  */
  id=XCommandWidget(context->display,context->windows,AnnotateMenu,event);
  (void) XCheckDefineCursor(context->display,context->windows->image.id,
    context->cursor);
  if (id < 0)
    return;
  XAnnotatePointerCommand(context,targets,id);
}

static void XAnnotateTrackPointer(const AnnotateContext *context,
  const AnnotateTargets *targets)
{
  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  int
    *const x = targets->x,
    *const y = targets->y;

  do
  {
    if (context->windows->info.mapped != MagickFalse)
      {
        /*
          Display pointer position.
        */
        (void) FormatLocaleString(context->text,MagickPathExtent," %+d%+d ",
          (*x)+context->windows->image.x,(*y)+context->windows->image.y);
        XInfoWidget(context->display,context->windows,context->text);
      }
    /*
      Wait for next event.
    */
    XScreenEvent(context->display,context->windows,event,context->exception);
    if ((*event).xany.window == context->windows->command.id)
      {
        XAnnotateCommandBranch(context,targets);
        continue;
      }
    XAnnotatePointerEvent(context,targets);
  } while (((*state) & ExitState) == 0);
}

static void XAnnotateTextCommand(const AnnotateContext *context,
  const AnnotateTargets *targets)
{
  int
    id;

  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  XAnnotateInfo
    **const annotate_info = targets->annotate_info;

  XEvent
    *const text_event = targets->text_event;

  /*
    Select a command from the Command widget.
  */
  (void) XSetBackground(context->display,context->annotate_context,
    context->windows->pixel_info->background_color.pixel);
  (void) XSetForeground(context->display,context->annotate_context,
    context->windows->pixel_info->foreground_color.pixel);
  id=XCommandWidget(context->display,context->windows,AnnotateMenu,event);
  (void) XSetBackground(context->display,context->annotate_context,
    context->windows->pixel_info->pen_colors[context->box_id].pixel);
  (void) XSetForeground(context->display,context->annotate_context,
    context->windows->pixel_info->pen_colors[context->pen_id].pixel);
  if (id < 0)
    return;
  switch (TextCommands[id])
  {
    case TextHelpCommand:
    {
      {
        const XHelpView view = { context->display, context->resource_info,
          context->windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Image Annotation",ImageAnnotateHelp);
      }
      (void) XCheckDefineCursor(context->display,context->windows->image.id,
        context->cursor);
      break;
    }
    case TextApplyCommand:
    {
      /*
        Finished annotating.
      */
      (*annotate_info)->width=(unsigned int) XTextWidth(context->font_info,
        (*annotate_info)->text,(int) strlen((*annotate_info)->text));
      XRefreshWindow(context->display,&context->windows->image,text_event);
      (*state)|=ExitState;
      break;
    }
    default:
      break;
  }
}

static MagickBooleanType XAnnotateTextKey(const AnnotateContext *context,
  const AnnotateTargets *targets)
{
  AnnotateTextInput
    text_input;

  char
    command[MagickPathExtent];

  int
    length;

  KeySym
    key_symbol;

  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  /*
    Respond to a user key press.
  */
  length=XLookupString((XKeyEvent *) &(*event).xkey,command,(int)
    sizeof(command),&key_symbol,(XComposeStatus *) NULL);
  *(command+length)='\0';
  if ((((*event).xkey.state & ControlMask) != 0) ||
      (((*event).xkey.state & Mod1Mask) != 0))
    (*state)|=ModifierState;
  key_symbol=XModifyKeySymbol((*state),key_symbol);
  text_input.display=context->display;
  text_input.windows=context->windows;
  text_input.annotate_context=context->annotate_context;
  text_input.font_info=context->font_info;
  text_input.command=command;
  text_input.state=(*state);
  if (XAnnotateKeyPress(&text_input,targets,key_symbol) == MagickFalse)
    return(MagickFalse);
  return(MagickTrue);
}

static MagickBooleanType XAnnotateTextPaste(const AnnotateContext *context,
  const AnnotateTargets *targets)
{
  AnnotateTextInput
    text_input;

  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  text_input.display=context->display;
  text_input.windows=context->windows;
  text_input.annotate_context=context->annotate_context;
  text_input.font_info=context->font_info;
  text_input.command=context->command;
  text_input.state=(*state);
  if (XPasteSelectionText(&text_input,event,targets) == MagickFalse)
    return(MagickFalse);
  return(MagickTrue);
}

static void XAnnotateTextPress(const AnnotateContext *context,
  const AnnotateTargets *targets)
{
  XEvent
    *const event = targets->event;

  if ((*event).xbutton.window != context->windows->image.id)
    return;
  if ((*event).xbutton.button == Button2)
    {
      /*
        Request primary selection.
      */
      (void) XConvertSelection(context->display,XA_PRIMARY,XA_STRING,XA_STRING,
        context->windows->image.id,CurrentTime);
      return;
    }
}

static MagickBooleanType XAnnotateTextKeyEvent(
  const AnnotateContext *context,const AnnotateTargets *targets)
{
  char
    command[MagickPathExtent];

  KeySym
    key_symbol;

  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  switch ((*event).type)
  {
    case KeyPress:
    {
      if ((*event).xkey.window != context->windows->image.id)
        break;
      if (XAnnotateTextKey(context,targets) == MagickFalse)
        return(MagickFalse);
      break;
    }
    case KeyRelease:
    {
      /*
        Respond to a user key release.
      */
      (void) XLookupString((XKeyEvent *) &(*event).xkey,command,(int)
        sizeof(command),&key_symbol,(XComposeStatus *) NULL);
      (*state)&=(size_t) (~ModifierState);
      break;
    }
    case SelectionNotify:
    {
      if (XAnnotateTextPaste(context,targets) == MagickFalse)
        return(MagickFalse);
      break;
    }
    default:
      break;
  }
  return(MagickTrue);
}

static MagickBooleanType XAnnotateTextEvent(const AnnotateContext *context,
  const AnnotateTargets *targets)
{
  Display
    *const display = context->display;

  XWindows
    *const windows = context->windows;

  const GC
    annotate_context = context->annotate_context;

  XFontStruct
    *const font_info = context->font_info;

  XAnnotateInfo
    **const annotate_info = targets->annotate_info;

  int
    *const x = targets->x,
    *const y = targets->y;

  XEvent
    *const text_event = targets->text_event;

  XEvent
    *const event = targets->event;

  /*
    Erase text cursor.
  */
  (*text_event).xexpose.x=(*x);
  (*text_event).xexpose.y=(*y)-font_info->max_bounds.ascent;
  (void) XClearArea(display,windows->image.id,(*x),(*text_event).xexpose.y,
    (unsigned int) (*text_event).xexpose.width,(unsigned int)
    (*text_event).xexpose.height,MagickFalse);
  XRefreshWindow(display,&windows->image,text_event);
  switch ((*event).type)
  {
    case ButtonPress:
    {
      XAnnotateTextPress(context,targets);
      break;
    }
    case Expose:
    {
      if ((*event).xexpose.count == 0)
        {
          /*
            Refresh Image window.
          */
          XRefreshWindow(display,&windows->image,(XEvent *) NULL);
          XRedrawTextLines(display,windows,(*annotate_info),annotate_context);
          (void) XDrawString(display,windows->image.id,annotate_context,
            (*x),(*y),"_",1);
        }
      break;
    }
    default:
    {
      if (XAnnotateTextKeyEvent(context,targets) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
}

typedef struct _AnnotateRenderInput
{
  Image
    *image;

  int
    x,
    y;

  unsigned int
    height,
    width;
} AnnotateRenderInput;

static MagickBooleanType XAnnotateRenderLine(const AnnotateContext *context,
  const AnnotateRenderInput *input,XAnnotateInfo *annotate_info)
{
  Display
    *const display = context->display;

  XWindows
    *const windows = context->windows;

  ExceptionInfo
    *const exception = context->exception;

  XFontStruct
    *const font_info = context->font_info;

  const unsigned int
    box_id = context->box_id,
    pen_id = context->pen_id;

  Image
    *const image = input->image;

  const int
    x = input->x,
    y = input->y;

  const unsigned int
    height = input->height,
    width = input->width;

  int
    status;

  /*
    Determine pixel index for box and pen color.
  */
  XSetBoxPixelIndex(windows,box_id);
  XSetPenPixelIndex(windows,pen_id);
  /*
    Define the annotate geometry string.
  */
  annotate_info->x=(int)
    width*(annotate_info->x+windows->image.x)/windows->image.ximage->width;
  annotate_info->y=(int) height*(annotate_info->y-font_info->ascent+
    windows->image.y)/windows->image.ximage->height;
  (void) FormatLocaleString(annotate_info->geometry,MagickPathExtent,
    "%gx%g%+g%+g",(double) width*annotate_info->width/
    windows->image.ximage->width,(double) height*annotate_info->height/
    windows->image.ximage->height,(double) annotate_info->x+x,(double)
    annotate_info->y+y);
  /*
    Annotate image with text.
  */
  {
    const XImageRenderTarget
      target = { display, windows->pixel_info };

    status=XAnnotateImage(&target,annotate_info,image,exception) ==
      MagickFalse ? 0 : 1;
  }
  if (status == 0)
    return(MagickFalse);
  return(MagickTrue);
}

static MagickBooleanType XAnnotateRenderLines(const AnnotateContext *context,
  XAnnotateInfo *annotate_info,Image *image)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  ExceptionInfo
    *const exception = context->exception;

  const GC
    annotate_context = context->annotate_context;

  XFontStruct
    *const font_info = context->font_info;

  int
    x,
    y;

  unsigned int
    height,
    width;

  XAnnotateInfo
    *previous_info;

  const XImageColormapTarget
    cmap_target = { display, resource_info, windows };

  /*
    Annotation is relative to image configuration.
  */
  width=(unsigned int) image->columns;
  height=(unsigned int) image->rows;
  x=0;
  y=0;
  if (windows->image.crop_geometry != (char *) NULL)
    (void) XParseGeometry(windows->image.crop_geometry,&x,&y,&width,&height);
  /*
    Initialize annotated image.
  */
  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  while (annotate_info != (XAnnotateInfo *) NULL)
  {
    if (annotate_info->width == 0)
      {
        /*
          No text on this line--  go to the next line of text.
        */
        previous_info=annotate_info->previous;
        annotate_info->text=(char *)
          RelinquishMagickMemory(annotate_info->text);
        annotate_info=(XAnnotateInfo *) RelinquishMagickMemory(annotate_info);
        annotate_info=previous_info;
        continue;
      }
    {
      const AnnotateRenderInput
        input = { image, x, y, height, width };

      if (XAnnotateRenderLine(context,&input,annotate_info) == MagickFalse)
        return(MagickFalse);
    }
    /*
      Free up memory.
    */
    previous_info=annotate_info->previous;
    annotate_info->text=DestroyString(annotate_info->text);
    annotate_info=(XAnnotateInfo *) RelinquishMagickMemory(annotate_info);
    annotate_info=previous_info;
  }
  (void) XSetForeground(display,annotate_context,
    windows->pixel_info->foreground_color.pixel);
  (void) XSetBackground(display,annotate_context,
    windows->pixel_info->background_color.pixel);
  (void) XSetFont(display,annotate_context,windows->font_info->fid);
  XSetCursorState(display,windows,MagickFalse);
  (void) XFreeFont(display,font_info);
  /*
    Update image configuration.
  */
  XConfigureImageColormap(&cmap_target,image,exception);
  (void) XConfigureImage(display,resource_info,windows,image,exception);
  return(MagickTrue);
}

static void XFallBackToDefaultFont(XFontStruct **font_info,
  const AnnotateContext *context,const unsigned int font_id)
{
  Display
    *const display = context->display;

  XWindows
    *const windows = context->windows;

  XResourceInfo
    *const resource_info = context->resource_info;

  if ((*font_info) == (XFontStruct *) NULL)
    {
      XNoticeWidget(display,windows,"Unable to load font:",
        resource_info->font_name[font_id]);
      (*font_info)=windows->font_info;
    }
}

static MagickBooleanType XAnnotateLoadFont(const AnnotateContext *context,
  const AnnotateTargets *targets,XFontStruct **font_info)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  const unsigned int
    font_id = *context->font_targets->font_id;

  int
    *const x = targets->x,
    *const y = targets->y;

  /*
    Set font info and check boundary conditions.
  */
  (*font_info)=XLoadQueryFont(display,resource_info->font_name[font_id]);
  XFallBackToDefaultFont(font_info,context,font_id);
  if (((*x)+(*font_info)->max_bounds.width) >= (int) windows->image.width)
    (*x)=(int) windows->image.width-(*font_info)->max_bounds.width;
  if ((*y) < (int) ((*font_info)->ascent+(*font_info)->descent))
    (*y)=(int) (*font_info)->ascent+(*font_info)->descent;
  if (((int) (*font_info)->max_bounds.width > (int) windows->image.width) ||
      (((*font_info)->ascent+(*font_info)->descent) >=
       (int) windows->image.height))
    return(MagickFalse);
  return(MagickTrue);
}

static MagickBooleanType XAcquireAnnotateInfo(
  const AnnotateContext *context,const AnnotateTargets *targets,
  XFontStruct *font_info)
{
  XWindows
    *const windows = context->windows;

  const MagickBooleanType
    transparent_box = *context->box_color_targets->transparent_box,
    transparent_pen = *context->font_color_targets->transparent_pen;

  const double
    degrees = *context->rotate_targets->degrees;

  XAnnotateInfo
    **const annotate_info = targets->annotate_info;

  int
    *const x = targets->x,
    *const y = targets->y;

  /*
    Initialize annotate structure.
  */
  (*annotate_info)=(XAnnotateInfo *) AcquireMagickMemory(
    sizeof(*(*annotate_info)));
  if ((*annotate_info) == (XAnnotateInfo *) NULL)
    return(MagickFalse);
  XGetAnnotateInfo((*annotate_info));
  (*annotate_info)->x=(*x);
  (*annotate_info)->y=(*y);
  if ((transparent_box == MagickFalse) && (transparent_pen == MagickFalse))
    (*annotate_info)->stencil=OpaqueStencil;
  else
    if (transparent_box == MagickFalse)
      (*annotate_info)->stencil=BackgroundStencil;
    else
      (*annotate_info)->stencil=ForegroundStencil;
  (*annotate_info)->height=(unsigned int) (font_info->ascent+
    font_info->descent);
  (*annotate_info)->degrees=degrees;
  (*annotate_info)->font_info=font_info;
  (*annotate_info)->text=(char *) AcquireQuantumMemory((size_t) 
    windows->image.width/(size_t) MagickMax(font_info->min_bounds.width,1)+2UL,
    sizeof(*(*annotate_info)->text));
  if ((*annotate_info)->text == (char *) NULL)
    return(MagickFalse);
  return(MagickTrue);
}

static MagickBooleanType XAnnotateText(AnnotateContext *context,
  const AnnotateTargets *targets,XFontStruct *font_info,Image *image)
{
  Display
    *const display = context->display;

  XWindows
    *const windows = context->windows;

  ExceptionInfo
    *const exception = context->exception;

  const unsigned int
    box_id = *context->box_color_targets->box_id,
    pen_id = *context->font_color_targets->pen_id;

  XAnnotateInfo
    **const annotate_info = targets->annotate_info;

  char
    **const p = targets->p;

  int
    *const x = targets->x,
    *const y = targets->y;

  XEvent
    *const text_event = targets->text_event,
    *const event = targets->event;

  size_t
    *const state = targets->state;

  Cursor
    cursor;

  GC
    annotate_context;

  /*
    Create cursor and set graphic context.
  */
  cursor=XCreateFontCursor(display,XC_pencil);
  (void) XCheckDefineCursor(display,windows->image.id,cursor);
  annotate_context=windows->image.annotate_context;
  (void) XSetFont(display,annotate_context,font_info->fid);
  (void) XSetBackground(display,annotate_context,
    windows->pixel_info->pen_colors[box_id].pixel);
  (void) XSetForeground(display,annotate_context,
    windows->pixel_info->pen_colors[pen_id].pixel);
  /*
    Begin annotating the image with text.
  */
  (void) CloneString(&windows->command.name,"Text");
  windows->command.data=0;
  (void) XCommandWidget(display,windows,TextMenu,(XEvent *) NULL);
  (*state)=DefaultState;
  (void) XDrawString(display,windows->image.id,annotate_context,(*x),(*y),"_",
    1);
  (*text_event).xexpose.width=(int) font_info->max_bounds.width;
  (*text_event).xexpose.height=font_info->max_bounds.ascent+
    font_info->max_bounds.descent;
  (*p)=(*annotate_info)->text;
  context->cursor=cursor;
  context->annotate_context=annotate_context;
  context->font_info=font_info;
  context->box_id=box_id;
  context->pen_id=pen_id;
  do
  {
    /*
      Display text cursor.
    */
    *(*p)='\0';
    (void) XDrawString(display,windows->image.id,annotate_context,(*x),(*y),
      "_",1);
    /*
      Wait for next event.
    */
    XScreenEvent(display,windows,event,exception);
    if ((*event).xany.window == windows->command.id)
      {
        XAnnotateTextCommand(context,targets);
        continue;
      }
    if (XAnnotateTextEvent(context,targets) == MagickFalse)
      return(MagickFalse);
  } while (((*state) & ExitState) == 0);
  (void) XFreeCursor(display,cursor);
  return(XAnnotateRenderLines(context,(*annotate_info),image));
}

static void XStartAnnotateTracking(Display *display,XWindows *windows,
  const AnnotateTargets *targets)
{
  Cursor
    *const cursor = targets->cursor;

  int
    *const x = targets->x,
    *const y = targets->y;

  size_t
    *const state = targets->state;

  /*
    Map Command widget.
  */
  (void) CloneString(&windows->command.name,"Annotate");
  windows->command.data=4;
  (void) XCommandWidget(display,windows,AnnotateMenu,(XEvent *) NULL);
  (void) XMapRaised(display,windows->command.id);
  {
    const XClientReason reason = { windows->im_update_widget, CurrentTime };

    XClientMessage(display,windows->image.id,windows->im_protocols,&reason);
  }
  /*
    Track pointer until button 1 is pressed.
  */
  XQueryPosition(display,windows->image.id,x,y);
  (void) XSelectInput(display,windows->image.id,
    windows->image.attributes.event_mask | PointerMotionMask);
  (*cursor)=XCreateFontCursor(display,XC_left_side);
  (void) XCheckDefineCursor(display,windows->image.id,(*cursor));
  (*state)=DefaultState;
}

static MagickBooleanType XFinishAnnotateTracking(Display *display,
  XWindows *windows,const size_t state)
{
  (void) XSelectInput(display,windows->image.id,
    windows->image.attributes.event_mask);
  (void) XWithdrawWindow(display,windows->info.id,windows->info.screen);
  if ((state & EscapeState) != 0)
    return(MagickFalse);
  return(MagickTrue);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X A n n o t a t e E d i t I m a g e                                       %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XAnnotateEditImage() annotates the image with text.
%
%  The format of the XAnnotateEditImage method is:
%
%      MagickBooleanType XAnnotateEditImage(Display *display,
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
*/
static MagickBooleanType XAnnotateEditImage(
  const XImageCommandInput *command_input)
{
  static MagickBooleanType
    transparent_box = MagickTrue,
    transparent_pen = MagickFalse;

  static double
    degrees = 0.0;

  static unsigned int
    box_id = MaxNumberPens-2,
    font_id = 0,
    pen_id = 0;

  char
    command[MagickPathExtent],
    *p,
    text[MagickPathExtent];

  Cursor
    cursor;

  int
    x,
    y;

  size_t
    state;

  XAnnotateInfo
    *annotate_info;

  XColor
    color;

  XFontStruct
    *font_info;

  XEvent
    event,
    text_event;

  AnnotateContext
    context;

  const AnnotateTargets
    targets = { &annotate_info, &p, &x, &y, &text_event, &state, &event,
      &cursor };

  const AnnotateRotateTargets
    rotate_targets = { &degrees };

  const AnnotateBoxColorTargets
    box_color_targets = { &transparent_box, &color, &box_id };

  const AnnotateFontColorTargets
    font_color_targets = { &transparent_pen, &color, &pen_id };

  const AnnotateFontTargets
    font_targets = { &font_id };

  XStartAnnotateTracking(command_input->display,command_input->windows,
    &targets);
  context.display=command_input->display;
  context.resource_info=command_input->resource_info;
  context.windows=command_input->windows;
  context.command=command;
  context.font_targets=&font_targets;
  context.font_color_targets=&font_color_targets;
  context.box_color_targets=&box_color_targets;
  context.rotate_targets=&rotate_targets;
  context.exception=command_input->exception;
  context.text=text;
  context.cursor=cursor;
  XAnnotateTrackPointer(&context,&targets);
  if (XFinishAnnotateTracking(command_input->display,command_input->windows,
      state) == MagickFalse)
    return(MagickTrue);
  /*
    Set font info and check boundary conditions.
  */
  if (XAnnotateLoadFont(&context,&targets,&font_info) == MagickFalse)
    return(MagickFalse);
  /*
    Initialize annotate structure.
  */
  if (XAcquireAnnotateInfo(&context,&targets,font_info) == MagickFalse)
    return(MagickFalse);
  return(XAnnotateText(&context,&targets,font_info,command_input->image));
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X B a c k g r o u n d I m a g e                                           %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XBackgroundImage() displays the image in the background of a window.
%
%  The format of the XBackgroundImage method is:
%
%      MagickBooleanType XBackgroundImage(Display *display,
%        XResourceInfo *resource_info,XWindows *windows,Image **image,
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
static MagickBooleanType XBackgroundImage(
  const ImageWindowKeyInput *window_input)
{
  Display
    *const display = window_input->display;

  ExceptionInfo
    *const exception = window_input->exception;

  Image
    **const image = window_input->image;

  XResourceInfo
    *const resource_info = window_input->resource_info;

  XWindows
    *const windows = window_input->windows;

  const XImageCacheContext
    command_context = { display, resource_info, windows, image, exception };

#define BackgroundImageTag  "Background/Image"

  int
    status;

  static char
    window_id[MagickPathExtent] = "root";

  XResourceInfo
    background_resources;

  /*
    Put image in background.
  */
  {
    const XDialogRequest
      dialog_request = { "Background",
        "Enter window id (id 0x00 selects window with pointer):", window_id };

    status=XDialogWidget(display,windows,&dialog_request);
  }
  if (*window_id == '\0')
    return(MagickFalse);
  (void) XMagickCommand(&command_context,ApplyCommand);
  XInfoWidget(display,windows,BackgroundImageTag);
  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  background_resources=(*resource_info);
  background_resources.window_id=window_id;
  background_resources.backdrop=(MagickBooleanType) (status != 0);
  status=XDisplayBackgroundImage(display,&background_resources,*image,
    exception) == MagickFalse ? 0 : 1;
  if (status != MagickFalse)
    {
      const XClientReason reason = { windows->im_retain_colors, CurrentTime };

      XClientMessage(display,windows->image.id,windows->im_protocols,&reason);
    }
  XSetCursorState(display,windows,MagickFalse);
  (void) XMagickCommand(&command_context,UndoCommand);
  return(MagickTrue);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   X C h o p I m a g e                                                       %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XChopImage() chops the X image.
%
%  The format of the XChopImage method is:
%
%    MagickBooleanType XChopImage(Display *display,XResourceInfo *resource_info,
%      XWindows *windows,Image **image,ExceptionInfo *exception)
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
static ModeType XSelectChopDirection(const int id,
  const ModeType *DirectionCommands,ModeType direction)
{
  if (id >= 0)
    direction=DirectionCommands[id];
  return(direction);
}

static void XTrackInfoWidget(Display *display,XWindows *windows,const int x,
  const int y)
{
  if (windows->info.mapped != MagickFalse)
    {
      if ((x < (windows->info.x+(int) windows->info.width)) &&
          (y < (windows->info.y+(int) windows->info.height)))
        (void) XWithdrawWindow(display,windows->info.id,
          windows->info.screen);
    }
  else
    if ((x > (windows->info.x+(int) windows->info.width)) ||
        (y > (windows->info.y+(int) windows->info.height)))
      (void) XMapWindow(display,windows->info.id);
}

static void XClampChopSegmentToImage(XSegment *segment_info,
  const XWindows *windows)
{
  if ((*segment_info).x2 < 0)
    (*segment_info).x2=0;
  else
    if ((*segment_info).x2 > windows->image.ximage->width)
      (*segment_info).x2=windows->image.ximage->width;
  if ((*segment_info).y2 < 0)
    (*segment_info).y2=0;
  else
    if ((*segment_info).y2 > windows->image.ximage->height)
      (*segment_info).y2=windows->image.ximage->height;
}

static void XClampChopSegment(const XWindows *windows,XSegment *segment_info)
{
  /*
    Check boundary conditions.
  */
  XClampChopSegmentToImage(segment_info,windows);
}

static void XSetChopWidthFromRight(const XSegment *segment_info,
  RectangleInfo *chop_info,const XWindows *windows)
{
  if ((*segment_info).x1 > (*segment_info).x2)
    {
      (*chop_info).width=(size_t) ((*segment_info).x1-(*segment_info).x2+1);
      (*chop_info).x=(ssize_t) windows->image.x+(*segment_info).x2;
    }
}

static void XChopHorizontalGeometry(const XWindows *windows,
  const XSegment *segment_info,RectangleInfo *chop_info)
{
  (*chop_info).width=(size_t) ((*segment_info).x2-(*segment_info).x1+1);
  (*chop_info).height=0;
  (*chop_info).x=(ssize_t) windows->image.x+(*segment_info).x1;
  (*chop_info).y=0;
  XSetChopWidthFromRight(segment_info,chop_info,windows);
}

static void XChopVerticalGeometry(const XWindows *windows,
  const XSegment *segment_info,RectangleInfo *chop_info)
{
  (*chop_info).width=0;
  (*chop_info).height=(size_t) ((*segment_info).y2-(*segment_info).y1+1);
  (*chop_info).x=0;
  (*chop_info).y=(ssize_t) windows->image.y+(*segment_info).y1;
  if ((*segment_info).y1 > (*segment_info).y2)
    {
      (*chop_info).height=(size_t) ((*segment_info).y1-(*segment_info).y2+1);
      (*chop_info).y=(ssize_t) windows->image.y+(*segment_info).y2;
    }
}

static void XScaleChopInfo(const XWindows *windows,Image **image,
  RectangleInfo *chop_info)
{
  double
    scale_factor;

  int
    x,
    y;

  unsigned int
    height,
    width;

  width=(unsigned int) (*image)->columns;
  height=(unsigned int) (*image)->rows;
  x=0;
  y=0;
  if (windows->image.crop_geometry != (char *) NULL)
    (void) XParseGeometry(windows->image.crop_geometry,&x,&y,&width,&height);
  scale_factor=(double) width/windows->image.ximage->width;
  (*chop_info).x+=x;
  (*chop_info).x=(ssize_t) (scale_factor*(*chop_info).x+0.5);
  (*chop_info).width=(unsigned int) (scale_factor*(*chop_info).width+0.5);
  scale_factor=(double) height/windows->image.ximage->height;
  (*chop_info).y+=y;
  (*chop_info).y=(ssize_t) (scale_factor*(*chop_info).y+0.5);
  (*chop_info).height=(unsigned int) (scale_factor*(*chop_info).height+0.5);
}

typedef struct _ChopEventInput
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  const char
    *const *ChopMenu;

  const ModeType
    *ChopCommands,
    *DirectionCommands;

  ExceptionInfo
    *exception;
} ChopEventInput;

static size_t XChopKeyPress(const ChopEventInput *input,XEvent *event,
  size_t state)
{
  Display
    *const display = input->display;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  char
    command[MagickPathExtent];

  KeySym
    key_symbol;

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
      state|=EscapeState;
      state|=ExitState;
      break;
    }
    case XK_F1:
    case XK_Help:
    {
      (void) XSetFunction(display,windows->image.highlight_context,
        GXcopy);
      {
        const XHelpView view = { display, resource_info, windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Image Chop",ImageChopHelp);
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
  return(state);
}

typedef struct _ChopTargets
{
  XSegment
    *segment_info;

  size_t
    *state;

  ModeType
    *direction;
} ChopTargets;

static void XChopStartPress(const ChopEventInput *input,const XEvent *event,
  const ChopTargets *targets)
{
  XWindows
    *const windows = input->windows;

  XSegment
    *const segment_info = targets->segment_info;

  size_t
    *const state = targets->state;

  if ((*event).xbutton.button != Button1)
    return;
  if ((*event).xbutton.window != windows->image.id)
    return;
  /*
    User has committed to start point of chopping line.
  */
  (*segment_info).x1=(short int) (*event).xbutton.x;
  (*segment_info).x2=(short int) (*event).xbutton.x;
  (*segment_info).y1=(short int) (*event).xbutton.y;
  (*segment_info).y2=(short int) (*event).xbutton.y;
  (*state)|=ExitState;
}

static void XShowChopPointer(Display *display,XWindows *windows,const int x,
  const int y)
{
  char
    text[MagickPathExtent];

  if (windows->info.mapped != MagickFalse)
    {
      /*
        Display pointer position.
      */
      (void) FormatLocaleString(text,MagickPathExtent," %+d%+d ",
        x+windows->image.x,y+windows->image.y);
      XInfoWidget(display,windows,text);
    }
}

static MagickBooleanType XChopCommand(const ChopEventInput *input,XEvent *event,
  ModeType *direction,size_t *state)
{
  Display
    *const display = input->display;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  const char
    *const *const ChopMenu = input->ChopMenu;

  const ModeType
    *const ChopCommands = input->ChopCommands,
    *const DirectionCommands = input->DirectionCommands;

  int
    id;

  if ((*event).xany.window == windows->command.id)
    {
      /*
        Select a command from the Command widget.
      */
      id=XCommandWidget(display,windows,ChopMenu,event);
      if (id < 0)
        return(MagickTrue);
      switch (ChopCommands[id])
      {
        case ChopDirectionCommand:
        {
          char
            command[MagickPathExtent];

          const char
            *const Directions[] =
            {
              "horizontal",
              "vertical",
              (char *) NULL,
            };

          /*
            Select a command from the pop-up menu.
          */
          {
            const XMenuRequest
              menu_request = { ChopMenu[id], Directions, command };

            id=XMenuWidget(display,windows,&menu_request);
          }
          (*direction)=XSelectChopDirection(id,DirectionCommands,(*direction));
          break;
        }
        case ChopHelpCommand:
        {
          {
            const XHelpView view = { display, resource_info, windows,
              MagickFalse };

            XTextViewHelp(&view,"Help Viewer - Image Chop",ImageChopHelp);
          }
          break;
        }
        case ChopDismissCommand:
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

static void XChopSelectStep(const ChopEventInput *input,
  const ChopTargets *targets,int *x,int *y)
{
  Display
    *const display = input->display;

  ExceptionInfo
    *const exception = input->exception;

  XWindows
    *const windows = input->windows;

  ModeType
    *const direction = targets->direction;

  size_t
    *const state = targets->state;

  XEvent
    event;

  XShowChopPointer(display,windows,(*x),(*y));
  /*
    Wait for next event.
  */
  XScreenEvent(display,windows,&event,exception);
  if (XChopCommand(input,&event,direction,state) != MagickFalse)
    return;
  switch (event.type)
  {
    case ButtonPress:
    {
      XChopStartPress(input,&event,targets);
      break;
    }
    case ButtonRelease:
      break;
    case Expose:
      break;
    case KeyPress:
    {
      (*state)=XChopKeyPress(input,&event,(*state));
      break;
    }
    case MotionNotify:
    {
      /*
        Map and unmap Info widget as text cursor crosses its boundaries.
      */
      (*x)=event.xmotion.x;
      (*y)=event.xmotion.y;
      XTrackInfoWidget(display,windows,(*x),(*y));
    }
  }
}

static MagickBooleanType XChopApply(const ChopEventInput *input,Image **image,
  RectangleInfo chop_info)
{
  Display
    *const display = input->display;

  XResourceInfo
    *const resource_info = input->resource_info;

  XWindows
    *const windows = input->windows;

  ExceptionInfo
    *const exception = input->exception;

  Image
    *chop_image;

  const XImageCacheContext
    command_context = { display, resource_info, windows, image, exception };

  const XImageColormapTarget
    cmap_target = { display, resource_info, windows };

  /*
    Image chopping is relative to image configuration.
  */
  (void) XMagickCommand(&command_context,ApplyCommand);
  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  windows->image.window_changes.width=windows->image.ximage->width-
    (int) chop_info.width;
  windows->image.window_changes.height=windows->image.ximage->height-
    (int) chop_info.height;
  XScaleChopInfo(windows,image,&chop_info);
  /*
    Chop image.
  */
  chop_image=ChopImage(*image,&chop_info,exception);
  XSetCursorState(display,windows,MagickFalse);
  if (chop_image == (Image *) NULL)
    return(MagickFalse);
  *image=DestroyImage(*image);
  *image=chop_image;
  /*
    Update image configuration.
  */
  XConfigureImageColormap(&cmap_target,*image,exception);
  (void) XConfigureImage(display,resource_info,windows,*image,exception);
  return(MagickTrue);
}

static void XShowChopSelection(const ChopEventInput *input,
  const unsigned int distance,const RectangleInfo chop_info,
  const XSegment *segment_info)
{
  Display
    *const display = input->display;

  XWindows
    *const windows = input->windows;

  char
    text[MagickPathExtent];

  if (distance > 9)
    {
      /*
        Display info and draw chopping line.
      */
      if (windows->info.mapped == MagickFalse)
        (void) XMapWindow(display,windows->info.id);
      (void) FormatLocaleString(text,MagickPathExtent,
        " %.17gx%.17g%+.20g%+.20g",(double) chop_info.width,(double)
        chop_info.height,(double) chop_info.x,(double) chop_info.y);
      XInfoWidget(display,windows,text);
      XHighlightLine(display,windows->image.id,
        windows->image.highlight_context,segment_info);
    }
  else
    if (windows->info.mapped != MagickFalse)
      (void) XWithdrawWindow(display,windows->info.id,windows->info.screen);
}

static void XChopDragEvent(const XEvent *event,const ChopTargets *targets)
{
  XSegment
    *const segment_info = targets->segment_info;

  size_t
    *const state = targets->state;

  switch ((*event).type)
  {
    case ButtonPress:
    {
      (*segment_info).x2=(short int) (*event).xmotion.x;
      (*segment_info).y2=(short int) (*event).xmotion.y;
      break;
    }
    case ButtonRelease:
    {
      /*
        User has committed to chopping line.
      */
      (*segment_info).x2=(short int) (*event).xbutton.x;
      (*segment_info).y2=(short int) (*event).xbutton.y;
      (*state)|=ExitState;
      break;
    }
    case Expose:
      break;
    case MotionNotify:
    {
      (*segment_info).x2=(short int) (*event).xmotion.x;
      (*segment_info).y2=(short int) (*event).xmotion.y;
    }
    default:
      break;
  }
}

static void XChopDragLine(const ChopEventInput *input,
  const ChopTargets *targets,RectangleInfo *chop_info,unsigned int *distance)
{
  Display
    *const display = input->display;

  ExceptionInfo
    *const exception = input->exception;

  XWindows
    *const windows = input->windows;

  XSegment
    *const segment_info = targets->segment_info;

  size_t
    *const state = targets->state;

  ModeType
    *const direction = targets->direction;

  XEvent
    event;

  (*chop_info).width=0;
  (*chop_info).height=0;
  (*chop_info).x=0;
  (*chop_info).y=0;
  (*distance)=0;
  (void) XSetFunction(display,windows->image.highlight_context,GXinvert);
  (*state)=DefaultState;
  do
  {
    XShowChopSelection(input,(*distance),(*chop_info),segment_info);
    /*
      Wait for next event.
    */
    XScreenEvent(display,windows,&event,exception);
    if ((*distance) > 9)
      XHighlightLine(display,windows->image.id,
        windows->image.highlight_context,segment_info);
    XChopDragEvent(&event,targets);
    XClampChopSegment(windows,segment_info);
    (*distance)=(unsigned int)
      ((((*segment_info).x2-(*segment_info).x1)*
        ((*segment_info).x2-(*segment_info).x1))+
       (((*segment_info).y2-(*segment_info).y1)*
        ((*segment_info).y2-(*segment_info).y1)));
    /*
      Compute chopping geometry.
    */
    if ((*direction) == HorizontalChopCommand)
      XChopHorizontalGeometry(windows,segment_info,chop_info);
    else
      XChopVerticalGeometry(windows,segment_info,chop_info);
  } while (((*state) & ExitState) == 0);
  (void) XSetFunction(display,windows->image.highlight_context,GXcopy);
  (void) XWithdrawWindow(display,windows->info.id,windows->info.screen);
}

static void XMapChopCommand(Display *display,XWindows *windows,
  const char *const *ChopMenu)
{
  (void) CloneString(&windows->command.name,"Chop");
  windows->command.data=1;
  (void) XCommandWidget(display,windows,ChopMenu,(XEvent *) NULL);
  (void) XMapRaised(display,windows->command.id);
  {
    const XClientReason reason = { windows->im_update_widget, CurrentTime };

    XClientMessage(display,windows->image.id,windows->im_protocols,&reason);
  }
}

static MagickBooleanType XChopImage(
  const ImageWindowKeyInput *window_input)
{
  const char
    *const ChopMenu[] =
    {
      "Direction",
      "Help",
      "Dismiss",
      (char *) NULL
    };

  static ModeType
    direction = HorizontalChopCommand;

  static const ModeType
    ChopCommands[] =
    {
      ChopDirectionCommand,
      ChopHelpCommand,
      ChopDismissCommand
    },
    DirectionCommands[] =
    {
      HorizontalChopCommand,
      VerticalChopCommand
    };

  int
    x,
    y;

  RectangleInfo
    chop_info;

  size_t
    state;

  unsigned int
    distance;

  XSegment
    segment_info;

  const ChopEventInput
    input = { window_input->display, window_input->resource_info,
      window_input->windows, ChopMenu, ChopCommands, DirectionCommands,
      window_input->exception };

  const ChopTargets
    targets = { &segment_info, &state, &direction };

  /*
    Map Command widget.
  */
  XMapChopCommand(window_input->display,window_input->windows,ChopMenu);
  /*
    Track pointer until button 1 is pressed.
  */
  XQueryPosition(window_input->display,window_input->windows->image.id,&x,&y);
  (void) XSelectInput(window_input->display,window_input->windows->image.id,
    window_input->windows->image.attributes.event_mask | PointerMotionMask);
  state=DefaultState;
  (void) memset(&segment_info,0,sizeof(segment_info));
  do
  {
    XChopSelectStep(&input,&targets,&x,&y);
  } while ((state & ExitState) == 0);
  (void) XSelectInput(window_input->display,window_input->windows->image.id,
    window_input->windows->image.attributes.event_mask);
  (void) XWithdrawWindow(window_input->display,window_input->windows->info.id,
    window_input->windows->info.screen);
  if ((state & EscapeState) != 0)
    return(MagickTrue);
  /*
    Draw line as pointer moves until the mouse button is released.
  */
  XChopDragLine(&input,&targets,&chop_info,&distance);
  if (distance <= 9)
    return(MagickTrue);
  return(XChopApply(&input,window_input->image,chop_info));
}
static void XReplaceRowColor(Image **image,Quantum *q,const PixelInfo target,
  const XColor color)
{
  int
    x;

  PixelInfo
    pixel;

  for (x=0; x < (int) (*image)->columns; x++)
  {
    GetPixelInfoPixel(*image,q,&pixel);
    if (IsFuzzyEquivalencePixelInfo(&pixel,&target))
      {
        SetPixelRed(*image,ScaleShortToQuantum(
          color.red),q);
        SetPixelGreen(*image,ScaleShortToQuantum(
          color.green),q);
        SetPixelBlue(*image,ScaleShortToQuantum(
          color.blue),q);
      }
    q+=(ptrdiff_t) GetPixelChannels(*image);
  }
}

static void XReplaceColormapColor(Image **image,const PixelInfo target,
  const XColor color,ExceptionInfo *exception)
{
  ssize_t
    i;

  for (i=0; i < (ssize_t) (*image)->colors; i++)
    if (IsFuzzyEquivalencePixelInfo((*image)->colormap+i,&target))
      {
        (*image)->colormap[i].red=(double) ScaleShortToQuantum(
          color.red);
        (*image)->colormap[i].green=(double) ScaleShortToQuantum(
          color.green);
        (*image)->colormap[i].blue=(double) ScaleShortToQuantum(
          color.blue);
      }
  (void) SyncImage(*image,exception);
}

typedef struct _XReplaceColorInput
{
  Image
    **image;

  CacheView
    *image_view;

  PixelInfo
    target;

  XColor
    color;

  ExceptionInfo
    *exception;
} XReplaceColorInput;

static void XReplaceImageColor(const XReplaceColorInput *replace)
{
  Image
    **const image = replace->image;

  CacheView
    *const image_view = replace->image_view;

  const PixelInfo
    target = replace->target;

  const XColor
    color = replace->color;

  ExceptionInfo
    *const exception = replace->exception;

  int
    y;

  Quantum
    *q;

  if ((*image)->storage_class == DirectClass)
    {
      for (y=0; y < (int) (*image)->rows; y++)
      {
        q=GetCacheViewAuthenticPixels(image_view,0,(ssize_t) y,
          (*image)->columns,1,exception);
        if (q == (Quantum *) NULL)
          break;
        XReplaceRowColor(image,q,target,color);
        if (SyncCacheViewAuthenticPixels(image_view,exception) == MagickFalse)
          break;
      }
    }
  else
    {
      XReplaceColormapColor(image,target,color,exception);
    }
}

#endif
