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

  MagickCore private methods of xwindow-image.c: the XDitherImage tables and
  maps, from XDitherTables to RelinquishDitherMaps; included by that file
  only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_DITHER_MAPS_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_DITHER_MAPS_PRIVATE_H

typedef struct _XDitherTables
{
  int
    i,
    j;

  const short
    (*dither_red)[16];

  unsigned char
    *(*red_map)[16];

  const short
    (*dither_green)[16];

  unsigned char
    *(*green_map)[16];

  const short
    (*dither_blue)[16];

  unsigned char
    *(*blue_map)[16];
} XDitherTables;

static void SetRedDitherEntry(const XDitherTables *tables,const int x)
{
  const int
    i = tables->i,
    j = tables->j;

  const short
    (*dither_red)[16] = tables->dither_red;

  unsigned char
    *(*red_map)[16] = tables->red_map;

  int
    value;

  value=x-16;
  if (x < 48)
    value=x/2+8;
  value+=dither_red[i][j];
  red_map[i][j][x]=(unsigned char)
    ((value < 0) ? 0 : (value > 255) ? 255 : value);
}

static void SetGreenDitherEntry(const XDitherTables *tables,const int x)
{
  const int
    i = tables->i,
    j = tables->j;

  const short
    (*dither_green)[16] = tables->dither_green;

  unsigned char
    *(*green_map)[16] = tables->green_map;

  int
    value;

  value=x-16;
  if (x < 48)
    value=x/2+8;
  value+=dither_green[i][j];
  green_map[i][j][x]=(unsigned char)
    ((value < 0) ? 0 : (value > 255) ? 255 : value);
}

static void SetBlueDitherEntry(const XDitherTables *tables,const int x)
{
  const int
    i = tables->i,
    j = tables->j;

  const short
    (*dither_blue)[16] = tables->dither_blue;

  unsigned char
    *(*blue_map)[16] = tables->blue_map;

  int
    value;

  value=x-32;
  if (x < 112)
    value=x/2+24;
  value+=(int) (dither_blue[i][j] << 1);
  blue_map[i][j][x]=(unsigned char)
    ((value < 0) ? 0 : (value > 255) ? 255 : value);
}

static void AcquireDitherMaps(unsigned char *red_map[2][16],
  unsigned char *green_map[2][16],unsigned char *blue_map[2][16])
{
  int
    i,
    j;

  for (i=0; i < 2; i++)
    for (j=0; j < 16; j++)
    {
      red_map[i][j]=(unsigned char *) AcquireCriticalMemory(256UL*
        sizeof(*red_map));
      green_map[i][j]=(unsigned char *) AcquireCriticalMemory(256UL*
        sizeof(*green_map));
      blue_map[i][j]=(unsigned char *) AcquireCriticalMemory(256UL*
        sizeof(*blue_map));
    }
}

static void RelinquishDitherMaps(unsigned char *red_map[2][16],
  unsigned char *green_map[2][16],unsigned char *blue_map[2][16])
{
  int
    i,
    j;

  for (i=0; i < 2; i++)
    for (j=0; j < 16; j++)
    {
      green_map[i][j]=(unsigned char *) RelinquishMagickMemory(green_map[i][j]);
      blue_map[i][j]=(unsigned char *) RelinquishMagickMemory(blue_map[i][j]);
      red_map[i][j]=(unsigned char *) RelinquishMagickMemory(red_map[i][j]);
    }
}

#endif
