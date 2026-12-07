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

  MagickCore private methods of locale.c: the locale configuration element
  scanners, AppendSubpathElement to SkipLocaleElement; included by that file
  only.
*/
#ifndef MAGICKCORE_LOCALE_LOAD_ELEMENT_PRIVATE_H
#define MAGICKCORE_LOCALE_LOAD_ELEMENT_PRIVATE_H

static void AppendSubpathElement(const char *keyword,char *token,char *tag)
{
  if (*(keyword+1) == '?')
    return;
  if (*(keyword+1) == '/')
    {
      ChopLocaleComponents(tag,1);
      if (*tag != '\0')
        (void) ConcatenateMagickString(tag,"/",MagickLocaleExtent);
      return;
    }
  token[strlen(token)-1]='\0';
  (void) CopyMagickString(token,token+1,MagickLocaleExtent);
  (void) ConcatenateMagickString(tag,token,MagickLocaleExtent);
  (void) ConcatenateMagickString(tag,"/",MagickLocaleExtent);
}

static const char *ReadMessageName(const char *q,const size_t extent,
  char *token,char *tag)
{
  char
    keyword[MagickLocaleExtent];

  while ((*token != '>') && (*q != '\0'))
  {
    (void) CopyMagickString(keyword,token,MagickLocaleExtent);
    (void) GetNextToken(q,&q,extent,token);
    if (*token != '=')
      continue;
    (void) GetNextToken(q,&q,extent,token);
    if (LocaleCompare(keyword,"name") == 0)
      {
        (void) ConcatenateMagickString(tag,token,MagickLocaleExtent);
        (void) ConcatenateMagickString(tag,"/",MagickLocaleExtent);
      }
  }
  return(q);
}

static const char *SkipLocaleAttributes(const char *q,const size_t extent,
  char *token)
{
  while ((*token != '>') && (*q != '\0'))
  {
    (void) GetNextToken(q,&q,extent,token);
    if (*token != '=')
      continue;
    (void) GetNextToken(q,&q,extent,token);
  }
  return(q);
}

static MagickBooleanType HandleStructuralElement(const char *keyword,char *tag)
{
  if ((LocaleCompare(keyword,"<localemap>") == 0) ||
      (LocaleCompare(keyword,"</localemap>") == 0))
    return(MagickTrue);
  if (LocaleCompare(keyword,"</locale>") == 0)
    ChopLocaleComponents(tag,1);
  else
    if (LocaleCompare(keyword,"</message>") == 0)
      ChopLocaleComponents(tag,2);
    else
      return(MagickFalse);
  (void) ConcatenateMagickString(tag,"/",MagickLocaleExtent);
  return(MagickTrue);
}

static MagickBooleanType NextIncludeFile(const char **q,const size_t extent,
  char *token,const char *locale)
{
  char
    keyword[MagickLocaleExtent];

  while (IsIncludeElementOpen(token,*q) != MagickFalse)
  {
    (void) CopyMagickString(keyword,token,MagickLocaleExtent);
    (void) GetNextToken(*q,q,extent,token);
    if (*token != '=')
      continue;
    (void) GetNextToken(*q,q,extent,token);
    if ((LocaleCompare(keyword,"locale") == 0) &&
        (LocaleCompare(locale,token) != 0))
      break;
    if (LocaleCompare(keyword,"file") == 0)
      return(MagickTrue);
  }
  return(MagickFalse);
}

static MagickBooleanType SkipLocaleElement(const char **q,
  const char *keyword,const size_t extent,char *token)
{
  if (LocaleNCompare(keyword,"<!DOCTYPE",9) == 0)
    {
      /*
        DOCTYPE element.
      */
      (*q)=SkipDoctypeElement((*q));
      return(MagickTrue);
    }
  if (LocaleNCompare(keyword,"<!--",4) == 0)
    {
      /*
        Comment element.
      */
      (*q)=SkipCommentElement((*q),extent,token);
      return(MagickTrue);
    }
  return(MagickFalse);
}

#endif
