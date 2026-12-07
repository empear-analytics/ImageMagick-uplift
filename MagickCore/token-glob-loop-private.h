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

  MagickCore private glob pattern loop methods.
*/
#ifndef MAGICKCORE_TOKEN_GLOB_LOOP_PRIVATE_H
#define MAGICKCORE_TOKEN_GLOB_LOOP_PRIVATE_H

typedef struct _GlobStepTargets
{
  const char
    *magick_restrict *expression,
    *magick_restrict *pattern;
} GlobStepTargets;

typedef enum
{
  GlobStepAdvanced,
  GlobStepStar,
  GlobStepMismatch,
  GlobStepBrace
} GlobStepResult;

static GlobStepResult MatchGlobAnyStep(
  const char *magick_restrict *expression,const char *magick_restrict *pattern,
  const int ecode)
{
  if (ecode == 0)
    return(GlobStepMismatch);
  (*pattern)+=GetUTFOctets((*pattern));
  (*expression)+=GetUTFOctets((*expression));
  return(GlobStepAdvanced);
}

static GlobStepResult MatchGlobClassStep(
  const char *magick_restrict *expression,const char *magick_restrict *pattern,
  const int ecode)
{
  if (GlobCharacterClass(expression,pattern,ecode) == MagickFalse)
    return(GlobStepMismatch);
  return(GlobStepAdvanced);
}

static GlobStepResult MatchGlobLiteralStep(const GlobStepTargets *targets,
  const int ecode,const int pcode,const MagickBooleanType case_insensitive)
{
  const char
    *magick_restrict *expression = targets->expression,
    *magick_restrict *pattern = targets->pattern;

#if !defined(MAGICKCORE_WINDOWS_SUPPORT) || defined(__CYGWIN__)
  if (pcode == '\\')
    {
      (*pattern)+=GetUTFOctets((*pattern));
      if (GetUTFCode((*pattern)) == 0)
        return(GlobStepMismatch);
    }
#endif
  if (MatchGlobCharacter(ecode,pcode,case_insensitive) == MagickFalse)
    return(GlobStepMismatch);
  (*pattern)+=GetUTFOctets((*pattern));
  (*expression)+=GetUTFOctets((*expression));
  return(GlobStepAdvanced);
}

static GlobStepResult MatchGlobStep(const GlobStepTargets *targets,
  const int ecode,const int pcode,const MagickBooleanType case_insensitive)
{
  const char
    *magick_restrict *expression = targets->expression,
    *magick_restrict *pattern = targets->pattern;

  switch (pcode)
  {
    case '*':
      return(GlobStepStar);
    case '?':
      return(MatchGlobAnyStep(expression,pattern,ecode));
    case '[':
      return(MatchGlobClassStep(expression,pattern,ecode));
    case '{':
      return(GlobStepBrace);
    default:
      return(MatchGlobLiteralStep(targets,ecode,pcode,case_insensitive));
  }
}

static inline MagickBooleanType IsGlobExpressionExhausted(const int ecode,
  const int pcode)
{
  return(((ecode == 0) && (pcode != '*') && (pcode != '{')) ? MagickTrue :
    MagickFalse);
}

static MagickBooleanType MatchGlobPattern(
  const char *magick_restrict expression,const char *magick_restrict pattern,
  const MagickBooleanType case_insensitive,const size_t depth)
{
  const GlobStepTargets
    targets = { &expression, &pattern };

  while (GetUTFCode(pattern) != 0)
  {
    int
      ecode = GetUTFCode(expression),
      pcode = GetUTFCode(pattern);

    if (IsGlobExpressionExhausted(ecode,pcode) != MagickFalse)
      break;
    switch (MatchGlobStep(&targets,ecode,pcode,case_insensitive))
    {
      case GlobStepStar:
        return(GlobStar(expression,pattern,case_insensitive,depth));
      case GlobStepMismatch:
        return(MagickFalse);
      case GlobStepBrace:
        return(GlobBraceExpression(expression,pattern,case_insensitive,depth));
      default:
        break;
    }
  }
  return(GlobExpressionTail(expression,pattern));
}

#endif
