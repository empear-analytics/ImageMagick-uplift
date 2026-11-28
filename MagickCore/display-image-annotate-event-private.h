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

  MagickCore private methods of display-image.c: the annotate text events,
  from XAnnotateTextKeyEvent to AnnotateRenderInput; included by that file
  only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_EVENT_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_EVENT_PRIVATE_H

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

#endif
