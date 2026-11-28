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

  MagickCore private methods of display-image.c: the annotate menus, the
  annotate context and the pointer events, from XSetPenPixelIndex to
  XAnnotatePointerEvent; included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_POINTER_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_POINTER_PRIVATE_H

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

#endif
