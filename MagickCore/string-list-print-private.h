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

  MagickCore private methods of string-list.c: the line printers of
  PrintStringInfo, PadStringInfoHexLine to PrintStringInfoHexLine; included by
  that file only.
*/
#ifndef MAGICKCORE_STRING_LIST_PRINT_PRIVATE_H
#define MAGICKCORE_STRING_LIST_PRINT_PRIVATE_H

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

#endif
