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

  MagickCore private methods of xwindow-image.c: XMakePixmap and the
  XMakeStandardColormap diversity helpers, from XLogPixmap to
  SetAffinityColormap; included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_PIXMAP_DIVERSITY_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_PIXMAP_DIVERSITY_PRIVATE_H

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   X M a k e P i x m a p                                                     %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  XMakePixmap() creates an X11 pixmap.
%
%  The format of the XMakePixmap method is:
%
%      void XMakeStandardColormap(Display *display,XVisualInfo *visual_info,
%        XResourceInfo *resource_info,Image *image,XStandardColormap *map_info,
%        XPixelInfo *pixel)
%
%  A description of each parameter follows:
%
%    o resource_info: Specifies a pointer to a X11 XResourceInfo structure.
%
%    o display: Specifies a connection to an X server; returned from
%      XOpenDisplay.
%
%    o window: Specifies a pointer to a XWindowInfo structure.
%
*/
static void XLogPixmap(const unsigned int width,const unsigned int height)
{
  if ((GetLogEventMask() & X11Event) != 0)
    {
      (void) LogMagickEvent(X11Event,GetMagickModule(),"Pixmap:");
      (void) LogMagickEvent(X11Event,GetMagickModule(),"  width, height: %ux%u",
        width,height);
    }
}

static MagickBooleanType XMakePixmap(Display *display,
  const XResourceInfo *resource_info,XWindowInfo *window)
{
  unsigned int
    height,
    width;

  assert(display != (Display *) NULL);
  assert(resource_info != (XResourceInfo *) NULL);
  assert(window != (XWindowInfo  *) NULL);
  if (IsEventLogging() != MagickFalse)
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"...");
  if (window->pixmap != (Pixmap) NULL)
    {
      /*
        Destroy previous X pixmap.
      */
      (void) XFreePixmap(display,window->pixmap);
      window->pixmap=(Pixmap) NULL;
    }
  if (window->use_pixmap == MagickFalse)
    return(MagickFalse);
  if (window->ximage == (XImage *) NULL)
    return(MagickFalse);
  /*
    Display busy cursor.
  */
  (void) XCheckDefineCursor(display,window->id,window->busy_cursor);
  (void) XFlush(display);
  /*
    Create pixmap.
  */
  width=(unsigned int) window->ximage->width;
  height=(unsigned int) window->ximage->height;
  window->pixmap=XCreatePixmap(display,window->id,width,height,window->depth);
  if (window->pixmap == (Pixmap) NULL)
    {
      /*
        Unable to allocate pixmap.
      */
      (void) XCheckDefineCursor(display,window->id,window->cursor);
      return(MagickFalse);
    }
  /*
    Copy X image to pixmap.
  */
#if defined(MAGICKCORE_HAVE_SHARED_MEMORY)
  if (window->shared_memory)
    (void) XShmPutImage(display,window->pixmap,window->annotate_context,
      window->ximage,0,0,0,0,width,height,MagickTrue);
#endif
  if (window->shared_memory == MagickFalse)
    (void) XPutImage(display,window->pixmap,window->annotate_context,
      window->ximage,0,0,0,0,width,height);
  XLogPixmap(width,height);
  /*
    Restore cursor.
  */
  (void) XCheckDefineCursor(display,window->id,window->cursor);
  return(MagickTrue);
}


#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline double DiversityPixelIntensity(
  const DiversityPacket *pixel)
{
  double
    intensity;

  intensity=0.212656*(double) pixel->red+0.715158*(double) pixel->green+
    0.072186*(double) pixel->blue;
  return(intensity);
}

static int IntensityCompare(const void *x,const void *y)
{
  DiversityPacket
    *color_1,
    *color_2;

  int
    diversity;

  color_1=(DiversityPacket *) x;
  color_2=(DiversityPacket *) y;
  diversity=(int) (DiversityPixelIntensity(color_2)-
    DiversityPixelIntensity(color_1));
  return(diversity);
}

static int PopularityCompare(const void *x,const void *y)
{
  DiversityPacket
    *color_1,
    *color_2;

  color_1=(DiversityPacket *) x;
  color_2=(DiversityPacket *) y;
  return((int) color_2->count-(int) color_1->count);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

static inline Quantum ScaleXToQuantum(const size_t x,
  const size_t scale)
{
  return((Quantum) (((double) QuantumRange*x)/scale+0.5));
}

static inline MagickBooleanType IsColorRecoveryDither(const Image *image,
  const XResourceInfo *resource_info,const size_t number_colors)
{
  return((((image->alpha_trait & BlendPixelTrait) == 0) &&
    (resource_info->color_recovery == MagickFalse) &&
    (resource_info->quantize_info->dither_method != NoDitherMethod) &&
    (number_colors < MaxColormapSize)) ? MagickTrue : MagickFalse);
}

static void SetAffinityColormap(Image *affinity_image,
  const XStandardColormap *map_info,const size_t number_colors,Quantum *q)
{
  ssize_t
    i;

  for (i=0; i < (ssize_t) number_colors; i++)
  {
    SetPixelRed(affinity_image,(Quantum) 0,q);
    if (map_info->red_max != 0)
      SetPixelRed(affinity_image,ScaleXToQuantum((size_t)
        (i/(ssize_t) map_info->red_mult),map_info->red_max),q);
    SetPixelGreen(affinity_image,(Quantum) 0,q);
    if (map_info->green_max != 0)
      SetPixelGreen(affinity_image,ScaleXToQuantum((size_t)
        ((i/(ssize_t) map_info->green_mult) % (ssize_t)
        (map_info->green_max+1)),map_info->green_max),q);
    SetPixelBlue(affinity_image,(Quantum) 0,q);
    if (map_info->blue_max != 0)
      SetPixelBlue(affinity_image,ScaleXToQuantum((size_t)
        (i % (ssize_t) map_info->green_mult),map_info->blue_max),
        q);
    SetPixelAlpha(affinity_image,TransparentAlpha,q);
    q+=(ptrdiff_t) GetPixelChannels(affinity_image);
  }
}

#endif
