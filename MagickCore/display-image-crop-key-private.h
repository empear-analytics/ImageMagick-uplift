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

  MagickCore private methods of display-image.c: the crop key help and key
  events, from XCropKeyHelp to XCropKeyPress; included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_CROP_KEY_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_CROP_KEY_PRIVATE_H

static void XCropKeyHelp(Display *display,XResourceInfo *resource_info,
  XWindows *windows,const ClipboardMode mode)
{
  (void) XSetFunction(display,windows->image.highlight_context,
    GXcopy);
  switch (mode)
  {
    case CopyMode:
    {
      {
        const XHelpView view = { display, resource_info, windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Image Copy",ImageCopyHelp);
      }
      break;
    }
    case CropMode:
    {
      {
        const XHelpView view = { display, resource_info, windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Image Cropg",ImageCropHelp);
      }
      break;
    }
    case CutMode:
    {
      {
        const XHelpView view = { display, resource_info, windows, MagickFalse };

        XTextViewHelp(&view,"Help Viewer - Image Cutg",ImageCutHelp);
      }
      break;
    }
  }
  (void) XSetFunction(display,windows->image.highlight_context,
    GXinvert);
}

static void XCropDownHelpKey(const CropEventInput *event_input,
  const CropTargets *targets,const KeySym key_symbol)
{
  Display
    *const display = event_input->display;

  XWindows
    *const windows = event_input->windows;

  XResourceInfo
    *const resource_info = event_input->resource_info;

  const ClipboardMode
    mode = event_input->mode;

  RectangleInfo
    *const crop_info = targets->crop_info;

  switch ((int) key_symbol)
  {
    case XK_Prior:
    case XK_Down:
    case XK_KP_Down:
    {
      (*crop_info).y++;
      break;
    }
    case XK_F1:
    case XK_Help:
    {
      XCropKeyHelp(display,resource_info,windows,mode);
      break;
    }
    default:
    {
      (void) XBell(display,0);
      break;
    }
  }
}

static void XCropUpRightKey(const CropEventInput *event_input,
  const CropTargets *targets,const KeySym key_symbol)
{
  RectangleInfo
    *const crop_info = targets->crop_info;

  switch ((int) key_symbol)
  {
    case XK_Up:
    case XK_KP_Up:
    case XK_Next:
    {
      (*crop_info).y--;
      break;
    }
    case XK_Right:
    case XK_KP_Right:
    {
      (*crop_info).x++;
      break;
    }
    default:
    {
      XCropDownHelpKey(event_input,targets,key_symbol);
      break;
    }
  }
}

static void XCropHomeLeftKey(const CropEventInput *event_input,
  const CropTargets *targets,const KeySym key_symbol)
{
  XWindows
    *const windows = event_input->windows;

  RectangleInfo
    *const crop_info = targets->crop_info;

  switch ((int) key_symbol)
  {
    case XK_Home:
    case XK_KP_Home:
    {
      (*crop_info).x=(ssize_t) (windows->image.width/2L-(*crop_info).width/
        2L);
      (*crop_info).y=(ssize_t) (windows->image.height/2L-(*crop_info).height/
        2L);
      break;
    }
    case XK_Left:
    case XK_KP_Left:
    {
      (*crop_info).x--;
      break;
    }
    default:
    {
      XCropUpRightKey(event_input,targets,key_symbol);
      break;
    }
  }
}

static void XCropKeyPress(const CropEventInput *event_input,XEvent *event,
  const CropTargets *targets)
{
  Display
    *const display = event_input->display;

  XWindows
    *const windows = event_input->windows;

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
      XCropHomeLeftKey(event_input,targets,key_symbol);
      break;
    }
  }
  (void) XSetSelectionOwner(display,XA_PRIMARY,windows->image.id,
    (*event).xkey.time);
}

#endif
