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
  colormap creators, from XCreateVisualColormap to XCreatePrivateColormap;
  included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_COLORMAP_CREATE_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_COLORMAP_CREATE_PRIVATE_H

static Colormap XCreateVisualColormap(Display *display,
  const XVisualInfo *visual_info,const Image *image)
{
  Colormap
    colormap;

  colormap=XDefaultColormap(display,visual_info->screen);
  if (visual_info->visual != XDefaultVisual(display,visual_info->screen))
    colormap=XCreateColormap(display,XRootWindow(display,visual_info->screen),
      visual_info->visual,visual_info->klass == DirectColor ?
      AllocAll : AllocNone);
  if (colormap == (Colormap) NULL)
    ThrowXWindowFatalException(ResourceLimitFatalError,"UnableToCreateColormap",
      image->filename);
  return(colormap);
}

typedef struct _XTrueColorSource
{
  Display
    *display;

  XVisualInfo
    *visual_info;

  Colormap
    colormap;

  XStandardColormap
    *map_info;

  Image
    *image;
} XTrueColorSource;

static void XStoreTrueColors(const XTrueColorSource *source,XColor *colors,
  const size_t number_colors)
{
  Display
    *const display = source->display;

  XVisualInfo
    *const visual_info = source->visual_info;

  const Colormap
    colormap = source->colormap;

  ssize_t
    i;

  if ((visual_info->klass == DirectColor) &&
      (colormap != XDefaultColormap(display,visual_info->screen)))
    (void) XStoreColors(display,colormap,colors,(int) number_colors);
  else
    for (i=0; i < (ssize_t) number_colors; i++)
      (void) XAllocColor(display,colormap,&colors[i]);
}

static void XAllocateColorRamp(const XTrueColorSource *source,
  size_t *number_colors,XColor **colors)
{
  XVisualInfo
    *const visual_info = source->visual_info;

  XStandardColormap
    *const map_info = source->map_info;

  Image
    *const image = source->image;

  MagickBooleanType
    linear_colormap;

  XColor
    color,
    *p;

  /*
    Define Standard Colormap for TrueColor or DirectColor visual.
  */
  (*number_colors)=(unsigned int) ((map_info->red_max*map_info->red_mult)+
    (map_info->green_max*map_info->green_mult)+
    (map_info->blue_max*map_info->blue_mult)+1);
  linear_colormap=((*number_colors) > 4096) ||
    (((int) (map_info->red_max+1) == visual_info->colormap_size) &&
     ((int) (map_info->green_max+1) == visual_info->colormap_size) &&
     ((int) (map_info->blue_max+1) == visual_info->colormap_size)) ?
     MagickTrue : MagickFalse;
  if (linear_colormap != MagickFalse)
    (*number_colors)=(size_t) visual_info->colormap_size;
  /*
    Allocate color array.
  */
  (*colors)=(XColor *) AcquireQuantumMemory((*number_colors),
    sizeof(*(*colors)));
  if ((*colors) == (XColor *) NULL)
    ThrowXWindowFatalException(ResourceLimitFatalError,
      "UnableToCreateColormap",image->filename);
  /*
    Initialize linear color ramp.
  */
  p=(*colors);
  color.flags=(char) (DoRed | DoGreen | DoBlue);
  if (linear_colormap != MagickFalse)
    XFillLinearColorRamp(map_info,(*number_colors),color,p);
  else
    XFillColorRamp(map_info,(*number_colors),color,p);
}

static void XAllocGuiColors(Display *display,const Colormap colormap,
  XPixelInfo *pixel)
{
  ssize_t
    i;

  (void) XAllocColor(display,colormap,&pixel->foreground_color);
  (void) XAllocColor(display,colormap,&pixel->background_color);
  (void) XAllocColor(display,colormap,&pixel->border_color);
  (void) XAllocColor(display,colormap,&pixel->matte_color);
  (void) XAllocColor(display,colormap,&pixel->highlight_color);
  (void) XAllocColor(display,colormap,&pixel->shadow_color);
  (void) XAllocColor(display,colormap,&pixel->depth_color);
  (void) XAllocColor(display,colormap,&pixel->trough_color);
  for (i=0; i < MaxNumberPens; i++)
    (void) XAllocColor(display,colormap,&pixel->pen_colors[i]);
}

static Colormap XCreatePrivateColormap(Display *display,
  const XVisualInfo *visual_info,XStandardColormap *map_info,const Image *image)
{
  Colormap
    colormap;

  colormap=XCreateColormap(display,
    XRootWindow(display,visual_info->screen),visual_info->visual,
    AllocNone);
  if (colormap == (Colormap) NULL)
    ThrowXWindowFatalException(ResourceLimitFatalError,
      "UnableToCreateColormap",image->filename);
  map_info->colormap=colormap;
  return(colormap);
}

#endif
