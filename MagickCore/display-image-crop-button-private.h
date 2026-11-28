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

  MagickCore private methods of display-image.c: the crop rectify command and
  the crop selection and button events, from XCropRectifyCommand to
  XCropButtonPress; included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_CROP_BUTTON_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_CROP_BUTTON_PRIVATE_H

static void XCropRectifyCommand(const CropCommandInput *command_input,
  XEvent *event,size_t *state)
{
  Display
    *const display = command_input->display;

  XResourceInfo
    *const resource_info = command_input->resource_info;

  XWindows
    *const windows = command_input->windows;

  const ClipboardMode
    mode = command_input->mode;

  const RectangleInfo
    highlight_info = command_input->highlight_info;

  const char
    **const RectifyModeMenu = command_input->RectifyModeMenu;

  const ModeType
    *const RectifyCommands = command_input->RectifyCommands;

  int
    id;

  /*
    Select a command from the Command widget.
  */
  (void) XSetFunction(display,windows->image.highlight_context,GXcopy);
  id=XCommandWidget(display,windows,RectifyModeMenu,event);
  (void) XSetFunction(display,windows->image.highlight_context,
    GXinvert);
  XHighlightRectangle(display,windows->image.id,
    windows->image.highlight_context,&highlight_info);
  if (id >= 0)
    switch (RectifyCommands[id])
    {
      case RectifyCopyCommand:
      {
        (*state)|=ExitState;
        break;
      }
      case RectifyHelpCommand:
      {
        (void) XSetFunction(display,windows->image.highlight_context,
          GXcopy);
        XShowCropHelp(display,resource_info,windows,mode);
        (void) XSetFunction(display,windows->image.highlight_context,
          GXinvert);
        break;
      }
      case RectifyDismissCommand:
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

typedef struct _CropEventInput
{
  Display
    *display;

  XWindows
    *windows;

  const XEvent
    *event;

  RectangleInfo
    highlight_info;

  const char
    *text;

  XResourceInfo
    *resource_info;

  ClipboardMode
    mode;
} CropEventInput;

static void XCropButtonRelease(const CropEventInput *event_input,
  const RectangleInfo crop_info)
{
  Display
    *const display = event_input->display;

  XWindows
    *const windows = event_input->windows;

  const XEvent
    *const event = event_input->event;

  const RectangleInfo
    highlight_info = event_input->highlight_info;

  if ((*event).xbutton.window == windows->pan.id)
    if ((highlight_info.x != crop_info.x-windows->image.x) ||
        (highlight_info.y != crop_info.y-windows->image.y))
      XHighlightRectangle(display,windows->image.id,
        windows->image.highlight_context,&highlight_info);
  (void) XSetSelectionOwner(display,XA_PRIMARY,windows->image.id,
    (*event).xbutton.time);
}

typedef struct _CropTargets
{
  int
    *x,
    *y;

  RectangleInfo
    *crop_info;

  size_t
    *state;

  XEvent
    *event;
} CropTargets;

static void XCropSelectionRequest(XEvent *event,const RectangleInfo crop_info,
  char *text)
{
  XSelectionEvent
    notify;

  XSelectionRequestEvent
    *request;

  /*
    Set primary selection.
  */
  (void) FormatLocaleString(text,MagickPathExtent,
    "%.17gx%.17g%+.20g%+.20g",(double) crop_info.width,(double)
    crop_info.height,(double) crop_info.x,(double) crop_info.y);
  request=(&((*event).xselectionrequest));
  (void) XChangeProperty(request->display,request->requestor,
    request->property,request->target,8,PropModeReplace,
    (unsigned char *) text,(int) strlen(text));
  notify.type=SelectionNotify;
  notify.display=request->display;
  notify.requestor=request->requestor;
  notify.selection=request->selection;
  notify.target=request->target;
  notify.time=request->time;
  if (request->property == None)
    notify.property=request->target;
  else
    notify.property=request->property;
  (void) XSendEvent(request->display,request->requestor,False,0,
    (XEvent *) &notify);
}

static void XCropMotion(const CropEventInput *event_input,
  const CropTargets *targets)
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
    *const crop_info = targets->crop_info;

  if ((*event).xmotion.window != windows->image.id)
    return;
  /*
    Map and unmap Info widget as text cursor crosses its boundaries.
  */
  (*x)=(*event).xmotion.x;
  (*y)=(*event).xmotion.y;
  XTrackInfoWidget(display,windows,(*x),(*y));
  (*crop_info).x=(ssize_t) windows->image.x+(*event).xmotion.x;
  (*crop_info).y=(ssize_t) windows->image.y+(*event).xmotion.y;
}

static void XCropExpose(const CropEventInput *event_input,XEvent *event)
{
  Display
    *const display = event_input->display;

  XWindows
    *const windows = event_input->windows;

  const RectangleInfo
    highlight_info = event_input->highlight_info;

  const char
    *const text = event_input->text;

  if (((*event).xexpose.window == windows->image.id) &&
      ((*event).xexpose.count == 0))
    {
      (*event).xexpose.x=(int) highlight_info.x;
      (*event).xexpose.y=(int) highlight_info.y;
      (*event).xexpose.width=(int) highlight_info.width;
      (*event).xexpose.height=(int) highlight_info.height;
      XRefreshWindow(display,&windows->image,event);
    }
  if (((*event).xexpose.window == windows->info.id) &&
      ((*event).xexpose.count == 0))
    XInfoWidget(display,windows,text);
}

static void XCropButtonPress(const CropEventInput *event_input,
  const CropTargets *targets)
{
  XWindows
    *const windows = event_input->windows;

  const XEvent
    *const event = event_input->event;

  int
    *const x = targets->x,
    *const y = targets->y;

  RectangleInfo
    *const crop_info = targets->crop_info;

  size_t
    *const state = targets->state;

  if ((*event).xbutton.button != Button1)
    return;
  if ((*event).xbutton.window != windows->image.id)
    return;
  (*x)=windows->image.x+(*event).xbutton.x;
  (*y)=windows->image.y+(*event).xbutton.y;
  if (IsNearTopLeftCorner((*x),(*y),(*crop_info)) != MagickFalse)
    {
      (*crop_info).x=(*crop_info).x+(ssize_t) (*crop_info).width;
      (*crop_info).y=(*crop_info).y+(ssize_t) (*crop_info).height;
      (*state)|=UpdateConfigurationState;
      return;
    }
  if (IsNearBottomLeftCorner((*x),(*y),(*crop_info)) != MagickFalse)
    {
      (*crop_info).x=((*crop_info).x+(int) (*crop_info).width);
      (*state)|=UpdateConfigurationState;
      return;
    }
  if (IsNearTopRightCorner((*x),(*y),(*crop_info)) != MagickFalse)
    {
      (*crop_info).y=((*crop_info).y+(ssize_t) (*crop_info).height);
      (*state)|=UpdateConfigurationState;
      return;
    }
  if (IsNearBottomRightCorner((*x),(*y),(*crop_info)) != MagickFalse)
    {
      (*state)|=UpdateConfigurationState;
      return;
    }
  XCropButtonRelease(event_input,(*crop_info));
}

#endif
