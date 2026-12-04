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

  MagickCore private methods of cache.c: the pixel cache clone's thread count,
  its morphology predicates and its channel-map copy, IsNonMemoryCachePair to
  ClonePixelCacheChannels; included by that file only.
*/
#ifndef MAGICKCORE_CACHE_CLONE_MORPHOLOGY_PRIVATE_H
#define MAGICKCORE_CACHE_CLONE_MORPHOLOGY_PRIVATE_H

#if defined(MAGICKCORE_OPENMP_SUPPORT)
static inline MagickBooleanType IsNonMemoryCachePair(const CacheInfo *source,
  const CacheInfo *destination)
{
  return((((source->type != MemoryCache) && (source->type != MapCache)) ||
    ((destination->type != MemoryCache) &&
    (destination->type != MapCache))) ? MagickTrue : MagickFalse);
}

static inline int GetCacheNumberThreads(const CacheInfo *source,
  const CacheInfo *destination,const size_t chunk,const int factor)
{
  size_t
    max_threads = (size_t) GetMagickResourceLimit(ThreadResource),
    number_threads = 1UL,
    workload_factor = 64UL << factor;
  
  /*
    Determine number of threads based on workload.
  */
  number_threads=(chunk <= workload_factor) ? 1UL :
    (chunk >= (workload_factor << 6)) ? max_threads :
    1UL+(chunk-workload_factor)*(max_threads-1L)/(((workload_factor << 6))-1L);
  /*
    Limit threads for non-memory or non-map cache sources/destinations.
  */
  if (IsNonMemoryCachePair(source,destination) != MagickFalse)
    number_threads=MagickMin(number_threads,4);
  return((int) number_threads);
}
#endif

static inline MagickBooleanType IsSameCacheGeometry(
  const CacheInfo *cache_info,const CacheInfo *clone_info)
{
  return(((cache_info->storage_class == clone_info->storage_class) &&
    (cache_info->colorspace == clone_info->colorspace) &&
    (cache_info->alpha_trait == clone_info->alpha_trait) &&
    (cache_info->channels == clone_info->channels) &&
    (cache_info->columns == clone_info->columns) &&
    (cache_info->rows == clone_info->rows) &&
    (cache_info->number_channels == clone_info->number_channels)) ?
    MagickTrue : MagickFalse);
}

static inline MagickBooleanType IsSameCacheMorphology(
  const CacheInfo *cache_info,const CacheInfo *clone_info,const size_t length)
{
  return(((IsSameCacheGeometry(cache_info,clone_info) != MagickFalse) &&
    (memcmp(cache_info->channel_map,clone_info->channel_map,length) == 0) &&
    (cache_info->metacontent_extent == clone_info->metacontent_extent)) ?
    MagickTrue : MagickFalse);
}

static inline MagickBooleanType IsMemoryCachePair(const CacheInfo *cache_info,
  const CacheInfo *clone_info)
{
  return((((cache_info->type == MemoryCache) ||
    (cache_info->type == MapCache)) &&
    ((clone_info->type == MemoryCache) ||
    (clone_info->type == MapCache))) ? MagickTrue : MagickFalse);
}

static Quantum *ClonePixelCacheChannel(
  const CacheInfo *magick_restrict cache_info,
  const CacheInfo *magick_restrict clone_info,const Quantum *magick_restrict p,
  Quantum *magick_restrict q)
{
  ssize_t
    i;

  for (i=0; i < (ssize_t) clone_info->number_channels; i++)
  {
    PixelChannel
      channel;

    PixelTrait
      traits;

    channel=clone_info->channel_map[i].channel;
    traits=cache_info->channel_map[channel].traits;
    if (traits != UndefinedPixelTrait)
      *q=*(p+cache_info->channel_map[channel].offset);
    q++;
  }
  return(q);
}

static void ClonePixelCacheChannels(const CacheInfo *magick_restrict cache_info,
  const CacheInfo *magick_restrict clone_info,const Quantum *magick_restrict p,
  Quantum *magick_restrict q)
{
  ssize_t
    x;

  for (x=0; x < (ssize_t) cache_info->columns; x++)
  {
    if (x == (ssize_t) clone_info->columns)
      break;
    q=ClonePixelCacheChannel(cache_info,clone_info,p,q);
    p+=(ptrdiff_t) cache_info->number_channels;
  }
}

#endif
