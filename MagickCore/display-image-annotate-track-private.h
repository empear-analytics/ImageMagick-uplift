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

  MagickCore private methods of display-image.c: the annotate pointer tracking
  and text commands, from XAnnotateCommandBranch to XAnnotateTextPress;
  included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_TRACK_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_TRACK_PRIVATE_H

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

#endif
