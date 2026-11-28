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
  bit-plane magnifiers, from MagnifyBitPlanes to MagnifyBitColumnsMSB;
  included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_MAGNIFY_BIT_PLANES_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_MAGNIFY_BIT_PLANES_PRIVATE_H

typedef struct _MagnifyBitPlanes
{
  unsigned int
    magnify;

  XImage
    *ximage;

  unsigned char
    *p,
    p_bit,
    background,
    foreground;
} MagnifyBitPlanes;

static void MagnifyBitPlanesLSB(const MagnifyBitPlanes *planes,
  unsigned char *byte,unsigned char *q_bit,unsigned char **q)
{
  XImage
    *const ximage = planes->ximage;

  const unsigned char
    background = planes->background,
    foreground = planes->foreground,
    p_bit = planes->p_bit;

  const unsigned int
    magnify = planes->magnify;

  unsigned char
    *const p = planes->p;

  unsigned int
    l,
    plane;

  for (l=0; l < magnify; l++)
  {
    /*
      Propagate each bit plane.
    */
    for (plane=0; (int) plane < ximage->bits_per_pixel; plane++)
    {
      (*byte)>>=1;
      if (*p & (0x01 << (p_bit+plane)))
        (*byte)|=foreground;
      else
        (*byte)|=background;
      (*q_bit)++;
      if ((*q_bit) == 8)
        {
          *(*q)++=(*byte);
          (*q_bit)=0;
          (*byte)=0;
        }
    }
  }
}

typedef struct _MagnifyBitColumns
{
  unsigned int
    width,
    magnify;

  XImage
    *ximage;

  unsigned char
    background,
    foreground;

  unsigned int
    scanline_pad;

  unsigned char
    *p,
    p_bit,
    q_bit,
    byte;
} MagnifyBitColumns;

static unsigned char *MagnifyBitColumnsLSB(const MagnifyBitColumns *columns,
  unsigned char *q)
{
  XImage
    *const ximage = columns->ximage;

  const unsigned char
    background = columns->background,
    foreground = columns->foreground;

  const unsigned int
    magnify = columns->magnify,
    scanline_pad = columns->scanline_pad,
    width = columns->width;

  unsigned char
    byte = columns->byte,
    *p = columns->p,
    p_bit = columns->p_bit,
    q_bit = columns->q_bit;

  unsigned int
    k;

  for (k=0; k < width; k+=magnify)
  {
    /*
      Propagate pixel magnify columns.
    */
    {
      const MagnifyBitPlanes
        planes = { magnify, ximage, p, p_bit, background,
          foreground };

      MagnifyBitPlanesLSB(&planes,&byte,&q_bit,&q);
    }
    p_bit+=ximage->bits_per_pixel;
    if (p_bit == 8)
      {
        p++;
        p_bit=0;
      }
    if (q_bit != 0)
      *q=byte >> (8-q_bit);
    q+=(ptrdiff_t) scanline_pad;
  }
  return(q);
}

static void MagnifyBitPlanesMSB(const MagnifyBitPlanes *planes,
  unsigned char *byte,unsigned char *q_bit,unsigned char **q)
{
  XImage
    *const ximage = planes->ximage;

  const unsigned char
    background = planes->background,
    foreground = planes->foreground,
    p_bit = planes->p_bit;

  const unsigned int
    magnify = planes->magnify;

  unsigned char
    *const p = planes->p;

  unsigned int
    l,
    plane;

  for (l=0; l < magnify; l++)
  {
    /*
      Propagate each bit plane.
    */
    for (plane=0; (int) plane < ximage->bits_per_pixel; plane++)
    {
      (*byte)<<=1;
      if (*p & (0x80 >> (p_bit+plane)))
        (*byte)|=foreground;
      else
        (*byte)|=background;
      (*q_bit)++;
      if ((*q_bit) == 8)
        {
          *(*q)++=(*byte);
          (*q_bit)=0;
          (*byte)=0;
        }
    }
  }
}

static unsigned char *MagnifyBitColumnsMSB(const MagnifyBitColumns *columns,
  unsigned char *q)
{
  XImage
    *const ximage = columns->ximage;

  const unsigned char
    background = columns->background,
    foreground = columns->foreground;

  const unsigned int
    magnify = columns->magnify,
    scanline_pad = columns->scanline_pad,
    width = columns->width;

  unsigned char
    byte = columns->byte,
    *p = columns->p,
    p_bit = columns->p_bit,
    q_bit = columns->q_bit;

  unsigned int
    k;

  for (k=0; k < width; k+=magnify)
  {
    /*
      Propagate pixel magnify columns.
    */
    {
      const MagnifyBitPlanes
        planes = { magnify, ximage, p, p_bit, background,
          foreground };

      MagnifyBitPlanesMSB(&planes,&byte,&q_bit,&q);
    }
    p_bit+=ximage->bits_per_pixel;
    if (p_bit == 8)
      {
        p++;
        p_bit=0;
      }
    if (q_bit != 0)
      *q=byte << (8-q_bit);
    q+=(ptrdiff_t) scanline_pad;
  }
  return(q);
}

#endif
