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

  MagickCore private glob match methods.
*/
#ifndef MAGICKCORE_TOKEN_GLOB_MATCH_PRIVATE_H
#define MAGICKCORE_TOKEN_GLOB_MATCH_PRIVATE_H

static MagickBooleanType GlobCharacterClass(
  const char *magick_restrict *expression,const char *magick_restrict *pattern,
  const int ecode)
{
  const char
    *p = (*pattern)+GetUTFOctets((*pattern)),
    *q = (*pattern)+GetUTFOctets((*pattern));

  MagickBooleanType
    matched = MagickFalse;

  if (ecode == 0)
    return(MagickFalse);
  while ((GetUTFCode(q) != 0) && (GetUTFCode(q) != ']'))
    q+=GetUTFOctets(q);
  if (GetUTFCode(q) == 0)
    return(MagickFalse);  /* malformed */
  matched=MatchCharacterClass(p,q,ecode);
  /*
    Skip consecutive '*'.
  */
  if (matched == MagickFalse)
    return(MagickFalse);
  (*pattern)=q+GetUTFOctets(q);  /* skip ']' */
  (*expression)+=GetUTFOctets((*expression));
  return(MagickTrue);
}

static inline MagickBooleanType IsGlobAlternativeEnd(const int code)
{
  return(((code == 0) || (code == ',') || (code == '}')) ? MagickTrue :
    MagickFalse);
}

static void ConsumeGlobRemainder(const char *magick_restrict expression,
  const char *q)
{
  const char
    *magick_restrict pattern;

  /*
    Consume rest of expression and pattern.
  */
  while (GetUTFCode(expression) != 0)
    expression+=GetUTFOctets(expression);
  pattern=q;
  while (GetUTFCode(pattern) != 0)
    pattern+=GetUTFOctets(pattern);
}

static inline MagickBooleanType IsGlobOctetCopyBlocked(const size_t octets,
  const size_t remaining)
{
  return(((octets == 0) || (octets >= remaining)) ? MagickTrue : MagickFalse);
}

typedef struct _GlobBraceInput
{
  const char
    *magick_restrict expression,
    *q;

  MagickBooleanType
    case_insensitive;

  size_t
    depth;
} GlobBraceInput;

static MagickBooleanType GlobBraceAlternatives(const GlobBraceInput *input,
  const char *magick_restrict pattern)
{
  const char
    *magick_restrict const expression = input->expression,
    *const q = input->q;

  const MagickBooleanType
    case_insensitive = input->case_insensitive;

  const size_t
    depth = input->depth;

  char
    *a,
    *alternative;

  size_t
    remaining = MagickPathExtent;

  alternative=AcquireString(pattern);
  a=alternative;
  while (1)
  {
    int
      code = GetUTFCode(pattern);

    size_t
      octets;

    if (IsGlobAlternativeEnd(code) != MagickFalse)
      {
        char
          *subpattern;

        MagickBooleanType
          match;

        /*
          Try alternative as a full sub-pattern.
        */
        *a='\0';
        subpattern=AcquireString(alternative);
        if (ConcatenateString(&subpattern,q) == MagickFalse)
          {
            subpattern=DestroyString(subpattern);
            alternative=DestroyString(alternative);
            return(MagickFalse);
          }
        match=GlobExpression_(expression,subpattern,case_insensitive,
          depth+1);
        subpattern=DestroyString(subpattern);
        if (match != MagickFalse)
          {
            ConsumeGlobRemainder(expression,q);
            alternative=DestroyString(alternative);
            return(MagickTrue);
          }
        /*
          Reset buffer for next alternative.
        */
        a=alternative;
        remaining=MagickPathExtent;
        if (code == ',')
          {
            pattern+=GetUTFOctets(pattern);  /* skip ',' */
            continue;
          }
        break;  /* '}' or end */
      }
    /*
      Copy UTF-8 sequence into alternative.
    */
    octets=GetUTFOctets(pattern);
    if (IsGlobOctetCopyBlocked(octets,remaining) != MagickFalse)
      break;
    (void) memcpy(a,pattern,octets);
    a+=octets;
    remaining-=octets;
    pattern+=octets;
  }
  alternative=DestroyString(alternative);
  return(MagickFalse);
}

static MagickBooleanType GlobBraceExpression(
  const char *magick_restrict expression,const char *magick_restrict pattern,
  const MagickBooleanType case_insensitive,const size_t depth)
{
  const char
    *p,
    *q;

  GlobBraceInput
    input;

  pattern+=GetUTFOctets(pattern);  /* Skip '{' */
  if (GetUTFCode(pattern) == 0)
    return(MagickFalse);
  /*
    End of brace expression: append remaining pattern.
  */
  p=FindGlobBraceEnd(pattern);
  if (GetUTFCode(p) != '}')
    return(MagickFalse);  /* malformed */
  q=p+GetUTFOctets(p);
  input.expression=expression;
  input.q=q;
  input.case_insensitive=case_insensitive;
  input.depth=depth;
  return(GlobBraceAlternatives(&input,pattern));
}

#endif
