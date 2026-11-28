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

  MagickCore private methods of display-image.c: the annotate menu selections,
  from IsSelectionUnusable to XSelectAnnotateRotation; included by that file
  only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_MENU_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_MENU_PRIVATE_H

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

#endif
