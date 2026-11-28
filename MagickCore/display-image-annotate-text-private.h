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

  MagickCore private methods of display-image.c: the annotate text-line
  editing, from XRedrawTextLines to XModifyKeySymbol; included by that file
  only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_TEXT_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_TEXT_PRIVATE_H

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

#endif
