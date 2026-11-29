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

  MagickCore private methods of xwindow-image.c: the XMakeStandardColormap
  ramp and visual helpers, from XCountRowDiversity to XApplyGrayVisual;
  included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_COLOR_RAMP_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_COLOR_RAMP_PRIVATE_H

static void XCountRowDiversity(const Image *image,
  const Quantum *magick_restrict p,DiversityPacket *diversity)
{
  int
    x;

  for (x=(int) image->columns-1; x >= 0; x--)
  {
    ssize_t index = (ssize_t) GetPixelIndex(image,p);
    if (index < image->colors)
      diversity[index].count++;
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void XCountColorDiversity(const Image *image,CacheView *image_view,
  DiversityPacket *diversity,ExceptionInfo *exception)
{
  int
    y;

  for (y=0; y < (int) image->rows; y++)
  {
    const Quantum
      *magick_restrict p;

    p=GetCacheViewAuthenticPixels(image_view,0,(ssize_t) y,
      image->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    XCountRowDiversity(image,p,diversity);
  }
}

static void XFillLinearColorRamp(const XStandardColormap *map_info,
  const size_t number_colors,XColor color,XColor *p)
{
  ssize_t
    i;

  for (i=0; i < (ssize_t) number_colors; i++)
  {
    color.blue=(unsigned short) 0;
    if (map_info->blue_max != 0)
      color.blue=(unsigned short) (((65535L*(i % (ssize_t)
        map_info->green_mult))/(ssize_t) map_info->blue_max));
    color.green=color.blue;
    color.red=color.blue;
    color.pixel=XStandardPixel(map_info,&color);
    *p++=color;
  }
}

static void XFillColorRamp(const XStandardColormap *map_info,
  const size_t number_colors,XColor color,XColor *p)
{
  ssize_t
    i;

  for (i=0; i < (ssize_t) number_colors; i++)
  {
    color.red=(unsigned short) 0;
    if (map_info->red_max != 0)
      color.red=(unsigned short) ((size_t) ((65535L*(i/(ssize_t)
         map_info->red_mult))/(ssize_t) map_info->red_max));
    color.green=(unsigned int) 0;
    if (map_info->green_max != 0)
      color.green=(unsigned short) ((size_t) ((65535L*((i/(ssize_t)
        map_info->green_mult) % (ssize_t) (map_info->green_max+1)))/
        (ssize_t) map_info->green_max));
    color.blue=(unsigned short) 0;
    if (map_info->blue_max != 0)
      color.blue=(unsigned short) ((size_t) ((65535L*(i % (ssize_t)
      map_info->green_mult))/(ssize_t) map_info->blue_max));
    color.pixel=XStandardPixel(map_info,&color);
    *p++=color;
  }
}

typedef struct _XBestPixelSource
{
  Display
    *display;

  Colormap
    colormap;

  XColor
    *colors;

  size_t
    number_colors;

  Image
    *image;
} XBestPixelSource;

static void XSetVisualPixels(const XBestPixelSource *source,
  XPixelInfo *pixel)
{
  Display
    *const display = source->display;

  const Colormap
    colormap = source->colormap;

  XColor
    *const colors = source->colors;

  const size_t
    number_colors = source->number_colors;

  Image
    *const image = source->image;

  ssize_t
    i;

  const XBestPixelTarget pixel_target = { display, colormap };

  /*
    Set foreground, background, border, etc. pixels.
  */
  XBestPixel(&pixel_target,colors,(unsigned int) number_colors,
    &pixel->foreground_color);
  XBestPixel(&pixel_target,colors,(unsigned int) number_colors,
    &pixel->background_color);
  if (pixel->background_color.pixel == pixel->foreground_color.pixel)
    {
      /*
        Foreground and background colors must differ.
      */
      pixel->background_color.red=(~pixel->foreground_color.red);
      pixel->background_color.green=
        (~pixel->foreground_color.green);
      pixel->background_color.blue=
        (~pixel->foreground_color.blue);
      XBestPixel(&pixel_target,colors,(unsigned int) number_colors,
        &pixel->background_color);
    }
  XBestPixel(&pixel_target,colors,(unsigned int) number_colors,
    &pixel->border_color);
  XBestPixel(&pixel_target,colors,(unsigned int) number_colors,
    &pixel->matte_color);
  XBestPixel(&pixel_target,colors,(unsigned int) number_colors,
    &pixel->highlight_color);
  XBestPixel(&pixel_target,colors,(unsigned int) number_colors,
    &pixel->shadow_color);
  XBestPixel(&pixel_target,colors,(unsigned int) number_colors,
    &pixel->depth_color);
  XBestPixel(&pixel_target,colors,(unsigned int) number_colors,
    &pixel->trough_color);
  for (i=0; i < MaxNumberPens; i++)
  {
    XBestPixel(&pixel_target,colors,(unsigned int) number_colors,
      &pixel->pen_colors[i]);
    pixel->pixels[(ssize_t) image->colors+i]=pixel->pen_colors[i].pixel;
  }
  pixel->colors=(ssize_t) (image->colors+MaxNumberPens);
}

typedef struct _XStaticColorSource
{
  Display
    *display;

  XVisualInfo
    *visual_info;

  Image
    *image;
} XStaticColorSource;

static Colormap XAllocStaticColors(const XStaticColorSource *source,
  Colormap colormap,XPixelInfo *pixel,XColor *colors)
{
  Display
    *const display = source->display;

  XVisualInfo
    *const visual_info = source->visual_info;

  Image
    *const image = source->image;

  ssize_t
    i;

  Status
    status;

  XColor
    color,
    *p;

  unsigned short
    gray_value;

  p=colors;
  color.flags=(char) (DoRed | DoGreen | DoBlue);
  for (i=0; i < (ssize_t) image->colors; i++)
  {
    color.red=ScaleQuantumToShort(XRedGamma(image->colormap[i].red));
    color.green=ScaleQuantumToShort(XGreenGamma(image->colormap[i].green));
    color.blue=ScaleQuantumToShort(XBlueGamma(image->colormap[i].blue));
    if (visual_info->klass != StaticColor)
      {
        gray_value=(unsigned short) XPixelIntensity(&color);
        color.red=gray_value;
        color.green=gray_value;
        color.blue=gray_value;
      }
    status=XAllocColor(display,colormap,&color);
    if (status == False)
      {
        colormap=XCopyColormapAndFree(display,colormap);
        (void) XAllocColor(display,colormap,&color);
      }
    pixel->pixels[i]=color.pixel;
    *p++=color;
  }
  return(colormap);
}

static void XStoreImageColors(const XVisualInfo *visual_info,
  const Image *image,const XPixelInfo *pixel,XColor *colors)
{
  ssize_t
    i;

  XColor
    color,
    *p;

  unsigned short
    gray_value;

  p=colors;
  color.flags=(char) (DoRed | DoGreen | DoBlue);
  for (i=0; i < (ssize_t) image->colors; i++)
  {
    color.red=ScaleQuantumToShort(XRedGamma(image->colormap[i].red));
    color.green=ScaleQuantumToShort(XGreenGamma(image->colormap[i].green));
    color.blue=ScaleQuantumToShort(XBlueGamma(image->colormap[i].blue));
    if (visual_info->klass != PseudoColor)
      {
        gray_value=(unsigned short) XPixelIntensity(&color);
        color.red=gray_value;
        color.green=gray_value;
        color.blue=gray_value;
      }
    color.pixel=pixel->pixels[i];
    *p++=color;
  }
}

static void XApplyGrayVisual(const XVisualInfo *visual_info,
  XColor *color)
{
  unsigned short
    gray_value;

  if (visual_info->klass != PseudoColor)
    {
      gray_value=(unsigned short) XPixelIntensity(color);
      (*color).red=gray_value;
      (*color).green=gray_value;
      (*color).blue=gray_value;
    }
}

#endif
