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

  MagickCore private methods of xwindow-image.c: the XMakeMagnifyImage
  bit-row magnifiers, from MagnifyBitRows to XSetMagnifyWindowName; included
  by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_MAGNIFY_BIT_ROWS_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_MAGNIFY_BIT_ROWS_PRIVATE_H

typedef struct _MagnifyBitRows
{
  unsigned int
    height,
    magnify;

  XImage
    *ximage;

  int
    x,
    y;

  unsigned int
    width,
    scanline_pad;

  unsigned char
    background,
    foreground,
    *q;
} MagnifyBitRows;

static void MagnifyBitRowsLSB(const MagnifyBitRows *bit_rows)
{
  XImage
    *const ximage = bit_rows->ximage;

  const int
    x = bit_rows->x;

  const unsigned char
    background = bit_rows->background,
    foreground = bit_rows->foreground;

  const unsigned int
    height = bit_rows->height,
    magnify = bit_rows->magnify,
    scanline_pad = bit_rows->scanline_pad,
    width = bit_rows->width;

  int
    y = bit_rows->y;

  ssize_t
    i;

  unsigned char
    byte,
    *p,
    p_bit,
    q_bit,
    *q = bit_rows->q;

  unsigned int
    j;

  for (i=0; i < (ssize_t) height; i+=magnify)
  {
    /*
      Propagate pixel magnify rows.
    */
    for (j=0; j < magnify; j++)
    {
      MagnifyBitColumns
        columns;

      p=(unsigned char *) ximage->data+y*ximage->bytes_per_line+
        ((x*ximage->bits_per_pixel) >> 3);
      p_bit=(unsigned char) (x*ximage->bits_per_pixel) & 0x07;
      q_bit=0;
      byte=0;
      columns.width=width;
      columns.magnify=magnify;
      columns.ximage=ximage;
      columns.background=background;
      columns.foreground=foreground;
      columns.scanline_pad=scanline_pad;
      columns.p=p;
      columns.p_bit=p_bit;
      columns.q_bit=q_bit;
      columns.byte=byte;
      q=MagnifyBitColumnsLSB(&columns,q);
    }
    y++;
  }
}

static void MagnifyBitRowsMSB(const MagnifyBitRows *bit_rows)
{
  XImage
    *const ximage = bit_rows->ximage;

  const int
    x = bit_rows->x;

  const unsigned char
    background = bit_rows->background,
    foreground = bit_rows->foreground;

  const unsigned int
    height = bit_rows->height,
    magnify = bit_rows->magnify,
    scanline_pad = bit_rows->scanline_pad,
    width = bit_rows->width;

  int
    y = bit_rows->y;

  ssize_t
    i;

  unsigned char
    byte,
    *p,
    p_bit,
    q_bit,
    *q = bit_rows->q;

  unsigned int
    j;

  for (i=0; i < (ssize_t) height; i+=magnify)
  {
    /*
      Propagate pixel magnify rows.
    */
    for (j=0; j < magnify; j++)
    {
      MagnifyBitColumns
        columns;

      p=(unsigned char *) ximage->data+y*ximage->bytes_per_line+
        ((x*ximage->bits_per_pixel) >> 3);
      p_bit=(unsigned char) (x*ximage->bits_per_pixel) & 0x07;
      q_bit=0;
      byte=0;
      columns.width=width;
      columns.magnify=magnify;
      columns.ximage=ximage;
      columns.background=background;
      columns.foreground=foreground;
      columns.scanline_pad=scanline_pad;
      columns.p=p;
      columns.p_bit=p_bit;
      columns.q_bit=q_bit;
      columns.byte=byte;
      q=MagnifyBitColumnsMSB(&columns,q);
    }
    y++;
  }
}

static unsigned int XGetMagnifyFactor(const XWindows *windows,
  const unsigned int previous_magnify)
{
  ssize_t
    n;

  unsigned int
    magnify;

  magnify=1;
  for (n=1; n < (ssize_t) windows->magnify.data; n++)
    magnify<<=1;
  while ((magnify*(unsigned int) windows->image.ximage->width) < windows->magnify.width)
    magnify<<=1;
  while ((magnify*(unsigned int) windows->image.ximage->height) < windows->magnify.height)
    magnify<<=1;
  while (magnify > windows->magnify.width)
    magnify>>=1;
  while (magnify > windows->magnify.height)
    magnify>>=1;
  if (magnify == 0)
    {
      magnify=1;
      if (previous_magnify != 0)
        magnify=previous_magnify;
    }
  return(magnify);
}

static void XSetMagnifyWindowName(Display *display,XWindows *windows,
  const unsigned int magnify)
{
  ssize_t
    i;

  Status
    status;

  XTextProperty
    window_name;

  /*
    New magnify factor:  update magnify window name.
  */
  i=0;
  while ((1 << i) <= (int) magnify)
    i++;
  (void) FormatLocaleString(windows->magnify.name,MagickPathExtent,
    "Magnify %.17gX",(double) i);
  status=XStringListToTextProperty(&windows->magnify.name,1,&window_name);
  if (status != False)
    {
      XSetWMName(display,windows->magnify.id,&window_name);
      XSetWMIconName(display,windows->magnify.id,&window_name);
      (void) XFree((void *) window_name.value);
    }
}

#endif
