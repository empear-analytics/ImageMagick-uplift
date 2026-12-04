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

  MagickCore private methods of cache.c: the metacontent writer,
  WritePixelCacheMetacontent; included by that file only.
*/
#ifndef MAGICKCORE_CACHE_WRITE_METACONTENT_PRIVATE_H
#define MAGICKCORE_CACHE_WRITE_METACONTENT_PRIVATE_H

typedef struct _CacheMetacontentWriteSpan
{
  MagickOffsetType
    offset;

  MagickSizeType
    extent,
    length;

  size_t
    rows;
} CacheMetacontentWriteSpan;

static ssize_t WriteMemoryCacheMetacontent(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheMetacontentWriteSpan *span,
  const unsigned char *magick_restrict p)
{
  unsigned char
    *magick_restrict q;

  ssize_t
    y;

  if (IsMemoryRegionContiguous(cache_info,nexus_info,span->extent) !=
      MagickFalse)
    {
      span->length=span->extent;
      span->rows=1UL;
    }
  q=(unsigned char *) cache_info->metacontent+span->offset*
    (MagickOffsetType) cache_info->metacontent_extent;
  for (y=0; y < (ssize_t) span->rows; y++)
  {
    (void) memcpy(q,p,(size_t) span->length);
    p+=(ptrdiff_t) (nexus_info->region.width*
      cache_info->metacontent_extent);
    q+=(ptrdiff_t) (cache_info->columns*cache_info->metacontent_extent);
  }
  return(y);
}

static ssize_t WriteDiskCacheMetacontent(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheMetacontentWriteSpan *span,
  const unsigned char *magick_restrict p)
{
  MagickOffsetType
    count;

  ssize_t
    y;

  if (IsDiskRegionContiguous(cache_info,nexus_info,span->extent) != MagickFalse)
    {
      span->length=span->extent;
      span->rows=1UL;
    }
  span->extent=(MagickSizeType) cache_info->columns*cache_info->rows;
  for (y=0; y < (ssize_t) span->rows; y++)
  {
    count=WritePixelCacheRegion(cache_info,cache_info->offset+
      (MagickOffsetType) span->extent*(MagickOffsetType)
      cache_info->number_channels*(MagickOffsetType) sizeof(Quantum)+
      span->offset*(MagickOffsetType) cache_info->metacontent_extent,
      span->length,(const unsigned char *) p);
    if (count != (MagickOffsetType) span->length)
      break;
    p+=(ptrdiff_t) (cache_info->metacontent_extent*
      nexus_info->region.width);
    span->offset+=(MagickOffsetType) cache_info->columns;
  }
  return(y);
}

static ssize_t WriteDistributedCacheMetacontent(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheMetacontentWriteSpan *span,
  const unsigned char *magick_restrict p)
{
  MagickOffsetType
    count;

  RectangleInfo
    region;

  ssize_t
    y;

  region=nexus_info->region;
  if (IsDistributedRegionSplit(cache_info,nexus_info,span->extent) !=
      MagickFalse)
    region.height=1UL;
  else
    {
      span->length=span->extent;
      span->rows=1UL;
    }
  for (y=0; y < (ssize_t) span->rows; y++)
  {
    count=WriteDistributePixelCacheMetacontent((DistributeCacheInfo *)
      cache_info->server_info,&region,span->length,(const unsigned char *) p);
    if (count != (MagickOffsetType) span->length)
      break;
    p+=(ptrdiff_t) (cache_info->metacontent_extent*
      nexus_info->region.width);
    region.y++;
  }
  return(y);
}

static ssize_t WriteCacheSpanMetacontent(CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,CacheMetacontentWriteSpan *span)
{
  const unsigned char
    *magick_restrict p;

  ssize_t
    y;

  y=0;
  p=(unsigned char *) nexus_info->metacontent;
  switch (cache_info->type)
  {
    case MemoryCache:
    case MapCache:
    {
      /*
        Write associated pixels to memory.
      */
      y=WriteMemoryCacheMetacontent(cache_info,nexus_info,span,p);
      break;
    }
    case DiskCache:
    {
      /*
        Write associated pixels to disk.
      */
      y=WriteDiskCacheMetacontent(cache_info,nexus_info,span,p);
      UnlockPixelCacheOnDisk(cache_info);
      break;
    }
    case DistributedCache:
    {
      /*
        Write metacontent to distributed cache.
      */
      LockSemaphoreInfo(cache_info->file_semaphore);
      y=WriteDistributedCacheMetacontent(cache_info,nexus_info,span,p);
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
+   W r i t e P i x e l C a c h e M e t a c o n t e n t                       %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  WritePixelCacheMetacontent() writes the meta-content to the specified region
%  of the pixel cache.
%
%  The format of the WritePixelCacheMetacontent() method is:
%
%      MagickBooleanType WritePixelCacheMetacontent(CacheInfo *cache_info,
%        NexusInfo *nexus_info,ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o cache_info: the pixel cache.
%
%    o nexus_info: the cache nexus to write the meta-content.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static MagickBooleanType WritePixelCacheMetacontent(CacheInfo *cache_info,
  NexusInfo *magick_restrict nexus_info,ExceptionInfo *exception)
{
  CacheMetacontentWriteSpan
    span;

  ssize_t
    y;

  if (cache_info->metacontent_extent == 0)
    return(MagickFalse);
  if (nexus_info->authentic_pixel_cache != MagickFalse)
    return(MagickTrue);
  if (nexus_info->metacontent == (unsigned char *) NULL)
    return(MagickFalse);
  if (IsValidPixelOffset(nexus_info->region.y,cache_info->columns) == MagickFalse)
    return(MagickFalse);
  span.offset=nexus_info->region.y*(MagickOffsetType) cache_info->columns+
    nexus_info->region.x;
  span.length=(MagickSizeType) nexus_info->region.width*
    cache_info->metacontent_extent;
  span.extent=(MagickSizeType) span.length*nexus_info->region.height;
  span.rows=nexus_info->region.height;
  if ((cache_info->type == DiskCache) &&
      (LockPixelCacheOnDisk(cache_info,exception) == MagickFalse))
    return(MagickFalse);
  y=WriteCacheSpanMetacontent(cache_info,nexus_info,&span);
  if (y < (ssize_t) span.rows)
    {
      ThrowFileException(exception,CacheError,"UnableToWritePixelCache",
        cache_info->cache_filename);
      return(MagickFalse);
    }
  LogPixelCacheNexusRegion(cache_info,nexus_info);
  return(MagickTrue);
}

#endif
