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

  MagickCore private methods of xwindow-image.c: the LSB row packers, from
  XPackColormapped4BitRow to XPackContinuous4BitRowLSB; included by that
  file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_LSB_COLORMAPPED_ROWS_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_LSB_COLORMAPPED_ROWS_PRIVATE_H

typedef enum
{
  XPackLSBFirst,
  XPackMSBFirst
} XPackBitOrder;

typedef struct _XPackColormappedRow
{
  XPackBitOrder
    side;

  const Image
    *canvas;

  const unsigned long
    *pixels;
} XPackColormappedRow;

static inline unsigned char *XPackColormapped4BitRow(
  const XPackColormappedRow *row,const Quantum *p,unsigned char *q)
{
  const XPackBitOrder
    side = row->side;

  const Image
    *const canvas = row->canvas;

  const unsigned long
    *const pixels = row->pixels;

  unsigned int
    nibble;

  int
    x;

  unsigned long
    pixel;

  nibble=0;
  for (x=0; x < (int) canvas->columns; x++)
  {
    pixel=pixels[(ssize_t) GetPixelIndex(canvas,p)] & 0xf;
    switch (nibble)
    {
      case 0:
      {
        *q=((side == XPackLSBFirst) ? (unsigned char) pixel :
          (unsigned char) (pixel << 4));
        nibble++;
        break;
      }
      case 1:
      {
        *q|=((side == XPackLSBFirst) ? (unsigned char) (pixel << 4) :
          (unsigned char) pixel);
        q++;
        nibble=0;
        break;
      }
    }
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackColormappedMultiByteRowLSB(
  const XImageRowSource *source,const unsigned int bytes_per_pixel,
  const Quantum *p,unsigned char *q)
{
  Image
    *const canvas = source->canvas;

  unsigned long
    *const pixels = source->pixels;

  int
    k;

  int
    x;

  unsigned long
    pixel;

  for (x=0; x < (int) canvas->columns; x++)
  {
    pixel=pixels[(ssize_t) GetPixelIndex(canvas,p)];
    for (k=0; k < (int) bytes_per_pixel; k++)
    {
      *q++=(unsigned char) (pixel & 0xff);
      pixel>>=8;
    }
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackContinuous2BitRowLSB(const XImageRowSource *source,
  unsigned int nibble,const Quantum *p,unsigned char *q)
{
  Image
    *const canvas = source->canvas;

  XStandardColormap
    *const map_info = source->map_info;

  int
    x;

  unsigned long
    pixel;

  for (x=0; x < (int) canvas->columns; x++)
  {
    pixel=XGammaPixel(canvas,map_info,p);
    pixel&=0xf;
    switch (nibble)
    {
      case 0:
      {
        *q=(unsigned char) pixel;
        nibble++;
        break;
      }
      case 1:
      {
        *q|=(unsigned char) (pixel << 2);
        nibble++;
        break;
      }
      case 2:
      {
        *q|=(unsigned char) (pixel << 4);
        nibble++;
        break;
      }
      case 3:
      {
        *q|=(unsigned char) (pixel << 6);
        q++;
        nibble=0;
        break;
      }
    }
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackContinuous4BitRowLSB(const Image *canvas,
  const XStandardColormap *map_info,const Quantum *p,unsigned char *q)
{
  unsigned int
    nibble;

  int
    x;

  unsigned long
    pixel;

  nibble=0;
  for (x=0; x < (int) canvas->columns; x++)
  {
    pixel=XGammaPixel(canvas,map_info,p);
    pixel&=0xf;
    switch (nibble)
    {
      case 0:
      {
        *q=(unsigned char) pixel;
        nibble++;
        break;
      }
      case 1:
      {
        *q|=(unsigned char) (pixel << 4);
        q++;
        nibble=0;
        break;
      }
    }
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

#endif
