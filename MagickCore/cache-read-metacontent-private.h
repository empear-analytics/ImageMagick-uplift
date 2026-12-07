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

  MagickCore private methods of cache.c: the metacontent reader,
  ReadPixelCacheMetacontent; included by that file only.
*/
#ifndef MAGICKCORE_CACHE_READ_METACONTENT_PRIVATE_H
#define MAGICKCORE_CACHE_READ_METACONTENT_PRIVATE_H

typedef struct _CacheMetacontentReadSpan
{
  MagickOffsetType
    offset;

  MagickSizeType
    extent,
    length;

  size_t
    rows;
} CacheMetacontentReadSpan;

static ssize_t ReadMemoryCacheMetacontent(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheMetacontentReadSpan *span,
  unsigned char *magick_restrict q)
{
  unsigned char
    *magick_restrict p;

  ssize_t
    y;

  if (IsMemoryRegionContiguous(cache_info,nexus_info,span->extent) !=
      MagickFalse)
    {
      span->length=span->extent;
      span->rows=1UL;
    }
  p=(unsigned char *) cache_info->metacontent+span->offset*(MagickOffsetType)
    cache_info->metacontent_extent;
  for (y=0; y < (ssize_t) span->rows; y++)
  {
    (void) memcpy(q,p,(size_t) span->length);
    p+=(ptrdiff_t) (cache_info->metacontent_extent*cache_info->columns);
    q+=(ptrdiff_t) (cache_info->metacontent_extent*
      nexus_info->region.width);
  }
  return(y);
}

static ssize_t ReadDiskCacheMetacontent(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheMetacontentReadSpan *span,
  unsigned char *magick_restrict q)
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
  span->extent=(MagickSizeType) cache_info->columns*cache_info->rows;
  for (y=0; y < (ssize_t) span->rows; y++)
  {
    count=ReadPixelCacheRegion(cache_info,cache_info->offset+
      (MagickOffsetType) span->extent*(MagickOffsetType)
      cache_info->number_channels*(MagickOffsetType) sizeof(Quantum)+
      span->offset*(MagickOffsetType) cache_info->metacontent_extent,
      span->length,(unsigned char *) q);
    if (count != (MagickOffsetType) span->length)
      break;
    span->offset+=(MagickOffsetType) cache_info->columns;
    q+=(ptrdiff_t) (cache_info->metacontent_extent*
      nexus_info->region.width);
  }
  return(y);
}

static ssize_t ReadDistributedCacheMetacontent(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheMetacontentReadSpan *span,
  unsigned char *magick_restrict q)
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
    count=ReadDistributePixelCacheMetacontent((DistributeCacheInfo *)
      cache_info->server_info,&region,span->length,(unsigned char *) q);
    if (count != (MagickOffsetType) span->length)
      break;
    q+=(ptrdiff_t) (cache_info->metacontent_extent*
      nexus_info->region.width);
    region.y++;
  }
  return(y);
}

static ssize_t ReadCacheSpanMetacontent(CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheMetacontentReadSpan *span)
{
  ssize_t
    y;

  unsigned char
    *magick_restrict q;

  y=0;
  q=(unsigned char *) nexus_info->metacontent;
  switch (cache_info->type)
  {
    case MemoryCache:
    case MapCache:
    {
      /*
        Read meta-content from memory.
      */
      y=ReadMemoryCacheMetacontent(cache_info,nexus_info,span,q);
      break;
    }
    case DiskCache:
    {
      /*
        Read meta content from disk.
      */
      y=ReadDiskCacheMetacontent(cache_info,nexus_info,span,q);
      if (IsFileDescriptorLimitExceeded() != MagickFalse)
        (void) ClosePixelCacheOnDisk(cache_info);
      UnlockSemaphoreInfo(cache_info->file_semaphore);
      break;
    }
    case DistributedCache:
    {
      /*
        Read metacontent from distributed cache.
      */
      LockSemaphoreInfo(cache_info->file_semaphore);
      y=ReadDistributedCacheMetacontent(cache_info,nexus_info,span,q);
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
+   R e a d P i x e l C a c h e M e t a c o n t e n t                         %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  ReadPixelCacheMetacontent() reads metacontent from the specified region of
%  the pixel cache.
%
%  The format of the ReadPixelCacheMetacontent() method is:
%
%      MagickBooleanType ReadPixelCacheMetacontent(CacheInfo *cache_info,
%        NexusInfo *nexus_info,ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o cache_info: the pixel cache.
%
%    o nexus_info: the cache nexus to read the metacontent.
%
%    o exception: return any errors or warnings in this structure.
%
*/

static MagickBooleanType ReadPixelCacheMetacontent(
  CacheInfo *magick_restrict cache_info,NexusInfo *magick_restrict nexus_info,
  ExceptionInfo *exception)
{
  CacheMetacontentReadSpan
    span;

  ssize_t
    y;

  if (cache_info->metacontent_extent == 0)
    return(MagickFalse);
  if (nexus_info->authentic_pixel_cache != MagickFalse)
    return(MagickTrue);
  if (IsValidPixelOffset(nexus_info->region.y,cache_info->columns) == MagickFalse)
    return(MagickFalse);
  span.offset=nexus_info->region.y*(MagickOffsetType) cache_info->columns+
    nexus_info->region.x;
  span.length=(MagickSizeType) nexus_info->region.width*
    cache_info->metacontent_extent;
  span.extent=span.length*nexus_info->region.height;
  span.rows=nexus_info->region.height;
  if ((cache_info->type == DiskCache) &&
      (LockPixelCacheOnDisk(cache_info,exception) == MagickFalse))
    return(MagickFalse);
  y=ReadCacheSpanMetacontent(cache_info,nexus_info,&span);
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
