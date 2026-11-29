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
  shared-color helpers, from XRankColorDiversity to XQuantizeToVisual;
  included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_SHARED_COLORS_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_SHARED_COLORS_PRIVATE_H

static void XRankColorDiversity(Image *image,DiversityPacket *diversity,
  ExceptionInfo *exception)
{
  CacheView
    *image_view;

  ssize_t
    i;

  for (i=0; i < (ssize_t) image->colors; i++)
  {
    diversity[i].red=ClampToQuantum(image->colormap[i].red);
    diversity[i].green=ClampToQuantum(image->colormap[i].green);
    diversity[i].blue=ClampToQuantum(image->colormap[i].blue);
    diversity[i].index=(unsigned short) i;
    diversity[i].count=0;
  }
  image_view=AcquireAuthenticCacheView(image,exception);
  XCountColorDiversity(image,image_view,diversity,exception);
  image_view=DestroyCacheView(image_view);
  /*
    Sort colors by decreasing intensity.
  */
  qsort((void *) diversity,image->colors,sizeof(*diversity),
    IntensityCompare);
  for (i=0; i < (ssize_t) image->colors; )
  {
    diversity[i].count<<=4;  /* increase this colors popularity */
    i+=MagickMax((int) (image->colors >> 4),2);
  }
  diversity[image->colors-1].count<<=4;
  qsort((void *) diversity,image->colors,sizeof(*diversity),
    PopularityCompare);
}

static XColor *XQueryServerColors(Display *display,const Colormap colormap,
  XVisualInfo *visual_info,Image *image)
{
  int
    x;

  XColor
    *server_colors;

  server_colors=(XColor *) AcquireQuantumMemory((size_t)
    visual_info->colormap_size,sizeof(*server_colors));
  if (server_colors == (XColor *) NULL)
    ThrowXWindowFatalException(ResourceLimitFatalError,
      "UnableToCreateColormap",image->filename);
  for (x=visual_info->colormap_size-1; x >= 0; x--)
    server_colors[x].pixel=(size_t) x;
  (void) XQueryColors(display,colormap,server_colors,
    (int) MagickMin((unsigned int) visual_info->colormap_size,256));
  return(server_colors);
}

typedef struct _XDefaultColorSource
{
  Display
    *display;

  XVisualInfo
    *visual_info;

  Colormap
    colormap;

  Image
    *image;

  XPixelInfo
    *pixel;

  XColor
    *colors;
} XDefaultColorSource;

static size_t XRetainDefaultColors(const XDefaultColorSource *default_source,
  size_t number_colors)
{
  Display
    *const display = default_source->display;

  XVisualInfo
    *const visual_info = default_source->visual_info;

  const Colormap
    colormap = default_source->colormap;

  Image
    *const image = default_source->image;

  XPixelInfo
    *const pixel = default_source->pixel;

  XColor
    *const colors = default_source->colors;

  size_t
    retain_colors;

  ssize_t
    i;

  XColor
    *p;

  if ((int) image->colors < visual_info->colormap_size)
    {
      /*
        Retain colors from the default colormap to help lessens the
        effects of colormap flashing.
      */
      retain_colors=MagickMin((unsigned int)
        (visual_info->colormap_size-(int) image->colors),256);
      p=colors+image->colors;
      for (i=0; i < (ssize_t) retain_colors; i++)
      {
        p->pixel=(unsigned long) i;
        p++;
      }
      (void) XQueryColors(display,
        XDefaultColormap(display,visual_info->screen),
        colors+image->colors,(int) retain_colors);
      /*
        Transfer colors from default to private colormap.
      */
      (void) XAllocColorCells(display,colormap,MagickFalse,
        (unsigned long *) NULL,0,pixel->pixels,(unsigned int)
        retain_colors);
      p=colors+image->colors;
      for (i=0; i < (ssize_t) retain_colors; i++)
      {
        p->pixel=pixel->pixels[i];
        p++;
      }
      (void) XStoreColors(display,colormap,colors+image->colors,
        (int) retain_colors);
      number_colors+=retain_colors;
    }
  return(number_colors);
}

typedef struct _XServerColorSource
{
  Image
    *image;

  XVisualInfo
    *visual_info;

  XColor
    *server_colors,
    *p;
} XServerColorSource;

static size_t XRetainServerColors(const XServerColorSource *server_source,
  size_t number_colors)
{
  Image
    *const image = server_source->image;

  XVisualInfo
    *const visual_info = server_source->visual_info;

  XColor
    *const server_colors = server_source->server_colors;

  XColor
    *p = server_source->p;

  size_t
    retain_colors;

  ssize_t
    i;

  if ((int) image->colors < visual_info->colormap_size)
    {
      /*
        Fill up colors array-- more choices for pen colors.
      */
      retain_colors=MagickMin((unsigned int)
        (visual_info->colormap_size-(int) image->colors),256);
      for (i=0; i < (ssize_t) retain_colors; i++)
        *p++=server_colors[i];
      number_colors+=retain_colors;
    }
  return(number_colors);
}

typedef struct _XSharedColormapSource
{
  Display
    *display;

  XVisualInfo
    *visual_info;

  Colormap
    colormap;

  Image
    *image;

  XPixelInfo
    *pixel;

  XColor
    *colors;

  DiversityPacket
    *diversity;

  ExceptionInfo
    *exception;
} XSharedColormapSource;

static size_t XAllocSharedColors(const XSharedColormapSource *shared_source,
  size_t number_colors)
{
  Display
    *const display = shared_source->display;

  XVisualInfo
    *const visual_info = shared_source->visual_info;

  const Colormap
    colormap = shared_source->colormap;

  Image
    *const image = shared_source->image;

  DiversityPacket
    *const diversity = shared_source->diversity;

  ssize_t
    i;

  Status
    status;

  unsigned short
    index;

  XColor
    color,
    *p,
    *server_colors;

  XServerColorSource
    server_source;

  const XBestPixelTarget pixel_target = { display, colormap };

  XRankColorDiversity(image,diversity,shared_source->exception);
  /*
    Allocate colors.
  */
  p=shared_source->colors;
  color.flags=(char) (DoRed | DoGreen | DoBlue);
  for (i=0; i < (ssize_t) image->colors; i++)
  {
    index=diversity[i].index;
    color.red=
      ScaleQuantumToShort(XRedGamma(image->colormap[index].red));
    color.green=
      ScaleQuantumToShort(XGreenGamma(image->colormap[index].green));
    color.blue=
      ScaleQuantumToShort(XBlueGamma(image->colormap[index].blue));
    XApplyGrayVisual(visual_info,&color);
    status=XAllocColor(display,colormap,&color);
    if (status == False)
      break;
    shared_source->pixel->pixels[index]=color.pixel;
    *p++=color;
  }
  /*
    Read X server colormap.
  */
  server_colors=XQueryServerColors(display,colormap,visual_info,image);
  /*
    Select remaining colors from X server colormap.
  */
  for (; i < (ssize_t) image->colors; i++)
  {
    index=diversity[i].index;
    color.red=ScaleQuantumToShort(
      XRedGamma(image->colormap[index].red));
    color.green=ScaleQuantumToShort(
      XGreenGamma(image->colormap[index].green));
    color.blue=ScaleQuantumToShort(
      XBlueGamma(image->colormap[index].blue));
    XApplyGrayVisual(visual_info,&color);
    XBestPixel(&pixel_target,server_colors,
      (unsigned int) visual_info->colormap_size,&color);
    shared_source->pixel->pixels[index]=color.pixel;
    *p++=color;
  }
  server_source.image=image;
  server_source.visual_info=visual_info;
  server_source.server_colors=server_colors;
  server_source.p=p;
  number_colors=XRetainServerColors(&server_source,number_colors);
  server_colors=(XColor *) RelinquishMagickMemory(server_colors);
  return(number_colors);
}

static void LogXStandardColormap(const XStandardColormap *map_info)
{
  if ((GetLogEventMask() & X11Event) != 0)
    {
      (void) LogMagickEvent(X11Event,GetMagickModule(),"Standard Colormap:");
      (void) LogMagickEvent(X11Event,GetMagickModule(),"  colormap id: 0x%lx",
        map_info->colormap);
      (void) LogMagickEvent(X11Event,GetMagickModule(),
        "  red, green, blue max: %lu %lu %lu",map_info->red_max,
        map_info->green_max,map_info->blue_max);
      (void) LogMagickEvent(X11Event,GetMagickModule(),
        "  red, green, blue mult: %lu %lu %lu",map_info->red_mult,
        map_info->green_mult,map_info->blue_mult);
    }
}

static void XQuantizeToVisual(const XVisualInfo *visual_info,
  const XResourceInfo *resource_info,Image *image,ExceptionInfo *exception)
{
  if ((visual_info->klass != DirectColor) &&
      (visual_info->klass != TrueColor))
    if ((image->storage_class == DirectClass) ||
        ((int) image->colors > visual_info->colormap_size))
      {
        QuantizeInfo
          quantize_info;

        /*
          Image has more colors than the visual supports.
        */
        quantize_info=(*resource_info->quantize_info);
        quantize_info.number_colors=(size_t) visual_info->colormap_size;
        (void) QuantizeImage(&quantize_info,image,exception);
      }
}

#endif
