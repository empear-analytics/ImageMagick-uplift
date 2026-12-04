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

  MagickCore private methods of log.c: the log configuration scanner helpers,
  IsIncludeElementOpen to IsIncludeFileAttribute; included by
  log-load-private.h only, inside its !MAGICKCORE_ZERO_CONFIGURATION_SUPPORT
  conditional.
*/
#ifndef MAGICKCORE_LOG_LOAD_SCAN_PRIVATE_H
#define MAGICKCORE_LOG_LOAD_SCAN_PRIVATE_H

static inline MagickBooleanType IsIncludeElementOpen(const char *token,
  const char *q)
{
  return((((*token != '/') && (*(token+1) != '>')) && (*q != '\0')) ?
    MagickTrue : MagickFalse);
}

static const char *SkipQuotedText(const char *q)
{
  const char
    quote = (*q),
    *p = q+1;

  /*
    Return the last character of the quoted text: the closing quote, or the
    last character of the string if the quote is not closed.
  */
  while ((*p != '\0') && (*p != quote))
    p++;
  return(*p == '\0' ? p-1 : p);
}

static const char *SkipDoctypeElement(const char *q)
{
  int
    bracket_depth = 0;

  while (*q != '\0')
  {
    if (strchr("\"'",*q) != (char *) NULL)
      q=SkipQuotedText(q);
    else if (*q == '[')
      bracket_depth++;
    else if ((*q == ']') && (bracket_depth > 0))
      bracket_depth--;
    else if ((*q == '>') && (bracket_depth == 0))
      return(q+1);   /* consume final '>' */
    q++;
  }
  return(q);
}

static const char *SkipCommentElement(const char *q,const size_t extent,
  char *token)
{
  while ((LocaleNCompare(q,"->",2) != 0) && (*q != '\0'))
    (void) GetNextToken(q,&q,extent,token);
  return(q);
}

static MagickBooleanType IsIncludeFileAttribute(const char **q,
  const size_t extent,char *keyword,char *token)
{
  (void) CopyMagickString(keyword,token,MagickPathExtent);
  (void) GetNextToken(*q,q,extent,token);
  if (*token != '=')
    return(MagickFalse);
  (void) GetNextToken(*q,q,extent,token);
  return(LocaleCompare(keyword,"file") == 0 ? MagickTrue : MagickFalse);
}

#endif
