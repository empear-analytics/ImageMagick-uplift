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

  MagickCore private methods of cache.c: the nexus clip mask, ClipPixelChannels
  to ClipPixelCacheNexus, with the NexusMaskSide selector and the mask pass
  ApplyNexusMask that cache-open-private.h's MaskPixelCacheNexus shares;
  included by that file only.
*/
#ifndef MAGICKCORE_CACHE_CLIP_PRIVATE_H
#define MAGICKCORE_CACHE_CLIP_PRIVATE_H

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
+   C l i p P i x e l C a c h e N e x u s                                     %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  ClipPixelCacheNexus() clips the cache nexus as defined by the image clip
%  mask.  The method returns MagickTrue if the pixel region is clipped,
%  otherwise MagickFalse.
%
%  The format of the ClipPixelCacheNexus() method is:
%
%      MagickBooleanType ClipPixelCacheNexus(Image *image,NexusInfo *nexus_info,
%        ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o nexus_info: the cache nexus to clip.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static void ClipPixelChannels(const Image *image,const double mask,
  const Quantum *magick_restrict p,Quantum *magick_restrict q)
{
  double
    mask_alpha,
    dst_alpha;

  Quantum
    src_alpha;

  ssize_t
    i;

  src_alpha=GetPixelAlpha(image,p);
  mask_alpha=QuantumScale*mask*(double) src_alpha;
  dst_alpha=(double) GetPixelAlpha(image,q);
  for (i=0; i < (ssize_t) image->number_channels; i++)
  {
    PixelTrait
      traits;

    PixelChannel channel = GetPixelChannelChannel(image,i);
    if (channel == AlphaPixelChannel)
      continue;
    traits=GetPixelChannelTraits(image,channel);
    if ((traits & UpdatePixelTrait) == 0)
      continue;
    q[i]=ClampToQuantum(MagickOver_((double) p[i],mask_alpha,
      (double) q[i],dst_alpha));
  }
  SetPixelAlpha(image,src_alpha,q);
}

static void ClipNexusPixel(const Image *image,
  const Quantum *magick_restrict p,Quantum *magick_restrict q)
{
  double
    mask;

  mask=(double) GetPixelWriteMask(image,p);
  if (fabs(mask) >= MagickEpsilon)
    ClipPixelChannels(image,mask,p,q);
}

typedef enum
{
  ClipNexusMask,
  CompositeNexusMask
} NexusMaskSide;

static void
  MaskNexusPixel(const Image *,const Quantum *magick_restrict,
    Quantum *magick_restrict);

static MagickBooleanType ApplyNexusMaskPixels(Image *image,
  NexusInfo *nexus_info,const NexusMaskSide side,ExceptionInfo *exception)
{
  Quantum
    *magick_restrict p,
    *magick_restrict q;

  ssize_t
    y;

  {
    const AuthenticPixelCacheRegion
      region = { nexus_info->region.x, nexus_info->region.y,
        nexus_info->region.width, nexus_info->region.height,
        nexus_info->virtual_nexus };

    p=GetAuthenticPixelCacheNexus(image,&region,exception);
  }
  q=nexus_info->pixels;
  if ((p == (Quantum *) NULL) || (q == (Quantum *) NULL))
    return(MagickFalse);
  for (y=0; y < (ssize_t) nexus_info->region.height; y++)
  {
    ssize_t
      x;

    for (x=0; x < (ssize_t) nexus_info->region.width; x++)
    {
      ((side == ClipNexusMask) ? ClipNexusPixel(image,p,q) :
        MaskNexusPixel(image,p,q));
      p+=(ptrdiff_t) GetPixelChannels(image);
      q+=(ptrdiff_t) GetPixelChannels(image);
    }
  }
  return(MagickTrue);
}

static inline MagickBooleanType ApplyNexusMask(Image *image,
  NexusInfo *nexus_info,const NexusMaskSide side,ExceptionInfo *exception)
{
  CacheInfo
    *magick_restrict cache_info;

  /*
    Apply clip mask.
  */
  if (IsEventLogging() != MagickFalse)
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"%s",image->filename);
  if ((image->channels & ((side == ClipNexusMask) ?
    WriteMaskChannel : CompositeMaskChannel)) == 0)
    return(MagickTrue);
  if ((nexus_info->region.width == 0) || (nexus_info->region.height == 0))
    return(MagickTrue);
  cache_info=(CacheInfo *) image->cache;
  if (cache_info == ((side == ClipNexusMask) ? (CacheInfo *) NULL :
      (Cache) NULL))
    return(MagickFalse);
  return(ApplyNexusMaskPixels(image,nexus_info,side,exception));
}

static MagickBooleanType ClipPixelCacheNexus(Image *image,
  NexusInfo *nexus_info,ExceptionInfo *exception)
{
  return(ApplyNexusMask(image,nexus_info,ClipNexusMask,exception));
}

#endif
