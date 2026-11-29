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

  MagickCore private methods of xwindow-image.c: the XMakeImageLSBFirst
  predicates and XPackColormapped2BitRowLSB; included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_LSB_PREDICATES_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_LSB_PREDICATES_PRIVATE_H

static inline MagickBooleanType IsGammaCorrected(void)
{
  return(((red_gamma != 1.0) || (green_gamma != 1.0) ||
    (blue_gamma != 1.0)) ? MagickTrue : MagickFalse);
}

static inline MagickBooleanType IsRedHigh32BitMap(const XImage *ximage,
  const XStandardColormap *map_info)
{
  return(((ximage->bits_per_pixel == 32) && (map_info->red_max == 255) &&
    (map_info->green_max == 255) && (map_info->blue_max == 255) &&
    (map_info->red_mult == 65536L) && (map_info->green_mult == 256) &&
    (map_info->blue_mult == 1)) ? MagickTrue : MagickFalse);
}

static inline MagickBooleanType IsBlueHigh32BitMap(const XImage *ximage,
  const XStandardColormap *map_info)
{
  return(((ximage->bits_per_pixel == 32) && (map_info->red_max == 255) &&
    (map_info->green_max == 255) && (map_info->blue_max == 255) &&
    (map_info->red_mult == 1) && (map_info->green_mult == 256) &&
    (map_info->blue_mult == 65536L)) ? MagickTrue : MagickFalse);
}

static inline MagickBooleanType IsMutableAlphaImage(const XWindowInfo *window,
  const Image *image)
{
  return(((window->immutable == MagickFalse) &&
    (image->storage_class == DirectClass) &&
    (image->alpha_trait != UndefinedPixelTrait)) ? MagickTrue : MagickFalse);
}

typedef struct _XImageRowSource
{
  Image
    *canvas;

  CacheView
    *canvas_view;

  ExceptionInfo
    *exception;

  const XResourceInfo
    *resource_info;

  XImage
    *ximage;

  unsigned int
    scanline_pad;

  unsigned long
    *pixels;

  XStandardColormap
    *map_info;
} XImageRowSource;

static unsigned char *XPackColormapped2BitRowLSB(const Image *canvas,
  const unsigned long *pixels,const Quantum *p,unsigned char *q)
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
    pixel=pixels[(ssize_t) GetPixelIndex(canvas,p)] & 0x0f;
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

#endif
