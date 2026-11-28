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

  MagickCore private methods of xwindow-image.c: the MSB row packers, from
  XPackContinuous2BitRowMSB to XPackContinuousMultiByteRowMSB; included by
  that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_MSB_CONTINUOUS_ROWS_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_MSB_CONTINUOUS_ROWS_PRIVATE_H

static unsigned char *XPackContinuous2BitRowMSB(const Image *canvas,
  XStandardColormap *map_info,const Quantum *p,unsigned char *q)
{
  int
    x;

  unsigned int
    nibble;

  unsigned long
    pixel;

  nibble=0;
  for (x=(int) canvas->columns-1; x >= 0; x--)
  {
    pixel=XGammaPixel(canvas,map_info,p);
    pixel&=0xf;
    switch (nibble)
    {
      case 0:
      {
        *q=(unsigned char) (pixel << 6);
        nibble++;
        break;
      }
      case 1:
      {
        *q|=(unsigned char) (pixel << 4);
        nibble++;
        break;
      }
      case 2:
      {
        *q|=(unsigned char) (pixel << 2);
        nibble++;
        break;
      }
      case 3:
      {
        *q|=(unsigned char) pixel;
        q++;
        nibble=0;
        break;
      }
    }
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackContinuous4BitRowMSB(const Image *canvas,
  XStandardColormap *map_info,const Quantum *p,unsigned char *q)
{
  int
    x;

  unsigned int
    nibble;

  unsigned long
    pixel;

  nibble=0;
  for (x=(int) canvas->columns-1; x >= 0; x--)
  {
    pixel=XGammaPixel(canvas,map_info,p);
    pixel&=0xf;
    switch (nibble)
    {
      case 0:
      {
        *q=(unsigned char) (pixel << 4);
        nibble++;
        break;
      }
      case 1:
      {
        *q|=(unsigned char) pixel;
        q++;
        nibble=0;
        break;
      }
    }
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackContinuous8BitRowMSB(const Image *canvas,
  XStandardColormap *map_info,const Quantum *p,unsigned char *q)
{
  int
    x;

  unsigned long
    pixel;

  for (x=(int) canvas->columns-1; x >= 0; x--)
  {
    pixel=XGammaPixel(canvas,map_info,p);
    *q++=(unsigned char) pixel;
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackColormappedMultiByteRowMSB(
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

  unsigned char
    channel[sizeof(size_t)];

  unsigned long
    pixel;

  for (x=0; x < (int) canvas->columns; x++)
  {
    pixel=pixels[(ssize_t)
      GetPixelIndex(canvas,p)];
    for (k=(int) bytes_per_pixel-1; k >= 0; k--)
    {
      channel[k]=(unsigned char) pixel;
      pixel>>=8;
    }
    for (k=0; k < (int) bytes_per_pixel; k++)
      *q++=channel[k];
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackContinuousMultiByteRowMSB(
  const XImageRowSource *source,const unsigned int bytes_per_pixel,
  const Quantum *p,unsigned char *q)
{
  Image
    *const canvas = source->canvas;

  XStandardColormap
    *const map_info = source->map_info;

  int
    k;

  int
    x;

  unsigned char
    channel[sizeof(size_t)];

  unsigned long
    pixel;

  for (x=(int) canvas->columns-1; x >= 0; x--)
  {
    pixel=XGammaPixel(canvas,map_info,p);
    for (k=(int) bytes_per_pixel-1; k >= 0; k--)
    {
      channel[k]=(unsigned char) pixel;
      pixel>>=8;
    }
    for (k=0; k < (int) bytes_per_pixel; k++)
      *q++=channel[k];
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

#endif
