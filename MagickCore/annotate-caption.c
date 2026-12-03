/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%            AAA   N   N  N   N   OOO   TTTTT   AAA   TTTTT  EEEEE            %
%           A   A  NN  N  NN  N  O   O    T    A   A    T    E                %
%           AAAAA  N N N  N N N  O   O    T    AAAAA    T    EEE              %
%           A   A  N  NN  N  NN  O   O    T    A   A    T    E                %
%           A   A  N   N  N   N   OOO     T    A   A    T    EEEEE            %
%                                                                             %
%                CCCC   AAA   PPPP   TTTTT  IIIII   OOO   N   N               %
%               C      A   A  P   P    T      I    O   O  NN  N               %
%               C      AAAAA  PPPP     T      I    O   O  N N N               %
%               C      A   A  P        T      I    O   O  N  NN               %
%                CCCC  A   A  P        T    IIIII   OOO   N   N               %
%                                                                             %
%                                                                             %
%                    MagickCore Caption Formatting Method                     %
%                                                                             %
%                              Software Design                                %
%                                   Cristy                                    %
%                                 July 1992                                   %
%                                                                             %
%                                                                             %
%  Copyright @ 1999 ImageMagick Studio LLC, a non-profit organization         %
%  dedicated to making software imaging solutions freely available.           %
%                                                                             %
%  You may not use this file except in compliance with the License.  You may  %
%  obtain a copy of the License at                                            %
%                                                                             %
%    https://imagemagick.org/license/                                         %
%                                                                             %
%  Unless required by applicable law or agreed to in writing, software        %
%  distributed under the License is distributed on an "AS IS" BASIS,          %
%  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.   %
%  See the License for the specific language governing permissions and        %
%  limitations under the License.                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% Digital Applications (www.digapp.com) contributed the stroked text algorithm.
% It was written by Leonard Rosenthol.
%
%
*/

/*
  Include declarations.
*/
#include "MagickCore/studio.h"
#include "MagickCore/annotate.h"
#include "MagickCore/annotate-private.h"
#include "MagickCore/attribute.h"
#include "MagickCore/cache-private.h"
#include "MagickCore/cache-view.h"
#include "MagickCore/channel.h"
#include "MagickCore/client.h"
#include "MagickCore/color.h"
#include "MagickCore/color-private.h"
#include "MagickCore/colorspace-private.h"
#include "MagickCore/composite.h"
#include "MagickCore/composite-private.h"
#include "MagickCore/constitute.h"
#include "MagickCore/draw.h"
#include "MagickCore/draw-private.h"
#include "MagickCore/enhance.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/gem.h"
#include "MagickCore/geometry.h"
#include "MagickCore/image-private.h"
#include "MagickCore/log.h"
#include "MagickCore/quantum.h"
#include "MagickCore/quantum-private.h"
#include "MagickCore/pixel-accessor.h"
#include "MagickCore/policy.h"
#include "MagickCore/property.h"
#include "MagickCore/resource_.h"
#include "MagickCore/semaphore.h"
#include "MagickCore/statistic.h"
#include "MagickCore/string_.h"
#include "MagickCore/token.h"
#include "MagickCore/token-private.h"
#include "MagickCore/transform.h"
#include "MagickCore/transform-private.h"
#include "MagickCore/type.h"
#include "MagickCore/utility.h"
#include "MagickCore/utility-private.h"
#include "MagickCore/xwindow.h"
#include "MagickCore/xwindow-private.h"
#include "coders/ghostscript-private.h"
#if defined(MAGICKCORE_FREETYPE_DELEGATE)
#if defined(__MINGW32__)
#  undef interface
#endif
#include <ft2build.h>
#if defined(FT_FREETYPE_H)
#  include FT_FREETYPE_H
#else
#  include <freetype/freetype.h>
#endif
#if defined(FT_GLYPH_H)
#  include FT_GLYPH_H
#else
#  include <freetype/ftglyph.h>
#endif
#if defined(FT_OUTLINE_H)
#  include FT_OUTLINE_H
#else
#  include <freetype/ftoutln.h>
#endif
#if defined(FT_BBOX_H)
#  include FT_BBOX_H
#else
#  include <freetype/ftbbox.h>
#endif
#if defined(FT_MODULE_H)
#  include FT_MODULE_H
#else
#  include <freetype/ftmodapi.h>
#endif
#endif
#if defined(MAGICKCORE_RAQM_DELEGATE)
#include <raqm.h>
#endif

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%  F o r m a t M a g i c k C a p t i o n                                      %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  FormatMagickCaption() formats a caption so that it fits within the image
%  width.  It returns the number of lines in the formatted caption.
%
%  The format of the FormatMagickCaption method is:
%
%      ssize_t FormatMagickCaption(Image *image,DrawInfo *draw_info,
%        const MagickBooleanType split,TypeMetric *metrics,char **caption,
%        ExceptionInfo *exception)
%
%  A description of each parameter follows.
%
%    o image:  The image.
%
%    o draw_info: the draw info.
%
%    o split: when no convenient line breaks-- insert newline.
%
%    o metrics: Return the font metrics in this structure.
%
%    o caption: the caption.
%
%    o exception: return any errors or warnings in this structure.
%
*/

static inline char *ReplaceSpaceWithNewline(char **caption,char *space)
{
  size_t
    octets;

  if ((caption == (char **) NULL) || (space == (char *) NULL))
    return((char *) NULL);
  octets=(size_t) GetUTFOctets(space);
  if (octets == 1)
    *space='\n';
  else
    {
      char
        *target;

      size_t
        length;

      ssize_t
        offset;

      length=strlen(*caption);
      *space='\n';
      offset=space-(*caption);
      if (offset >= 0)
        {
          target=AcquireString(*caption);
          (void) CopyMagickString(target,*caption,(size_t) offset+2);
          (void) ConcatenateMagickString(target,space+octets,length);
          (void) DestroyString(*caption);
          *caption=target;
          space=(*caption)+offset;
        }
    }
  return(space);
}

static inline MagickBooleanType IsBreakableSpace(const DrawInfo *draw_info,
  const int code)
{
  return(((draw_info->word_break != BreakWordBreakType) &&
    (IsUTFSpace(code) != MagickFalse) &&
    (IsNonBreakingUTFSpace(code) == MagickFalse)) ? MagickTrue : MagickFalse);
}

static inline char *ReplaceWideSpace(char **caption,char *p,
  const size_t width,const size_t columns)
{
  if (width > columns)
    p=ReplaceSpaceWithNewline(caption,p);
  return(p);
}

typedef struct _CaptionPosition
{
  char
    **caption,
    *p;
} CaptionPosition;

static inline char *InsertNewlineBeforeSpace(const CaptionPosition *position)
{
  char
    **const caption = position->caption,
    *p = position->p;

  ssize_t
    n;

  n=p-(*caption);
  if ((n > 0) && ((*caption)[n-1] != '\n'))
    {
      char
        *target;

      target=AcquireString(*caption);
      (void) CopyMagickString(target,*caption,(size_t) n+1);
      (void) ConcatenateMagickString(target,"\n",strlen(*caption)+1);
      (void) ConcatenateMagickString(target,p,strlen(*caption)+2);
      (void) DestroyString(*caption);
      *caption=target;
      p=(*caption)+n;
    }
  return(p);
}

static inline ssize_t CountCaptionNewlines(char *caption)
{
  char
    *p;

  ssize_t
    n;

  n=0;
  for (p=caption; GetUTFCode(p) != 0; p+=(ptrdiff_t) GetUTFOctets(p))
    if (GetUTFCode(p) == '\n')
      n++;
  return(n);
}

typedef struct _UTFCharacterCopy
{
  char
    *q;

  const char
    *p;
} UTFCharacterCopy;

static inline char *AppendUTFCharacter(const UTFCharacterCopy *copy)
{
  char
    *q = copy->q;

  const char
    *const p = copy->p;

  ssize_t
    i;

  for (i=0; i < (ssize_t) GetUTFOctets(p); i++)
    *q++=(*(p+i));
  return(q);
}

typedef struct _CaptionLineBreak
{
  char
    **caption,
    *p,
    *s;

  MagickBooleanType
    split;
} CaptionLineBreak;

static inline char *BreakCaptionLine(const CaptionLineBreak *line_break)
{
  char
    **const caption = line_break->caption,
    *p = line_break->p,
    *const s = line_break->s;

  const MagickBooleanType
    split = line_break->split;

  if (s != (char *) NULL)
    p=ReplaceSpaceWithNewline(caption,s);
  else
    if ((split != MagickFalse) || (GetUTFOctets(p) > 2))
      {
        /*
          No convenient line breaks-- insert newline.
        */
        {
          const CaptionPosition position = { caption, p };

          p=InsertNewlineBeforeSpace(&position);
        }
      }
  return(p);
}

MagickExport ssize_t FormatMagickCaption(Image *image,DrawInfo *draw_info,
  const MagickBooleanType split,TypeMetric *metrics,char **caption,
  ExceptionInfo *exception)
{
  char
    *p,
    *q,
    *s;

  MagickBooleanType
    status;

  size_t
    width;

  ssize_t
    n;

  q=draw_info->text;
  s=(char *) NULL;
  width=0;
  for (p=(*caption); GetUTFCode(p) != 0; p+=(ptrdiff_t) GetUTFOctets(p))
  {
    int
      code;

    code=GetUTFCode(p);
    if (code == '\n')
      {
        q=draw_info->text;
        continue;
      }
    if (IsBreakableSpace(draw_info,code) != MagickFalse)
      {
        p=ReplaceWideSpace(caption,p,width,image->columns);
        s=p;
      }
    {
      const UTFCharacterCopy copy = { q, p };

      q=AppendUTFCharacter(&copy);
    }
    *q='\0';
    status=GetTypeMetrics(image,draw_info,metrics,exception);
    if (status == MagickFalse)
      break;
    width=CastDoubleToSizeT(metrics->width+draw_info->stroke_width+0.5);
    if (width <= image->columns)
      continue;
    {
      const CaptionLineBreak line_break = { caption, p, s, split };

      p=BreakCaptionLine(&line_break);
    }
    q=draw_info->text;
    s=(char *) NULL;
  }
  n=CountCaptionNewlines(*caption);
  return(n);
}
