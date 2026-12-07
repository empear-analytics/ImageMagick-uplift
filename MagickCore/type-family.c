/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%                         TTTTT  Y   Y  PPPP   EEEEE                          %
%                           T     Y Y   P   P  E                              %
%                           T      Y    PPPP   EEE                            %
%                           T      Y    P      E                              %
%                           T      Y    P      EEEEE                          %
%                                                                             %
%                  FFFFF   AAA   M   M  IIIII  L      Y   Y                   %
%                  F      A   A  MM MM    I    L       Y Y                    %
%                  FFF    AAAAA  M M M    I    L        Y                     %
%                  F      A   A  M   M    I    L        Y                     %
%                  F      A   A  M   M  IIIII  LLLLL    Y                     %
%                                                                             %
%                                                                             %
%                    MagickCore Type Family Lookup Methods                    %
%                                                                             %
%                              Software Design                                %
%                                   Cristy                                    %
%                                 May 2001                                    %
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
%
*/

/*
  Include declarations.
*/
#include "MagickCore/studio.h"
#include "MagickCore/blob.h"
#include "MagickCore/client.h"
#include "MagickCore/configure.h"
#include "MagickCore/draw.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/image-private.h"
#include "MagickCore/linked-list.h"
#include "MagickCore/log.h"
#include "MagickCore/memory_.h"
#include "MagickCore/memory-private.h"
#include "MagickCore/nt-feature.h"
#include "MagickCore/nt-base-private.h"
#include "MagickCore/option.h"
#include "MagickCore/semaphore.h"
#include "MagickCore/splay-tree.h"
#include "MagickCore/string_.h"
#include "MagickCore/string-private.h"
#include "MagickCore/type.h"
#include "MagickCore/type-private.h"
#include "MagickCore/type-cache-private.h"
#include "MagickCore/token.h"
#include "MagickCore/utility.h"
#include "MagickCore/utility-private.h"
#include "MagickCore/xml-tree.h"

/*
  Typedef declarations.
*/
typedef struct _TypeFaceRequest
{
  StyleType
    style;

  StretchType
    stretch;

  size_t
    weight;
} TypeFaceRequest;

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
+   G e t T y p e I n f o B y F a m i l y                                     %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  GetTypeInfoByFamily() searches the type list for the specified family and if
%  found returns attributes for that type.
%
%  Type substitution and scoring algorithm contributed by Bob Friesenhahn.
%
%  The format of the GetTypeInfoByFamily method is:
%
%      const TypeInfo *GetTypeInfoByFamily(const char *family,
%        const StyleType style,const StretchType stretch,
%        const size_t weight,ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o family: the type family.
%
%    o style: the type style.
%
%    o stretch: the type stretch.
%
%    o weight: the type weight.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static inline MagickBooleanType IsStyleMismatch(const TypeInfo *p,
  const StyleType style)
{
  return((MagickBooleanType) ((style != UndefinedStyle) &&
    (style != AnyStyle) && (p->style != style)));
}

static inline MagickBooleanType IsStretchMismatch(const TypeInfo *p,
  const StretchType stretch)
{
  return((MagickBooleanType) ((stretch != UndefinedStretch) &&
    (stretch != AnyStretch) && (p->stretch != stretch)));
}

static inline MagickBooleanType IsStyleMatch(const TypeInfo *p,
  const StyleType style)
{
  return((MagickBooleanType) ((style == UndefinedStyle) ||
    (style == AnyStyle) || (p->style == style)));
}

static inline MagickBooleanType IsSlantedStyleMatch(const TypeInfo *p,
  const StyleType style)
{
  return((((style == ItalicStyle) || (style == ObliqueStyle)) &&
    ((p->style == ItalicStyle) || (p->style == ObliqueStyle))) ?
    MagickTrue : MagickFalse);
}

static size_t GetTypeScore(const TypeInfo *p,const StyleType style,
  const StretchType stretch,const size_t font_weight)
{
  size_t
    score;

  ssize_t
    range;

  score=0;
  if (IsStyleMatch(p,style) != MagickFalse)
    score+=32;
  else
    if (IsSlantedStyleMatch(p,style) != MagickFalse)
      score+=25;
  score+=(size_t) ((16L*(800L-((ssize_t) MagickMax(MagickMin(font_weight,900),
    p->weight)-(ssize_t) MagickMin(MagickMin(font_weight,900),p->weight))))/
    800L);
  if ((stretch == UndefinedStretch) || (stretch == AnyStretch))
    score+=8;
  else
    {
      range=(ssize_t) UltraExpandedStretch-(ssize_t) NormalStretch;
      score+=(size_t) ((ssize_t) (8L*(range-((ssize_t) MagickMax(stretch,
        p->stretch)-(ssize_t) MagickMin(stretch,p->stretch))))/range);
    }
  return(score);
}

static MagickBooleanType IsFamilyMismatch(const char *name,const char *family)
{
  if (family == (const char *) NULL)
    return((MagickBooleanType) ((LocaleCompare(name,"arial") != 0) &&
      (LocaleCompare(name,"helvetica") != 0)));
  return((MagickBooleanType) (LocaleCompare(name,family) != 0));
}

static MagickBooleanType IsFamilyCandidate(const TypeInfo *p,
  const char *family)
{
  if (p->family == (char *) NULL)
    return(MagickFalse);
  if (IsFamilyMismatch(p->family,family) != MagickFalse)
    return(MagickFalse);
  return(MagickTrue);
}

static MagickBooleanType IsFaceMismatch(const TypeInfo *p,
  const StyleType style,const StretchType stretch,const size_t font_weight)
{
  if (IsStyleMismatch(p,style) != MagickFalse)
    return(MagickTrue);
  if (IsStretchMismatch(p,stretch) != MagickFalse)
    return(MagickTrue);
  return((MagickBooleanType) (p->weight != font_weight));
}

static const TypeInfo *GetExactTypeInfo(const char *family,
  const StyleType style,const StretchType stretch,const size_t font_weight)
{
  const TypeInfo
    *p,
    *type_info;

  LockSemaphoreInfo((*TypeSemaphoreReference()));
  ResetSplayTreeIterator((*TypeCacheReference()));
  type_info=(const TypeInfo *) NULL;
  p=(const TypeInfo *) GetNextValueInSplayTree((*TypeCacheReference()));
  while (p != (const TypeInfo *) NULL)
  {
    if (IsFamilyCandidate(p,family) == MagickFalse)
      {
        p=(const TypeInfo *) GetNextValueInSplayTree((*TypeCacheReference()));
        continue;
      }
    if (IsFaceMismatch(p,style,stretch,font_weight) != MagickFalse)
      {
        p=(const TypeInfo *) GetNextValueInSplayTree((*TypeCacheReference()));
        continue;
      }
    type_info=p;
    break;
  }
  UnlockSemaphoreInfo((*TypeSemaphoreReference()));
  return(type_info);
}

static const TypeInfo *GetBestFamilyTypeInfo(const char *family,
  const StyleType style,const StretchType stretch,const size_t font_weight)
{
  const TypeInfo
    *p,
    *type_info;

  size_t
    max_score,
    score;

  type_info=(const TypeInfo *) NULL;
  max_score=0;
  LockSemaphoreInfo((*TypeSemaphoreReference()));
  ResetSplayTreeIterator((*TypeCacheReference()));
  p=(const TypeInfo *) GetNextValueInSplayTree((*TypeCacheReference()));
  while (p != (const TypeInfo *) NULL)
  {
    if (IsFamilyCandidate(p,family) == MagickFalse)
      {
        p=(const TypeInfo *) GetNextValueInSplayTree((*TypeCacheReference()));
        continue;
      }
    score=GetTypeScore(p,style,stretch,font_weight);
    if (score > max_score)
      {
        max_score=score;
        type_info=p;
      }
    p=(const TypeInfo *) GetNextValueInSplayTree((*TypeCacheReference()));
  }
  UnlockSemaphoreInfo((*TypeSemaphoreReference()));
  return(type_info);
}

static const TypeInfo *GetFamilyTypeInfo(const char *family,
  const StyleType style,const StretchType stretch,const size_t font_weight)
{
  const TypeInfo
    *type_info;

  type_info=GetExactTypeInfo(family,style,stretch,font_weight);
  if (type_info != (const TypeInfo *) NULL)
    return(type_info);
  /*
    Check for types in the same family.
  */
  return(GetBestFamilyTypeInfo(family,style,stretch,font_weight));
}

static inline size_t GetDefaultFontWeight(const size_t weight)
{
  size_t
    font_weight;

  font_weight=(size_t) (weight == 0 ? 400 : weight);
  return(font_weight);
}

static const TypeInfo *GetSubstituteTypeInfo(const char *family,
  const TypeFaceRequest *face,ExceptionInfo *exception)
{
  typedef struct _Fontmap
  {
    const char
      name[17],
      substitute[10];
  } Fontmap;

  const TypeInfo
    *type_info;

  ssize_t
    i;

  static const Fontmap
    fontmap[] =
    {
      { "fixed", "courier" },
      { "modern","courier" },
      { "monotype corsiva", "courier" },
      { "news gothic", "helvetica" },
      { "system", "courier" },
      { "terminal", "courier" },
      { "wingdings", "symbol" }
    };

  type_info=(const TypeInfo *) NULL;
  for (i=0; i < (ssize_t) (sizeof(fontmap)/sizeof(fontmap[0])); i++)
  {
    if (IsFamilyMismatch(fontmap[i].name,family) != MagickFalse)
      continue;
    type_info=GetTypeInfoByFamily(fontmap[i].substitute,face->style,
      face->stretch,face->weight,exception);
    break;
  }
  return(type_info);
}

MagickExport const TypeInfo *GetTypeInfoByFamily(const char *family,
  const StyleType style,const StretchType stretch,const size_t weight,
  ExceptionInfo *exception)
{
  const TypeInfo
    *type_info;

  size_t
    font_weight;

  /*
    Check for an exact type match.
  */
  (void) GetTypeInfo("*",exception);
  if ((*TypeCacheReference()) == (SplayTreeInfo *) NULL)
    return((TypeInfo *) NULL);
  font_weight=GetDefaultFontWeight(weight);
  type_info=GetFamilyTypeInfo(family,style,stretch,font_weight);
  if (type_info != (const TypeInfo *) NULL)
    return(type_info);
  /*
    Check for table-based substitution match.
  */
  {
    const TypeFaceRequest
      face = { style, stretch, weight };

    type_info=GetSubstituteTypeInfo(family,&face,exception);
  }
  if (type_info != (const TypeInfo *) NULL)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),TypeWarning,
        "FontSubstitutionRequired","`%s'",type_info->family);
      return(type_info);
    }
  if (family != (const char *) NULL)
    type_info=GetTypeInfoByFamily((const char *) NULL,style,stretch,weight,
      exception);
  return(type_info);
}
