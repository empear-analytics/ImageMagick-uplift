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

  MagickCore private geometry parsing methods.
*/
#ifndef MAGICKCORE_GEOMETRY_PARSE_PRIVATE_H
#define MAGICKCORE_GEOMETRY_PARSE_PRIVATE_H

#include "MagickCore/geometry.h"
#include "MagickCore/string_.h"

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline MagickBooleanType IsGeometryHeightSeparator(const int c,
  const char *p)
{
  return((MagickBooleanType) ((c == 215) || (*p == 'x') || (*p == 'X') ||
    (*p == ':')));
}

static inline MagickBooleanType IsGeometrySign(char **p)
{
  return((MagickBooleanType) ((**p == '+') || (**p == '-')));
}

static inline void SkipGeometrySigns(char **p,MagickStatusType *flags,
  const MagickStatusType negative)
{
  while (IsGeometrySign(p) != MagickFalse)
  {
    if (**p == '-')
      *flags^=negative;  /* negate sign */
    (*p)++;
  }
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

static inline MagickBooleanType SkipGeometrySeparator(const int c,char **p,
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

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
