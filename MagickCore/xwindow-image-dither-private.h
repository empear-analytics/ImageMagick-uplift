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

  MagickCore private methods of xwindow-image.c: the dither loop, from
  SetDitherEntries to XDitherImage; included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_DITHER_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_DITHER_PRIVATE_H

static void SetDitherEntries(const XDitherTables tables)
{
  int
    x;

  for (x=0; x < 256; x++)
  {
    SetRedDitherEntry(&tables,x);
    SetGreenDitherEntry(&tables,x);
    SetBlueDitherEntry(&tables,x);
  }
}

static int AdvanceDitherColumn(int j)
{
  j++;
  if (j == 16)
    j=0;
  return(j);
}

typedef struct _XDitherSource
{
  Image
    *image;

  XImage
    *ximage;

  ExceptionInfo
    *exception;

  unsigned char
    *(*red_map)[16];

  unsigned char
    *(*green_map)[16];

  unsigned char
    *(*blue_map)[16];
} XDitherSource;

static void DitherXImagePixels(const XDitherSource *source)
{
  Image
    *const image = source->image;

  XImage
    *const ximage = source->ximage;

  ExceptionInfo
    *const exception = source->exception;

  unsigned char
    *(*const red_map)[16] = source->red_map;

  unsigned char
    *(*const green_map)[16] = source->green_map;

  unsigned char
    *(*const blue_map)[16] = source->blue_map;

  CacheView
    *image_view;

  char
    *q;

  const Quantum
    *p;

  int
    i,
    j,
    x,
    y;

  PixelInfo
    color;

  size_t
    pixel;

  unsigned int
    scanline_pad;

  /*
    Dither image.
  */
  scanline_pad=(unsigned int) (ximage->bytes_per_line-(int)
    ((ximage->width*ximage->bits_per_pixel) >> 3));
  i=0;
  j=0;
  q=ximage->data;
  image_view=AcquireVirtualCacheView(image,exception);
  for (y=0; y < (int) image->rows; y++)
  {
    p=GetCacheViewVirtualPixels(image_view,0,(ssize_t) y,image->columns,1,
      exception);
    if (p == (const Quantum *) NULL)
      break;
    for (x=0; x < (int) image->columns; x++)
    {
      color.red=(double) ClampToQuantum((double) (red_map[i][j][
        (int) ScaleQuantumToChar(GetPixelRed(image,p))] << 8));
      color.green=(double) ClampToQuantum((double) (green_map[i][j][
        (int) ScaleQuantumToChar(GetPixelGreen(image,p))] << 8));
      color.blue=(double) ClampToQuantum((double) (blue_map[i][j][
        (int) ScaleQuantumToChar(GetPixelBlue(image,p))] << 8));
      pixel=(size_t) (((size_t) color.red & 0xe0) |
        (((size_t) color.green & 0xe0) >> 3) |
        (((size_t) color.blue & 0xc0) >> 6));
      *q++=(char) pixel;
      p+=(ptrdiff_t) GetPixelChannels(image);
      j=AdvanceDitherColumn(j);
    }
    q+=(ptrdiff_t) scanline_pad;
    i++;
    if (i == 2)
      i=0;
  }
  image_view=DestroyCacheView(image_view);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+     X D i t h e r I m a g e                                                 %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XDitherImage() dithers the reference image as required by the HP Color
%  Recovery algorithm.  The color values are quantized to 3 bits of red and
%  green, and 2 bits of blue (3/3/2) and can be used as indices into a 8-bit X
%  standard colormap.
%
%  The format of the XDitherImage method is:
%
%      void XDitherImage(Image *image,XImage *ximage,ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o ximage: Specifies a pointer to a XImage structure;  returned from
%      XCreateImage.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static void XDitherImage(Image *image,XImage *ximage,ExceptionInfo *exception)
{
  static const short int
    dither_red[2][16]=
    {
      {-16,  4, -1, 11,-14,  6, -3,  9,-15,  5, -2, 10,-13,  7, -4,  8},
      { 15, -5,  0,-12, 13, -7,  2,-10, 14, -6,  1,-11, 12, -8,  3, -9}
    },
    dither_green[2][16]=
    {
      { 11,-15,  7, -3,  8,-14,  4, -2, 10,-16,  6, -4,  9,-13,  5, -1},
      {-12, 14, -8,  2, -9, 13, -5,  1,-11, 15, -7,  3,-10, 12, -6,  0}
    },
    dither_blue[2][16]=
    {
      { -3,  9,-13,  7, -1, 11,-15,  5, -4,  8,-14,  6, -2, 10,-16,  4},
      {  2,-10, 12, -8,  0,-12, 14, -6,  3, -9, 13, -7,  1,-11, 15, -5}
    };

  int
    i,
    j;

  unsigned char
    *blue_map[2][16],
    *green_map[2][16],
    *red_map[2][16];

  XDitherSource
    source;

  XDitherTables
    tables;

  /*
    Allocate and initialize dither maps.
  */
  AcquireDitherMaps(red_map,green_map,blue_map);
  /*
    Initialize dither tables.
  */
  for (i=0; i < 2; i++)
    for (j=0; j < 16; j++)
    {
      tables.i=i;
      tables.j=j;
      tables.dither_red=dither_red;
      tables.red_map=red_map;
      tables.dither_green=dither_green;
      tables.green_map=green_map;
      tables.dither_blue=dither_blue;
      tables.blue_map=blue_map;
      SetDitherEntries(tables);
    }
  source.image=image;
  source.ximage=ximage;
  source.exception=exception;
  source.red_map=red_map;
  source.green_map=green_map;
  source.blue_map=blue_map;
  DitherXImagePixels(&source);
  /*
    Free allocated memory.
  */
  RelinquishDitherMaps(red_map,green_map,blue_map);
}

#endif
