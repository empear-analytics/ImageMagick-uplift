/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%            GGGG  EEEEE   OOO   M   M  EEEEE  TTTTT  RRRR   Y   Y            %
%           G      E      O   O  MM MM  E        T    R   R   Y Y             %
%           G  GG  EEE    O   O  M M M  EEE      T    RRRR     Y              %
%           G   G  E      O   O  M   M  E        T    R R      Y              %
%            GGG   EEEEE   OOO   M   M  EEEEE    T    R  R     Y              %
%                                                                             %
%                              GGGG  EEEEE  TTTTT                             %
%                             G      E        T                               %
%                             G  GG  EEE      T                               %
%                             G   G  E        T                               %
%                              GGG   EEEEE    T                               %
%                                                                             %
%                                                                             %
%                       MagickCore Geometry Get Methods                       %
%                                                                             %
%                             Software Design                                 %
%                                  Cristy                                     %
%  Copyright 1999 ImageMagick Studio LLC, a non-profit organization           %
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
%
*/

/*
  Include declarations.
*/
#include "MagickCore/studio.h"
#include "MagickCore/constitute.h"
#include "MagickCore/draw.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/geometry.h"
#include "MagickCore/geometry-private.h"
#include "MagickCore/image-private.h"
#include "MagickCore/memory_.h"
#include "MagickCore/pixel-accessor.h"
#include "MagickCore/string_.h"
#include "MagickCore/string-private.h"
#include "MagickCore/token.h"
#include "MagickCore/geometry-parse-private.h"

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   G e t G e o m e t r y                                                     %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  GetGeometry() parses a geometry specification and returns the width,
%  height, x, and y values.  It also returns flags that indicates which
%  of the four values (width, height, x, y) were located in the string, and
%  whether the x or y values are negative.  In addition, there are flags to
%  report any meta characters (%, !, <, or >).
%
%  The value must form a proper geometry style specification of WxH+X+Y
%  of integers only, and values can not be separated by comma, colon, or
%  slash characters.  See ParseGeometry() below.
%
%  Offsets may be prefixed by multiple signs to make offset string
%  substitutions easier to handle from shell scripts.
%  For example: "-10-10", "-+10-+10", or "+-10+-10" will generate negative
%  offsets, while "+10+10", "++10++10", or "--10--10" will generate positive
%  offsets.
%
%  The format of the GetGeometry method is:
%
%      MagickStatusType GetGeometry(const char *geometry,ssize_t *x,ssize_t *y,
%        size_t *width,size_t *height)
%
%  A description of each parameter follows:
%
%    o geometry:  The geometry.
%
%    o x,y:  The x and y offset as determined by the geometry specification.
%
%    o width,height:  The width and height as determined by the geometry
%      specification.
%
*/
static inline MagickBooleanType IsGeometryWidthTerminator(const int c,
  const char *q)
{
  return((MagickBooleanType) ((c == 215) || (*q == 'x') || (*q == 'X') ||
    (*q == ':') || (*q == '\0')));
}

static inline MagickBooleanType IsGeometryHeightOnly(
  const MagickStatusType flags,const size_t *width,const size_t *height)
{
  return((MagickBooleanType) (((flags & SeparatorValue) != 0) &&
    ((flags & WidthValue) == 0) && (height != (size_t *) NULL) &&
    (width != (size_t *) NULL)));
}

static MagickStatusType SetPercentGeometryHeight(MagickStatusType flags,
  size_t *width,size_t *height)
{
  if ((height != (size_t *) NULL) && (width != (size_t *) NULL))
    *height=(*width);
  flags|=HeightValue;
  return(flags);
}

static MagickStatusType SetPercentGeometrySize(MagickStatusType flags,
  size_t *width,size_t *height)
{
  if (((flags & SeparatorValue) == 0) && ((flags & HeightValue) == 0))
    flags=SetPercentGeometryHeight(flags,width,height);
  if (IsGeometryHeightOnly(flags,width,height) != MagickFalse)
    *width=(*height);
  return(flags);
}

typedef struct _GeometryOffsetOrder
{
  MagickStatusType
    negative,
    value;
} GeometryOffsetOrder;

static void ParseGeometryAxisOffset(char **p,MagickStatusType *flags,
  ssize_t *x,const GeometryOffsetOrder *order)
{
  char
    *q;

  /*
    Parse x value.
  */
  SkipGeometrySigns(p,flags,order->negative);
  q=(*p);
  if (x != (ssize_t *) NULL)
    *x=CastDoubleToSsizeT(StringToDouble(*p,p));
  if (*p != q)
    {
      *flags|=order->value;
      if (((*flags & order->negative) != 0) && (x != (ssize_t *) NULL))
        *x=CastDoubleToSsizeT(-1.0**x);
    }
}

static void ParseGeometryXOffset(char **p,MagickStatusType *flags,ssize_t *x)
{
  const GeometryOffsetOrder
    order = { XNegative, XValue };

  ParseGeometryAxisOffset(p,flags,x,&order);
}

static MagickStatusType ParseGeometryWidth(char **p,MagickStatusType flags,
  size_t *width)
{
  char
    *q;

  double
    value;

  int
    c;

  q=(*p);
  value=StringToDouble(*p,&q);
  (void) value;
  if (LocaleNCompare(*p,"0x",2) == 0)
    value=(double) strtol(*p,&q,10);
  if (IsGeometrySign(p) != MagickFalse)
    return(flags);
  c=(int) ((unsigned char) *q);
  if (IsGeometryWidthTerminator(c,q) == MagickFalse)
    return(flags);
  /*
    Parse width.
  */
  q=(*p);
  if (width != (size_t *) NULL)
    {
      if (LocaleNCompare(*p,"0x",2) == 0)
        *width=(size_t) strtol(*p,p,10);
      else
        *width=CastDoubleToSizeT(StringToDouble(*p,p)+0.5);
    }
  if (*p != q)
    flags|=WidthValue;
  return(flags);
}

static MagickStatusType ParseGeometryHeightValue(char **p,
  MagickStatusType flags,size_t *height)
{
  char
    *q;

  q=(*p);
  if (height != (size_t *) NULL)
    *height=CastDoubleToSizeT(StringToDouble(*p,p)+0.5);
  if (*p != q)
    flags|=HeightValue;
  return(flags);
}

static MagickStatusType ParseGeometryHeight(char **p,MagickStatusType flags,
  size_t *height)
{
  int
    c;

  if (IsGeometrySign(p) != MagickFalse)
    return(flags);
  c=(int) ((unsigned char) **p);
  if (IsGeometryHeightSeparator(c,*p) == MagickFalse)
    return(flags);
  (*p)++;
  if (IsGeometrySign(p) != MagickFalse)
    return(flags);
  /*
    Parse height.
  */
  return(ParseGeometryHeightValue(p,flags,height));
}

static void ParseGeometryYOffset(char **p,MagickStatusType *flags,ssize_t *y)
{
  const GeometryOffsetOrder
    order = { YNegative, YValue };

  ParseGeometryAxisOffset(p,flags,y,&order);
}

static void ParseGeometryXYOffsets(char **p,MagickStatusType *flags,
  ssize_t *x,ssize_t *y)
{
  if (IsGeometrySign(p) != MagickFalse)
    ParseGeometryXOffset(p,flags,x);
  if (IsGeometrySign(p) != MagickFalse)
    ParseGeometryYOffset(p,flags,y);
}

static MagickBooleanType StripGeometry(char *pedantic_geometry,
  MagickStatusType *flags)
{
  char
    *p;

  int
    c;

  MagickStatusType
    flag;

  for (p=pedantic_geometry; *p != '\0'; )
  {
    if (isspace((int) ((unsigned char) *p)) != 0)
      {
        (void) CopyMagickString(p,p+1,MagickPathExtent);
        continue;
      }
    c=(int) *p;
    if (IsGeometryAdvanceCharacter(c) != MagickFalse)
      {
        p++;
        continue;
      }
    flag=GetGeometryMetaFlag(c);
    if (flag != NoValue)
      {
        (*flags)|=flag;
        (void) CopyMagickString(p,p+1,MagickPathExtent);
      }
    else if (SkipGeometrySeparator(c,&p,flags) == MagickFalse)
      return(MagickFalse);
  }
  return(MagickTrue);
}

static MagickStatusType FinishGeometryFlags(MagickStatusType flags,
  size_t *width,size_t *height)
{
  if ((flags & PercentValue) != 0)
    flags=SetPercentGeometrySize(flags,width,height);
#include "MagickCore/geometry-parse-get-debug-private.h"
  return(flags);
}

MagickExport MagickStatusType GetGeometry(const char *geometry,ssize_t *x,
  ssize_t *y,size_t *width,size_t *height)
{
  char
    *p,
    pedantic_geometry[MagickPathExtent];

  MagickStatusType
    flags;

  /*
    Remove whitespace and meta characters from geometry specification.
  */
  flags=NoValue;
  if ((geometry == (char *) NULL) || (*geometry == '\0'))
    return(flags);
  if (strlen(geometry) >= (MagickPathExtent-1))
    return(flags);
  (void) CopyMagickString(pedantic_geometry,geometry,MagickPathExtent);
  if (StripGeometry(pedantic_geometry,&flags) == MagickFalse)
    return(flags);
  /*
    Parse width, height, x, and y.
  */
  p=pedantic_geometry;
  if (*p == '\0')
    return(flags);
  flags=ParseGeometryWidth(&p,flags,width);
  flags=ParseGeometryHeight(&p,flags,height);
  ParseGeometryXYOffsets(&p,&flags,x,y);
  return(FinishGeometryFlags(flags,width,height));
}
