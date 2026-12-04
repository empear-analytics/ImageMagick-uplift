/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%                  SSSSS  TTTTT  RRRR   IIIII  N   N   GGGG                   %
%                  SS       T    R   R    I    NN  N  G                       %
%                   SSS     T    RRRR     I    N N N  G  GG                   %
%                     SS    T    R R      I    N  NN  G   G                   %
%                  SSSSS    T    R  R   IIIII  N   N   GGG                    %
%                                                                             %
%                         L      IIIII  SSSSS  TTTTT                          %
%                         L        I    SS       T                            %
%                         L        I     SSS     T                            %
%                         L        I       SS    T                            %
%                         LLLLL  IIIII  SSSSS    T                            %
%                                                                             %
%                                                                             %
%                  MagickCore String List and Print Methods                   %
%                                                                             %
%                             Software Design                                 %
%                                  Cristy                                     %
%                               August 2003                                   %
%                                                                             %
%                                                                             %
%  Copyright @ 1999 ImageMagick Studio LLC, a non-profit organization         %
%  dedicated to making software imaging solutions freely available.           %
%                                                                             %
%  You may not use this file except in compliance with the license.  You may  %
%  obtain a copy of the license at                                            %
%                                                                             %
%    https://imagemagick.org/license/                                         %
%                                                                             %
%  unless required by applicable law or agreed to in writing, software        %
%  distributed under the license is distributed on an "as is" basis,          %
%  without warranties or conditions of any kind, either express or implied.   %
%  See the license for the specific language governing permissions and        %
%  limitations under the license.                                             %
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
#include "MagickCore/blob-private.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/image-private.h"
#include "MagickCore/list.h"
#include "MagickCore/locale_.h"
#include "MagickCore/log.h"
#include "MagickCore/memory_.h"
#include "MagickCore/memory-private.h"
#include "MagickCore/nt-base-private.h"
#include "MagickCore/property.h"
#include "MagickCore/policy.h"
#include "MagickCore/resource_.h"
#include "MagickCore/resource-private.h"
#include "MagickCore/signature-private.h"
#include "MagickCore/string_.h"
#include "MagickCore/string-private.h"
#include "MagickCore/utility-private.h"

/*
  Define declarations.
*/
#define CharsPerLine  0x14

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   D e s t r o y S t r i n g L i s t                                         %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  DestroyStringList() zeros memory associated with a string list.
%
%  The format of the DestroyStringList method is:
%
%      char **DestroyStringList(char **list)
%
%  A description of each parameter follows:
%
%    o list: the string list.
%
*/
MagickExport char **DestroyStringList(char **list)
{
  ssize_t
    i;

  assert(list != (char **) NULL);
  for (i=0; list[i] != (char *) NULL; i++)
    list[i]=DestroyString(list[i]);
  list=(char **) RelinquishMagickMemory(list);
  return(list);
}

static void PadStringInfoHexLine(FILE *file,size_t j)
{
  /*
    Padding.
  */
  for ( ; j < CharsPerLine; j++)
  {
    (void) fputc(' ',file);
    (void) fputc(' ',file);
    if (((j+1) % 0x04) == 0)
      (void) fputc(' ',file);
  }
}

static void PrintStringInfoAsciiLine(FILE *file,
  const StringInfo *string_info,const unsigned char *p,const size_t i)
{
  size_t
    j;

  /*
    ASCII section.
  */
  for (j=0; j < MagickMin(string_info->length-i,CharsPerLine); j++)
  {
    unsigned char c = p[i+j];
    if (isprint((int) c) != 0)
      (void) fputc(c,file);
    else
      (void) fputc('-',file);
  }
}

static void PrintStringInfoHexLine(FILE *file,
  const StringInfo *string_info,const unsigned char *p,const size_t i)
{
  size_t
    j;

  (void) FormatLocaleFile(file,"0x%08lx: ",(unsigned long) i);
  for (j = 0; j < MagickMin(string_info->length-i, CharsPerLine); j++)
  {
    (void) FormatLocaleFile(file,"%02lx",(unsigned long) (p[i+j]) & 0xff);
    if (((j+1) % 0x04) == 0)
      (void) fputc(' ',file);
  }
  PadStringInfoHexLine(file,j);
  (void) fputc(' ',file);
  PrintStringInfoAsciiLine(file,string_info,p,i);
  (void) fputc('\n',file);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   P r i n t S t r i n g I n f o                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  PrintStringInfo() prints the string.
%
%  The format of the PrintStringInfo method is:
%
%      void PrintStringInfo(FILE *file,const char *id,
%        const StringInfo *string_info)
%
%  A description of each parameter follows:
%
%    o file: the file, typically stdout.
%
%    o id: the string id.
%
%    o string_info: the string info.
%
*/
typedef struct _StringInfoScan
{
  const StringInfo
    *string_info;

  const unsigned char
    *p;
} StringInfoScan;

static size_t FindUnprintableChar(const StringInfoScan *scan)
{
  const StringInfo
    *const string_info = scan->string_info;

  const unsigned char
    *const p = scan->p;

  size_t
    i;

  for (i=0; i < string_info->length; i++)
    if ((p[i] < 32) && (isspace((int)p[i]) == 0))
      break;
  return(i);
}

MagickExport void PrintStringInfo(FILE *file,const char *id,
  const StringInfo *string_info)
{
  const unsigned char
    *p;

  size_t
    i;

  /*
    Check if string is printable.
  */
  assert(id != (const char *) NULL);
  assert(string_info != (StringInfo *) NULL);
  assert(string_info->signature == MagickCoreSignature);
  p=(const unsigned char *) string_info->datum;
  {
    const StringInfoScan scan = { string_info, p };

    i=FindUnprintableChar(&scan);
  }
  (void) FormatLocaleFile(file,"%s(%.17g):\n",id,(double) string_info->length);
  if (i == string_info->length)
   {
     for (i = 0; i < string_info->length; i++)
       (void) fputc(p[i],file);
     (void) fputc('\n',file);
     return;
   }
  /*
    Convert string to a HEX list.
  */
  for (i=0; i < string_info->length; i+=CharsPerLine)
    PrintStringInfoHexLine(file,string_info,p,i);
}







/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%  S t r i n g T o L i s t                                                    %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  StringToList() converts a text string into a list by segmenting the text
%  string at each carriage return discovered.  The list is converted to HEX
%  characters if any control characters are discovered within the text string.
%
%  The format of the StringToList method is:
%
%      char **StringToList(const char *text)
%
%  A description of each parameter follows:
%
%    o text:  Specifies the string to segment into a list.
%
*/
MagickExport char **StringToList(const char *text)
{
  return(StringToStrings(text,(size_t *) NULL));
}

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

static MagickBooleanType IsPlainText(const char *text)
{
  const char
    *p;

  for (p=text; *p != '\0'; p++)
    if (((int) ((unsigned char) *p) < 32) &&
        (isspace((int) ((unsigned char) *p)) == 0))
      break;
  return(*p == '\0' ? MagickTrue : MagickFalse);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%  S t r i n g T o S t r i n g s                                              %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  StringToStrings() converts a text string into a list by segmenting the text
%  string at each carriage return discovered.  The list is converted to HEX
%  characters if any control characters are discovered within the text string.
%
%  The format of the StringToList method is:
%
%      char **StringToList(const char *text,size_t *lines)
%
%  A description of each parameter follows:
%
%    o text:  Specifies the string to segment into a list.
%
%    o count: Return value for the number of items in the list.
%
*/
MagickExport char **StringToStrings(const char *text,size_t *count)
{
  char
    **textlist;

  size_t
    lines;

  if (text == (char *) NULL)
    {
      if (count != (size_t *) NULL)
        *count=0;
      return((char **) NULL);
    }
  if (IsPlainText(text) != MagickFalse)
    {
      const TextListSource source = { text, &lines };

      textlist=AsciiTextList(&source);
    }
  else
    textlist=HexTextList(text,&lines);
  if (textlist == (char **) NULL)
    return((char **) NULL);
  if (count != (size_t *) NULL)
    *count=lines;
  textlist[lines]=(char *) NULL;
  return(textlist);
}
