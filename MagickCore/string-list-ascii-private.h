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

  MagickCore private methods of string-list.c: the plain-text list builder of
  StringToStrings, CountTextLines to AsciiTextList; included by that file
  only.
*/
#ifndef MAGICKCORE_STRING_LIST_ASCII_PRIVATE_H
#define MAGICKCORE_STRING_LIST_ASCII_PRIVATE_H

static size_t CountTextLines(const char *text)
{
  const char
    *p;

  size_t
    lines;

  lines=1;
  for (p=text; *p != '\0'; p++)
    if (*p == '\n')
      lines++;
  return(lines);
}

static char **DestroyTextList(char **textlist,const ssize_t count)
{
  ssize_t
    i;

  for (i=0; i < count; i++)
    textlist[i]=DestroyString(textlist[i]);
  textlist=(char **) RelinquishMagickMemory(textlist);
  return((char **) NULL);
}

static const char *FindTextLineEnd(const char *p)
{
  const char
    *q;

  for (q=p; *q != '\0'; q++)
    if ((*q == '\r') || (*q == '\n'))
      break;
  return(q);
}

typedef struct _TextListSource
{
  const char
    *text;

  size_t
    *lines;
} TextListSource;

static char **AsciiTextList(const TextListSource *source)
{
  const char
    *const text = source->text;

  size_t
    *const lines = source->lines;

  char
    **textlist;

  const char
    *p,
    *q;

  ssize_t
    i;

  /*
    Convert string to an ASCII list.
  */
  *lines=CountTextLines(text);
  textlist=(char **) AcquireQuantumMemory((size_t) *lines+1UL,
    sizeof(*textlist));
  if (textlist == (char **) NULL)
    return((char **) NULL);
  p=text;
  for (i=0; i < (ssize_t) *lines; i++)
  {
    q=FindTextLineEnd(p);
    textlist[i]=(char *) AcquireQuantumMemory((size_t) (q-p)+1,
      sizeof(**textlist));
    if (textlist[i] == (char *) NULL)
      return(DestroyTextList(textlist,i));
    (void) memcpy(textlist[i],p,(size_t) (q-p));
    textlist[i][q-p]='\0';
    if (*q == '\r')
      q++;
    p=q+1;
  }
  return(textlist);
}

#endif
