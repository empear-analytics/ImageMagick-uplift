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
  colour definers, from XColormapContext to XDefineTrueColors; included by
  that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_COLORMAP_DEFINE_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_COLORMAP_DEFINE_PRIVATE_H

typedef struct _XColormapContext
{
  Display
    *display;

  XVisualInfo
    *visual_info;

  XResourceInfo
    *resource_info;

  Image
    *image;

  XStandardColormap
    *map_info;

  XPixelInfo
    *pixel;

  ExceptionInfo
    *exception;
} XColormapContext;

static void XImproveColorRecovery(const XColormapContext *context,
  const size_t number_colors)
{
  Display
    *const display = context->display;

  XVisualInfo
    *const visual_info = context->visual_info;

  XResourceInfo
    *const resource_info = context->resource_info;

  Image
    *const image = context->image;

  XStandardColormap
    *const map_info = context->map_info;

  XPixelInfo
    *const pixel = context->pixel;

  ExceptionInfo
    *const exception = context->exception;

  if (((map_info->red_max*map_info->green_max*map_info->blue_max) != 0) &&
      (IsColorRecoveryDither(image,resource_info,number_colors) != MagickFalse))
    {
      Image
        *affinity_image;

      Quantum
        *magick_restrict q;

      /*
        Improve image appearance with error diffusion.
      */
      affinity_image=AcquireImage((ImageInfo *) NULL,exception);
      if (affinity_image == (Image *) NULL)
        ThrowXWindowFatalException(ResourceLimitFatalError,
          "UnableToDitherImage",image->filename);
      affinity_image->columns=number_colors;
      affinity_image->rows=1;
      /*
        Initialize colormap image.
      */
      q=QueueAuthenticPixels(affinity_image,0,0,affinity_image->columns,
        1,exception);
      if (q != (Quantum *) NULL)
        {
          SetAffinityColormap(affinity_image,map_info,number_colors,q);
          (void) SyncAuthenticPixels(affinity_image,exception);
          (void) RemapImage(resource_info->quantize_info,image,
            affinity_image,exception);
        }
      {
        const XPixelInfoSource
          pixel_source = { visual_info, map_info, resource_info };

        XGetPixelInfo(display,&pixel_source,image,pixel);
      }
      (void) SetImageStorageClass(image,DirectClass,exception);
      affinity_image=DestroyImage(affinity_image);
    }
}

typedef struct _XColormapTargets
{
  size_t
    *number_colors;

  XColor
    **colors;

  Colormap
    *colormap;
} XColormapTargets;

static void XDefineGrayScaleColors(const XColormapContext *context,
  const XColormapTargets *targets)
{
  size_t
    *const number_colors = targets->number_colors;

  XColor
    **const colors = targets->colors;

  Colormap
    *const colormap = targets->colormap;

  Status
    status;

  unsigned int
    colormap_type;

  /*
    Define Standard Colormap for GrayScale or PseudoColor visual.
  */
  (*number_colors)=context->image->colors;
  (*colors)=(XColor *) AcquireQuantumMemory((size_t)
    context->visual_info->colormap_size,sizeof(*(*colors)));
  if ((*colors) == (XColor *) NULL)
    ThrowXWindowFatalException(ResourceLimitFatalError,
      "UnableToCreateColormap",context->image->filename);
  /*
    Preallocate our GUI colors.
  */
  XAllocGuiColors(context->display,(*colormap),context->pixel);
  /*
    Determine if image colors will "fit" into X server colormap.
  */
  colormap_type=context->resource_info->colormap;
  status=XAllocColorCells(context->display,(*colormap),MagickFalse,(unsigned long *)
    NULL,0,context->pixel->pixels,(unsigned int) context->image->colors);
  if (status != False)
    colormap_type=PrivateColormap;
  if (colormap_type == SharedColormap)
    {
      DiversityPacket
        *diversity;

      XSharedColormapSource
        shared_source;

      /*
        Define Standard colormap for shared GrayScale or PseudoColor visual.
      */
      diversity=(DiversityPacket *) AcquireQuantumMemory(context->image->colors,
        sizeof(*diversity));
      if (diversity == (DiversityPacket *) NULL)
        ThrowXWindowFatalException(ResourceLimitFatalError,
          "UnableToCreateColormap",context->image->filename);
      shared_source.display=context->display;
      shared_source.visual_info=context->visual_info;
      shared_source.colormap=(*colormap);
      shared_source.image=context->image;
      shared_source.pixel=context->pixel;
      shared_source.colors=(*colors);
      shared_source.diversity=diversity;
      shared_source.exception=context->exception;
      (*number_colors)=XAllocSharedColors(&shared_source,(*number_colors));
      diversity=(DiversityPacket *) RelinquishMagickMemory(diversity);
      return;
    }
  /*
    Define Standard colormap for private GrayScale or PseudoColor visual.
  */
  if (status == False)
    {
      XDefaultColorSource
        default_source;

      /*
        Not enough colormap entries in the colormap-- Create a new colormap.
      */
      (*colormap)=XCreatePrivateColormap(context->display,context->visual_info,context->map_info,context->image);
      default_source.display=context->display;
      default_source.visual_info=context->visual_info;
      default_source.colormap=(*colormap);
      default_source.image=context->image;
      default_source.pixel=context->pixel;
      default_source.colors=(*colors);
      (*number_colors)=XRetainDefaultColors(&default_source,(*number_colors));
      (void) XAllocColorCells(context->display,(*colormap),MagickFalse,
        (unsigned long *) NULL,0,context->pixel->pixels,(unsigned int)
        context->image->colors);
    }
  /*
    Store the image colormap.
  */
  XStoreImageColors(context->visual_info,context->image,context->pixel,(*colors));
  (void) XStoreColors(context->display,(*colormap),(*colors),(int) context->image->colors);
}

static void XDefineStaticColors(const XColormapContext *context,
  const XColormapTargets *targets)
{
  Display
    *const display = context->display;

  XVisualInfo
    *const visual_info = context->visual_info;

  Image
    *const image = context->image;

  XPixelInfo
    *const pixel = context->pixel;

  size_t
    *const number_colors = targets->number_colors;

  XColor
    **const colors = targets->colors;

  Colormap
    *const colormap = targets->colormap;

  XStaticColorSource
    static_source;

  /*
    Define Standard Colormap for StaticGray or StaticColor visual.
  */
  (*number_colors)=image->colors;
  (*colors)=(XColor *) AcquireQuantumMemory((size_t)
    visual_info->colormap_size,sizeof(*(*colors)));
  if ((*colors) == (XColor *) NULL)
    ThrowXWindowFatalException(ResourceLimitFatalError,
      "UnableToCreateColormap",image->filename);
  static_source.display=display;
  static_source.visual_info=visual_info;
  static_source.image=image;
  (*colormap)=XAllocStaticColors(&static_source,(*colormap),pixel,(*colors));
}

static void XDefineTrueColors(const XColormapContext *context,
  const Colormap colormap,const XColormapTargets *targets)
{
  Display
    *const display = context->display;

  XVisualInfo
    *const visual_info = context->visual_info;

  Image
    *const image = context->image;

  XStandardColormap
    *const map_info = context->map_info;

  size_t
    *const number_colors = targets->number_colors;

  XColor
    **const colors = targets->colors;

  XTrueColorSource
    source;

  source.display=display;
  source.visual_info=visual_info;
  source.colormap=colormap;
  source.map_info=map_info;
  source.image=image;
  XAllocateColorRamp(&source,number_colors,colors);
  XStoreTrueColors(&source,(*colors),(*number_colors));
}

#endif
