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

  MagickCore private methods of display-image.c: the crop command tables,
  CropContext and the crop pointer events, from CropCommands to
  XCropTrackPointer; included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_CROP_POINTER_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_CROP_POINTER_PRIVATE_H

static const ModeType
  CropCommands[] =
  {
    CropHelpCommand,
    CropDismissCommand
  },
  RectifyCommands[] =
  {
    RectifyCopyCommand,
    RectifyHelpCommand,
    RectifyDismissCommand
  };

typedef struct _CropContext
{
  Display
    *display;

  XResourceInfo
    *resource_info;

  XWindows
    *windows;

  ClipboardMode
    mode;

  const char
    *const *CropModeMenu;

  Cursor
    cursor;

  ExceptionInfo
    *exception;

  char
    *text;

  const char
    **RectifyModeMenu;
} CropContext;

static void XCropPointerCommand(const CropContext *context,
  const CropTargets *targets)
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
  id=XCommandWidget(context->display,context->windows,context->CropModeMenu,
    event);
  if (id < 0)
    return;
  switch (CropCommands[id])
  {
    case CropHelpCommand:
    {
      XShowCropHelp(context->display,context->resource_info,context->windows,
        context->mode);
      break;
    }
    case CropDismissCommand:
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

static void XCropPointerPress(const CropContext *context,
  const CropTargets *targets)
{
  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  RectangleInfo
    *const crop_info = targets->crop_info;

  if ((*event).xbutton.button != Button1)
    return;
  if ((*event).xbutton.window != context->windows->image.id)
    return;
  /*
    Note first corner of cropping rectangle-- exit loop.
  */
  (void) XCheckDefineCursor(context->display,context->windows->image.id,
    context->cursor);
  (*crop_info).x=(ssize_t) context->windows->image.x+(*event).xbutton.x;
  (*crop_info).y=(ssize_t) context->windows->image.y+(*event).xbutton.y;
  (*state)|=ExitState;
}

static void XCropPointerKey(const CropContext *context,
  const CropTargets *targets)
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
      XShowCropHelp(context->display,context->resource_info,context->windows,
        context->mode);
      break;
    }
    default:
    {
      (void) XBell(context->display,0);
      break;
    }
  }
}

static void XCropPointerEvent(const CropContext *context,
  const CropTargets *targets)
{
  XEvent
    *const event = targets->event;

  int
    *const x = targets->x,
    *const y = targets->y;

  RectangleInfo
    *const crop_info = targets->crop_info;

  switch ((*event).type)
  {
    case ButtonPress:
    {
      XCropPointerPress(context,targets);
      break;
    }
    case ButtonRelease:
      break;
    case Expose:
      break;
    case KeyPress:
    {
      XCropPointerKey(context,targets);
      break;
    }
    case MotionNotify:
    {
      if ((*event).xmotion.window != context->windows->image.id)
        break;
      /*
        Map and unmap Info widget as text cursor crosses its boundaries.
      */
      (*x)=(*event).xmotion.x;
      (*y)=(*event).xmotion.y;
      XTrackInfoWidget(context->display,context->windows,(*x),(*y));
      (*crop_info).x=(ssize_t) context->windows->image.x+(*x);
      (*crop_info).y=(ssize_t) context->windows->image.y+(*y);
      break;
    }
    default:
      break;
  }
}

static void XCropTrackPointer(const CropContext *context,
  const CropTargets *targets)
{
  XEvent
    *const event = targets->event;

  size_t
    *const state = targets->state;

  RectangleInfo
    *const crop_info = targets->crop_info;

  do
  {
    if (context->windows->info.mapped != MagickFalse)
      {
        /*
          Display pointer position.
        */
        (void) FormatLocaleString(context->text,MagickPathExtent," %+ld%+ld ",
          (long) (*crop_info).x,(long) (*crop_info).y);
        XInfoWidget(context->display,context->windows,context->text);
      }
    /*
      Wait for next event.
    */
    XScreenEvent(context->display,context->windows,event,context->exception);
    if ((*event).xany.window == context->windows->command.id)
      {
        XCropPointerCommand(context,targets);
        continue;
      }
    XCropPointerEvent(context,targets);
  } while (((*state) & ExitState) == 0);
}

#endif
