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

  MagickCore private methods of display-image.c: the annotate key presses, the
  selection paste and the box colour index, from XTypeTextKey to
  XSetBoxPixelIndex; included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_KEY_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_ANNOTATE_KEY_PRIVATE_H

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

#endif
