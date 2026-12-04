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
%                      PPPP    AAA   RRRR   SSSSS  EEEEE                      %
%                      P   P  A   A  R   R  SS     E                          %
%                      PPPP   AAAAA  RRRR    SSS   EEE                        %
%                      P      A   A  R R       SS  E                          %
%                      P      A   A  R  R   SSSSS  EEEEE                      %
%                                                                             %
%                                                                             %
%                 MagickCore Geometry String Parsing Methods                  %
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

static inline MagickBooleanType IsGeometryHeightSeparator(const int c,
  const char *p)
{
  return((MagickBooleanType) ((c == 215) || (*p == 'x') || (*p == 'X') ||
    (*p == ':')));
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

static inline MagickBooleanType IsGeometrySign(char **p)
{
  return((MagickBooleanType) ((**p == '+') || (**p == '-')));
}

static void SkipGeometrySigns(char **p,MagickStatusType *flags,
  const MagickStatusType negative)
{
  while (IsGeometrySign(p) != MagickFalse)
  {
    if (**p == '-')
      *flags^=negative;  /* negate sign */
    (*p)++;
  }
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

typedef struct _GeometryMetaFlag
{
  int
    key;

  MagickStatusType
    flag;
} GeometryMetaFlag;

static const GeometryMetaFlag
  GeometryMetaFlags[] =
  {
    { '%', PercentValue },
    { '!', AspectValue },
    { '<', LessValue },
    { '>', GreaterValue },
    { '#', MaximumValue },
    { '^', MinimumValue },
    { '@', AreaValue }
  };

static inline MagickStatusType GetGeometryMetaFlag(const int c)
{
  size_t
    i;

  for (i=0; i < (sizeof(GeometryMetaFlags)/sizeof(*GeometryMetaFlags)); i++)
    if (GeometryMetaFlags[i].key == c)
      return(GeometryMetaFlags[i].flag);
  return(NoValue);
}

static const int
  GeometryAdvanceCharacters[] =
  {
    '-',
    ',',
    '+',
    '0',
    '1',
    '2',
    '3',
    '4',
    '5',
    '6',
    '7',
    '8',
    '9',
    215,
    'e',
    'E'
  };

static inline MagickBooleanType IsGeometryAdvanceCharacter(const int c)
{
  size_t
    i;

  for (i=0; i < (sizeof(GeometryAdvanceCharacters)/
       sizeof(*GeometryAdvanceCharacters)); i++)
    if (GeometryAdvanceCharacters[i] == c)
      return(MagickTrue);
  return(MagickFalse);
}

static void ParseGeometryXYOffsets(char **p,MagickStatusType *flags,
  ssize_t *x,ssize_t *y)
{
  if (IsGeometrySign(p) != MagickFalse)
    ParseGeometryXOffset(p,flags,x);
  if (IsGeometrySign(p) != MagickFalse)
    ParseGeometryYOffset(p,flags,y);
}

static MagickBooleanType SkipGeometrySeparator(const int c,char **p,
  MagickStatusType *flags)
{
  switch (c)
  {
    case '(':
    case ')':
    {
      (void) CopyMagickString(*p,*p+1,MagickPathExtent);
      break;
    }
    case 'x':
    case 'X':
    {
      (*flags)|=SeparatorValue;
      (*p)++;
      break;
    }
    case '.':
    {
      (*p)++;
      (*flags)|=DecimalValue;
      break;
    }
    case ':':
    {
      (*p)++;
      (*flags)|=AspectRatioValue;
      break;
    }
    default:
      return(MagickFalse);
  }
  return(MagickTrue);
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

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   P a r s e G e o m e t r y                                                 %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  ParseGeometry() parses a geometry specification and returns the sigma,
%  rho, xi, and psi values.  It also returns flags that indicates which
%  of the four values (sigma, rho, xi, psi) were located in the string, and
%  whether the xi or pi values are negative.
%
%  In addition, it reports if there are any of meta characters (%, !, <, >, @,
%  and ^) flags present. It does not report the location of the percentage
%  relative to the values.
%
%  Values may also be separated by commas, colons, or slashes, and offsets.
%  Chroma subsampling definitions have to be in the form of a:b:c.  Offsets may
%  be prefixed by multiple signs to make offset string substitutions easier to
%  handle from shell scripts.  For example: "-10-10", "-+10-+10", or "+-10+-10"
%  will generate negative offsets, while "+10+10", "++10++10", or "--10--10"
%  will generate positive offsets.
%
%  The format of the ParseGeometry method is:
%
%      MagickStatusType ParseGeometry(const char *geometry,
%        GeometryInfo *geometry_info)
%
%  A description of each parameter follows:
%
%    o geometry:  The geometry string (e.g. "100x100+10+10").
%
%    o geometry_info:  returns the parsed width/height/x/y in this structure.
%
*/
static inline MagickBooleanType IsGeometrySignCharacter(const char *p)
{
  return((MagickBooleanType) ((*p == '+') || (*p == '-')));
}

static inline MagickBooleanType IsGeometryOffsetPrefix(const char *p)
{
  return((MagickBooleanType) ((IsGeometrySignCharacter(p) != MagickFalse) ||
    (*p == ',') || (*p == '/') || (*p == ':')));
}

static inline MagickBooleanType IsGeometryOffsetSeparator(const char *p)
{
  return((MagickBooleanType) ((*p == ',') || (*p == '/') || (*p == ':')));
}

static inline MagickBooleanType IsGeometryRhoTerminator(const int c,
  const char *q)
{
  return((MagickBooleanType) ((IsGeometryHeightSeparator(c,q) != MagickFalse) ||
    (*q == ',') || (*q == '/') || (*q =='\0')));
}

static inline MagickBooleanType IsGeometrySigmaSeparator(const int c,
  const char *p)
{
  return((MagickBooleanType) ((IsGeometryHeightSeparator(c,p) != MagickFalse) ||
    (*p == ',') || (*p == '/')));
}

static inline MagickBooleanType IsGeometrySigmaParsable(const int c,
  const char *p,const char *q)
{
  return((MagickBooleanType) (((c != 215) && (*q != 'x') && (*q != 'X') &&
    (*q != ':')) || ((*p != '+') && (*p != '-'))));
}

static inline MagickBooleanType IsNegativeHeightGeometry(
  const MagickStatusType flags)
{
  return((MagickBooleanType) (((flags & RhoValue) != 0) &&
    ((flags & SigmaValue) == 0) && ((flags & XiValue) != 0) &&
    ((flags & XiNegative) != 0)));
}

static void NormalizeSamplingFactor(const MagickStatusType flags,
  GeometryInfo *geometry_info)
{
  /*
    Normalize sampling factor (e.g. 4:2:2 => 2x1).
  */
  if ((flags & SigmaValue) != 0)
    geometry_info->rho*=MagickSafeReciprocal(geometry_info->sigma);
  geometry_info->sigma=1.0;
  if (((flags & XiValue) != 0) && (geometry_info->xi == 0.0))
    geometry_info->sigma=2.0;
}

static MagickStatusType ShiftNegativeHeightToSigma(MagickStatusType flags,
  GeometryInfo *geometry_info)
{
  geometry_info->sigma=geometry_info->xi;
  geometry_info->xi=0.0;
  flags|=SigmaValue;
  flags&=(unsigned int) (~XiValue);
  return(flags);
}

static MagickStatusType ShiftNegativeHeight(MagickStatusType flags,
  GeometryInfo *geometry_info)
{
  if ((flags & PsiValue) == 0)
    {
      /*
        Support negative height values (e.g. 30x-20).
      */
      flags=ShiftNegativeHeightToSigma(flags,geometry_info);
    }
  else
    if ((flags & ChiValue) == 0)
      {
        /*
          Support negative height values (e.g. 30x-20+10).
        */
        geometry_info->sigma=geometry_info->xi;
        geometry_info->xi=geometry_info->psi;
        flags|=SigmaValue;
        flags|=XiValue;
        flags&=(unsigned int) (~PsiValue);
      }
    else
      {
        /*
          Support negative height values (e.g. 30x-20+10+10).
        */
        geometry_info->sigma=geometry_info->xi;
        geometry_info->xi=geometry_info->psi;
        geometry_info->psi=geometry_info->chi;
        flags|=SigmaValue;
        flags|=XiValue;
        flags|=PsiValue;
        flags&=(unsigned int) (~ChiValue);
      }
  return(flags);
}

static void SetPercentGeometryInfo(const MagickStatusType flags,
  GeometryInfo *geometry_info)
{
  if (((flags & SeparatorValue) == 0) && ((flags & SigmaValue) == 0))
    geometry_info->sigma=geometry_info->rho;
  if (((flags & SeparatorValue) != 0) && ((flags & RhoValue) == 0))
    geometry_info->rho=geometry_info->sigma;
}

static MagickBooleanType ParseGeometryOffsetValue(char **p,
  MagickStatusType *flags,const MagickStatusType negative,double *value)
{
  char
    *q;

  if (IsGeometryOffsetSeparator(*p) != MagickFalse)
    (*p)++;
  SkipGeometrySigns(p,flags,negative);
  q=(*p);
  *value=StringToDouble(*p,p);
  if (*p == q)
    return(MagickFalse);
  if ((*flags & negative) != 0)
    *value=(-(*value));
  return(MagickTrue);
}

static void SkipGeometryWhitespace(char **p)
{
  while (isspace((int) ((unsigned char) **p)) != 0)
    (*p)++;
}

static MagickStatusType ParseGeometryOffsets(char *p,MagickStatusType flags,
  GeometryInfo *geometry_info)
{
  double
    value;

  SkipGeometryWhitespace(&p);
  if (IsGeometryOffsetPrefix(p) == MagickFalse)
    return(flags);
  /*
    Parse xi value.
  */
  if (ParseGeometryOffsetValue(&p,&flags,XiNegative,&value) != MagickFalse)
    {
      flags|=XiValue;
      geometry_info->xi=value;
    }
  SkipGeometryWhitespace(&p);
  /*
    Parse psi value.
  */
  if ((IsGeometryOffsetPrefix(p) != MagickFalse) &&
      (ParseGeometryOffsetValue(&p,&flags,PsiNegative,&value) != MagickFalse))
    {
      flags|=PsiValue;
      geometry_info->psi=value;
    }
  SkipGeometryWhitespace(&p);
  /*
    Parse chi value.
  */
  if ((IsGeometryOffsetPrefix(p) != MagickFalse) &&
      (ParseGeometryOffsetValue(&p,&flags,ChiNegative,&value) != MagickFalse))
    {
      flags|=ChiValue;
      geometry_info->chi=value;
    }
  return(flags);
}

static MagickStatusType ParseGeometryRho(char **p,MagickStatusType flags,
  GeometryInfo *geometry_info)
{
  char
    *q;

  double
    value;

  int
    c;

  q=(*p);
  value=StringToDouble(*p,&q);
  if (LocaleNCompare(*p,"0x",2) == 0)
    (void) strtol(*p,&q,10);
  c=(int) ((unsigned char) *q);
  if (IsGeometryRhoTerminator(c,q) != MagickFalse)
    {
      /*
        Parse rho.
      */
      q=(*p);
      if (LocaleNCompare(*p,"0x",2) == 0)
        value=(double) strtol(*p,p,10);
      else
        value=StringToDouble(*p,p);
      if (*p != q)
        {
          flags|=RhoValue;
          geometry_info->rho=value;
        }
    }
  return(flags);
}

static MagickStatusType ParseGeometrySigmaValue(char **p,
  MagickStatusType flags,GeometryInfo *geometry_info)
{
  char
    *q;

  double
    value;

  q=(*p);
  value=StringToDouble(*p,p);
  if (*p != q)
    {
      flags|=SigmaValue;
      geometry_info->sigma=value;
    }
  return(flags);
}

static MagickStatusType ParseGeometrySigma(char **p,MagickStatusType flags,
  GeometryInfo *geometry_info)
{
  char
    *q;

  int
    c;

  q=(*p);
  c=(int) ((unsigned char) **p);
  if (IsGeometrySigmaSeparator(c,*p) != MagickFalse)
    {
      /*
        Parse sigma.
      */
      (*p)++;
      SkipGeometryWhitespace(p);
      c=(int) ((unsigned char) *q);
      if (IsGeometrySigmaParsable(c,*p,q) != MagickFalse)
        flags=ParseGeometrySigmaValue(p,flags,geometry_info);
    }
  return(flags);
}

static MagickStatusType ParseGeometryFields(char *p,
  const char *pedantic_geometry,MagickStatusType flags,
  GeometryInfo *geometry_info)
{
  flags=ParseGeometryRho(&p,flags,geometry_info);
  flags=ParseGeometrySigma(&p,flags,geometry_info);
  flags=ParseGeometryOffsets(p,flags,geometry_info);
  if (strchr(pedantic_geometry,':') != (char *) NULL)
    NormalizeSamplingFactor(flags,geometry_info);
  if (IsNegativeHeightGeometry(flags) != MagickFalse)
    flags=ShiftNegativeHeight(flags,geometry_info);
  if ((flags & PercentValue) != 0)
    SetPercentGeometryInfo(flags,geometry_info);
  return(flags);
}

static inline MagickBooleanType IsGeometryEmptyGroup(const int c,
  const char *p)
{
  return((MagickBooleanType) ((c == '(') && (*(p+1) == ')')));
}

static MagickBooleanType SkipGeometryCharacter(const int c,char **p,
  MagickStatusType *flags)
{
  MagickStatusType
    flag;

  flag=GetGeometryMetaFlag(c);
  if (flag != NoValue)
    {
      (*flags)|=flag;
      (void) CopyMagickString(*p,*p+1,MagickPathExtent);
    }
  else if (SkipGeometrySeparator(c,p,flags) == MagickFalse)
    return(MagickFalse);
  return(MagickTrue);
}

static MagickBooleanType TryStripGeometryInfo(char *pedantic_geometry,
  MagickStatusType *flags,MagickStatusType *result)
{
  char
    *p;

  int
    c;

  for (p=pedantic_geometry; *p != '\0'; )
  {
    c=(int) ((unsigned char) *p);
    if (isspace((int) ((unsigned char) c)) != 0)
      {
        (void) CopyMagickString(p,p+1,MagickPathExtent);
        continue;
      }
    if (IsGeometryEmptyGroup(c,p) != MagickFalse)
      {
        (*result)=(*flags);
        return(MagickTrue);
      }
    if ((IsGeometryAdvanceCharacter(c) != MagickFalse) || (c == '/'))
      {
        p++;
      }
    else if (SkipGeometryCharacter(c,&p,flags) == MagickFalse)
      {
        (*result)=NoValue;
        return(MagickTrue);
      }
  }
  return(MagickFalse);
}

static MagickStatusType FinishGeometryInfo(char *p,
  const char *pedantic_geometry,MagickStatusType flags,
  GeometryInfo *geometry_info)
{
  flags=ParseGeometryFields(p,pedantic_geometry,flags,geometry_info);
#include "MagickCore/geometry-parse-debug-private.h"
  return(flags);
}

static MagickStatusType SetGeometryCoordinate(MagickStatusType flags,
  const GeometryInfo *coordinate,GeometryInfo *geometry_info)
{
  geometry_info->rho=(*coordinate).rho;
  geometry_info->sigma=(*coordinate).sigma;
  geometry_info->xi=(*coordinate).xi;
  geometry_info->psi=(*coordinate).psi;
  flags|=RhoValue | SigmaValue | XiValue | PsiValue;
  return(flags);
}

MagickExport MagickStatusType ParseGeometry(const char *geometry,
  GeometryInfo *geometry_info)
{
  char
    *p,
    pedantic_geometry[MagickPathExtent];

  GeometryInfo
    coordinate;

  int
    c;

  MagickStatusType
    flags;

  /*
    Remove whitespaces meta characters from geometry specification.
  */
  assert(geometry_info != (GeometryInfo *) NULL);
  (void) memset(geometry_info,0,sizeof(*geometry_info));
  flags=NoValue;
  if ((geometry == (char *) NULL) || (*geometry == '\0'))
    return(flags);
  if (strlen(geometry) >= (MagickPathExtent-1))
    return(flags);
  c=MagickSscanf(geometry,"%lf%*[ ,]%lf%*[ ,]%lf%*[ ,]%lf",&coordinate.rho,
    &coordinate.sigma,&coordinate.xi,&coordinate.psi);
  if (c == 4)
    {
      /*
        Special case: coordinate (e.g. 0,0 255,255).
      */
      return(SetGeometryCoordinate(flags,&coordinate,geometry_info));
    }
  (void) CopyMagickString(pedantic_geometry,geometry,MagickPathExtent);
  if (TryStripGeometryInfo(pedantic_geometry,&flags,&flags) != MagickFalse)
    return(flags);
  /*
    Parse rho, sigma, xi, psi, and optionally chi.
  */
  p=pedantic_geometry;
  if (*p == '\0')
    return(flags);
  return(FinishGeometryInfo(p,pedantic_geometry,flags,geometry_info));
}
