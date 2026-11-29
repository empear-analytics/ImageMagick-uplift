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

  MagickCore private methods of xwindow-image.c: the XMakeMagnifyImage byte
  magnifiers, from IsMagnifyWithinHalf to MagnifyRowsMultiByte; included by
  that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_MAGNIFY_BYTES_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_MAGNIFY_BYTES_PRIVATE_H

static inline MagickBooleanType IsMagnifyWithinHalf(const unsigned int magnify,
  const unsigned int width,const unsigned int height)
{
  return(((magnify > 1) && ((magnify <= (width >> 1)) &&
    (magnify <= (height >> 1)))) ? MagickTrue : MagickFalse);
}

static unsigned char *MagnifyColumns8Bit(const unsigned int width,
  const unsigned int magnify,unsigned char *p,unsigned char *q)
{
  unsigned int
    k,
    l;

  for (k=0; k < width; k+=magnify)
  {
    /*
      Propagate pixel magnify columns.
    */
    for (l=0; l < magnify; l++)
      *q++=(*p);
    p++;
  }
  return(q);
}

typedef struct _MagnifyMultiByte
{
  unsigned int
    width,
    magnify,
    bytes_per_pixel,
    height;

  XImage
    *ximage;

  int
    x,
    y;

  unsigned int
    scanline_pad;

  unsigned char
    *q;
} MagnifyMultiByte;

static unsigned char *MagnifyColumnsMultiByte(
  const MagnifyMultiByte *multi_byte,unsigned char *p,unsigned char *q)
{
  const unsigned int
    bytes_per_pixel = multi_byte->bytes_per_pixel,
    magnify = multi_byte->magnify,
    width = multi_byte->width;

  unsigned int
    k,
    l,
    m;

  for (k=0; k < width; k+=magnify)
  {
    /*
      Propagate pixel magnify columns.
    */
    for (l=0; l < magnify; l++)
      for (m=0; m < bytes_per_pixel; m++)
        *q++=(*(p+m));
    p+=(ptrdiff_t) bytes_per_pixel;
  }
  return(q);
}

typedef struct _Magnify8BitRows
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
    *q;
} Magnify8BitRows;

static void MagnifyRows8Bit(const Magnify8BitRows *magnify_rows)
{
  XImage
    *const ximage = magnify_rows->ximage;

  const int
    x = magnify_rows->x;

  const unsigned int
    height = magnify_rows->height,
    magnify = magnify_rows->magnify,
    scanline_pad = magnify_rows->scanline_pad,
    width = magnify_rows->width;

  int
    y = magnify_rows->y;

  ssize_t
    i;

  unsigned char
    *p,
    *q = magnify_rows->q;

  unsigned int
    j;

  for (i=0; i < (ssize_t) height; i+=magnify)
  {
    /*
      Propagate pixel magnify rows.
    */
    for (j=0; j < magnify; j++)
    {
      p=(unsigned char *) ximage->data+y*ximage->bytes_per_line+
        ((x*ximage->bits_per_pixel) >> 3);
      q=MagnifyColumns8Bit(width,magnify,p,q);
      q+=(ptrdiff_t) scanline_pad;
    }
    y++;
  }
}

static void MagnifyRowsMultiByte(const MagnifyMultiByte *multi_byte)
{
  XImage
    *const ximage = multi_byte->ximage;

  const int
    x = multi_byte->x;

  const unsigned int
    height = multi_byte->height,
    magnify = multi_byte->magnify,
    scanline_pad = multi_byte->scanline_pad;

  int
    y = multi_byte->y;

  ssize_t
    i;

  unsigned char
    *p,
    *q = multi_byte->q;

  unsigned int
    j;

  for (i=0; i < (ssize_t) height; i+=magnify)
  {
    /*
      Propagate pixel magnify rows.
    */
    for (j=0; j < magnify; j++)
    {
      p=(unsigned char *) ximage->data+y*ximage->bytes_per_line+
        ((x*ximage->bits_per_pixel) >> 3);
      q=MagnifyColumnsMultiByte(multi_byte,p,q);
      q+=(ptrdiff_t) scanline_pad;
    }
    y++;
  }
}

#endif
