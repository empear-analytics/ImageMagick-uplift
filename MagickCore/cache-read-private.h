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

  MagickCore private methods of cache.c: the pixel reader,
  ReadPixelCachePixels; included by that file only.
*/
#ifndef MAGICKCORE_CACHE_READ_PRIVATE_H
#define MAGICKCORE_CACHE_READ_PRIVATE_H

typedef struct _CacheReadSpan
{
  MagickOffsetType
    offset;

  MagickSizeType
    extent,
    length;

  size_t
    rows;
} CacheReadSpan;

static MagickBooleanType SetCacheReadSpan(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheReadSpan *span)
{
  size_t
    number_channels;

  if (IsValidPixelOffset(nexus_info->region.y,cache_info->columns) == MagickFalse)
    return(MagickFalse);
  span->offset=nexus_info->region.y*(MagickOffsetType) cache_info->columns;
  if ((span->offset/(ssize_t) cache_info->columns) != nexus_info->region.y)
    return(MagickFalse);
  span->offset+=nexus_info->region.x;
  number_channels=cache_info->number_channels;
  span->length=(MagickSizeType) number_channels*nexus_info->region.width*
    sizeof(Quantum);
  if ((span->length/number_channels/sizeof(Quantum)) != nexus_info->region.width)
    return(MagickFalse);
  span->rows=nexus_info->region.height;
  span->extent=span->length*span->rows;
  if ((span->extent == 0) || ((span->extent/span->length) != span->rows))
    return(MagickFalse);
  return(MagickTrue);
}

static ssize_t ReadMemoryCachePixels(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheReadSpan *span,
  Quantum *magick_restrict q)
{
  Quantum
    *magick_restrict p;

  ssize_t
    y;

  if (IsMemoryRegionContiguous(cache_info,nexus_info,span->extent) !=
      MagickFalse)
    {
      span->length=span->extent;
      span->rows=1UL;
    }
  p=cache_info->pixels+(MagickOffsetType) cache_info->number_channels*
    span->offset;
  for (y=0; y < (ssize_t) span->rows; y++)
  {
    (void) memcpy(q,p,(size_t) span->length);
    p+=(ptrdiff_t) (cache_info->number_channels*cache_info->columns);
    q+=(ptrdiff_t) (cache_info->number_channels*nexus_info->region.width);
  }
  return(y);
}

static ssize_t ReadDiskCachePixels(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheReadSpan *span,
  Quantum *magick_restrict q)
{
  MagickOffsetType
    count;

  ssize_t
    y;

  if ((cache_info->columns == nexus_info->region.width) &&
      (span->extent <= MagickMaxBufferExtent))
    {
      span->length=span->extent;
      span->rows=1UL;
    }
  for (y=0; y < (ssize_t) span->rows; y++)
  {
    count=ReadPixelCacheRegion(cache_info,cache_info->offset+span->offset*
      (MagickOffsetType) cache_info->number_channels*(MagickOffsetType)
      sizeof(*q),span->length,(unsigned char *) q);
    if (count != (MagickOffsetType) span->length)
      break;
    span->offset+=(MagickOffsetType) cache_info->columns;
    q+=(ptrdiff_t) (cache_info->number_channels*nexus_info->region.width);
  }
  return(y);
}

static ssize_t ReadDistributedCachePixels(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheReadSpan *span,
  Quantum *magick_restrict q)
{
  MagickOffsetType
    count;

  RectangleInfo
    region;

  ssize_t
    y;

  region=nexus_info->region;
  if ((cache_info->columns != nexus_info->region.width) ||
      (span->extent > MagickMaxBufferExtent))
    region.height=1UL;
  else
    {
      span->length=span->extent;
      span->rows=1UL;
    }
  for (y=0; y < (ssize_t) span->rows; y++)
  {
    count=ReadDistributePixelCachePixels((DistributeCacheInfo *)
      cache_info->server_info,&region,span->length,(unsigned char *) q);
    if (count != (MagickOffsetType) span->length)
      break;
    q+=(ptrdiff_t) (cache_info->number_channels*nexus_info->region.width);
    region.y++;
  }
  return(y);
}

static ssize_t ReadCacheSpanPixels(CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheReadSpan *span)
{
  Quantum
    *magick_restrict q;

  ssize_t
    y;

  y=0;
  q=nexus_info->pixels;
  switch (cache_info->type)
  {
    case MemoryCache:
    case MapCache:
    {
      /*
        Read pixels from memory.
      */
      y=ReadMemoryCachePixels(cache_info,nexus_info,span,q);
      break;
    }
    case DiskCache:
    {
      /*
        Read pixels from disk.
      */
      y=ReadDiskCachePixels(cache_info,nexus_info,span,q);
      if (IsFileDescriptorLimitExceeded() != MagickFalse)
        (void) ClosePixelCacheOnDisk(cache_info);
      UnlockSemaphoreInfo(cache_info->file_semaphore);
      break;
    }
    case DistributedCache:
    {
      /*
        Read pixels from distributed cache.
      */
      LockSemaphoreInfo(cache_info->file_semaphore);
      y=ReadDistributedCachePixels(cache_info,nexus_info,span,q);
      UnlockSemaphoreInfo(cache_info->file_semaphore);
      break;
    }
    default:
      break;
  }
  return(y);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
+   R e a d P i x e l C a c h e P i x e l s                                   %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  ReadPixelCachePixels() reads pixels from the specified region of the pixel
%  cache.
%
%  The format of the ReadPixelCachePixels() method is:
%
%      MagickBooleanType ReadPixelCachePixels(CacheInfo *cache_info,
%        NexusInfo *nexus_info,ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o cache_info: the pixel cache.
%
%    o nexus_info: the cache nexus to read the pixels.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static MagickBooleanType ReadPixelCachePixels(
  CacheInfo *magick_restrict cache_info,NexusInfo *magick_restrict nexus_info,
  ExceptionInfo *exception)
{
  CacheReadSpan
    span;

  ssize_t
    y;

  if (nexus_info->authentic_pixel_cache != MagickFalse)
    return(MagickTrue);
  if (SetCacheReadSpan(cache_info,nexus_info,&span) == MagickFalse)
    return(MagickFalse);
  if ((cache_info->type == DiskCache) &&
      (LockPixelCacheOnDisk(cache_info,exception) == MagickFalse))
    return(MagickFalse);
  y=ReadCacheSpanPixels(cache_info,nexus_info,&span);
  if (y < (ssize_t) span.rows)
    {
      ThrowFileException(exception,CacheError,"UnableToReadPixelCache",
        cache_info->cache_filename);
      return(MagickFalse);
    }
  LogPixelCacheNexusRegion(cache_info,nexus_info);
  return(MagickTrue);
}

#endif
