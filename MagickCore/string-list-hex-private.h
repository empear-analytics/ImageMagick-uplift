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

  MagickCore private methods of string-list.c: the hex-dump list builder of
  StringToStrings, PadHexTextLine to HexTextList; included by that file only.
*/
#ifndef MAGICKCORE_STRING_LIST_HEX_PRIVATE_H
#define MAGICKCORE_STRING_LIST_HEX_PRIVATE_H

static char *PadHexTextLine(char *q,ssize_t j)
{
  for ( ; j <= CharsPerLine; j++)
  {
    *q++=' ';
    *q++=' ';
    if ((j % 0x04) == 0)
      *q++=' ';
  }
  return(q);
}

typedef struct _HexDigitsLine
{
  char
    *q;

  const char
    *p;

  size_t
    length;
} HexDigitsLine;

static char *FormatHexDigits(const HexDigitsLine *line)
{
  char
    *q = line->q;

  const char
    *const p = line->p;

  const size_t
    length = line->length;

  char
    hex_string[MagickPathExtent];

  ssize_t
    j;

  for (j=1; j <= (ssize_t) MagickMin(length,CharsPerLine); j++)
  {
    (void) FormatLocaleString(hex_string,MagickPathExtent,"%02x",*(p+j));
    (void) CopyMagickString(q,hex_string,MagickPathExtent);
    q+=(ptrdiff_t) 2;
    if ((j % 0x04) == 0)
      *q++=' ';
  }
  q=PadHexTextLine(q,j);
  return(q);
}

static char *FormatHexTextLine(char *q,const char **text)
{
  const char
    *p;

  size_t
    length;

  ssize_t
    j;

  p=(*text);
  length=strlen(p);
  {
    const HexDigitsLine line = { q, p, length };

    q=FormatHexDigits(&line);
  }
  *q++=' ';
  for (j=1; j <= (ssize_t) MagickMin(length,CharsPerLine); j++)
  {
    if (isprint((int) ((unsigned char) *p)) != 0)
      *q++=(*p);
    else
      *q++='-';
    p++;
  }
  *q='\0';
  *text=p;
  return(q);
}

static char **HexTextList(const char *text,size_t *lines)
{
  char
    **textlist,
    *q,
    *resized;

  const char
    *p;

  ssize_t
    i;

  /*
    Convert string to a HEX list.
  */
  *lines=(size_t) (strlen(text)/CharsPerLine)+1;
  textlist=(char **) AcquireQuantumMemory((size_t) *lines+1UL,
    sizeof(*textlist));
  if (textlist == (char **) NULL)
    return((char **) NULL);
  p=text;
  for (i=0; i < (ssize_t) *lines; i++)
  {
    textlist[i]=(char *) AcquireQuantumMemory(2UL*MagickPathExtent,
      sizeof(**textlist));
    if (textlist[i] == (char *) NULL)
      return(DestroyTextList(textlist,i));
    (void) FormatLocaleString(textlist[i],MagickPathExtent,"0x%08lx: ",
      (long) (CharsPerLine*i));
    q=FormatHexTextLine(textlist[i]+strlen(textlist[i]),&p);
    resized=(char *) ResizeQuantumMemory(textlist[i],(size_t) (q-textlist[i]+
      1),sizeof(**textlist));
    if (resized == (char *) NULL)
      {
        textlist[i]=(char *) NULL;
        return(DestroyTextList(textlist,i));
      }
    textlist[i]=resized;
  }
  return(textlist);
}

#endif
