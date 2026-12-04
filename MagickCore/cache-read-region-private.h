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

  MagickCore private methods of cache.c: the disk read and lock, the memory
  region predicate and the nexus region log that the pixel and metacontent
  readers and writers share; included by that file only.
*/
#ifndef MAGICKCORE_CACHE_READ_REGION_PRIVATE_H
#define MAGICKCORE_CACHE_READ_REGION_PRIVATE_H

static inline MagickOffsetType ReadPixelCacheRegion(
  const CacheInfo *magick_restrict cache_info,const MagickOffsetType offset,
  const MagickSizeType length,unsigned char *magick_restrict buffer)
{
  MagickOffsetType
    i;

  ssize_t
    count = 0;

  if (lseek(cache_info->file,offset,SEEK_SET) < 0)
    return((MagickOffsetType) -1);
  for (i=0; i < (MagickOffsetType) length; i+=count)
  {
    count=MagickRead(cache_info->file,buffer+i,(size_t) MagickMin(length-
      (MagickSizeType) i,(size_t) MagickMaxBufferExtent));
    if (count <= 0)
      break;
  }
  return(i);
}

static MagickBooleanType LockPixelCacheOnDisk(CacheInfo *cache_info,
  ExceptionInfo *exception)
{
  LockSemaphoreInfo(cache_info->file_semaphore);
  if (OpenPixelCacheOnDisk(cache_info,IOMode) == MagickFalse)
    {
      ThrowFileException(exception,FileOpenError,"UnableToOpenFile",
        cache_info->cache_filename);
      UnlockSemaphoreInfo(cache_info->file_semaphore);
      return(MagickFalse);
    }
  return(MagickTrue);
}

static inline MagickBooleanType IsMemoryRegionContiguous(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,const MagickSizeType extent)
{
  return(((cache_info->columns == nexus_info->region.width) &&
    (extent == (MagickSizeType) ((size_t) extent))) ? MagickTrue : MagickFalse);
}

static void LogPixelCacheNexusRegion(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info)
{
  if ((cache_info->debug != MagickFalse) &&
      (CacheTick(nexus_info->region.y,cache_info->rows) != MagickFalse))
    (void) LogMagickEvent(CacheEvent,GetMagickModule(),
      "%s[%.17gx%.17g%+.20g%+.20g]",cache_info->filename,(double)
      nexus_info->region.width,(double) nexus_info->region.height,(double)
      nexus_info->region.x,(double) nexus_info->region.y);
}

#endif
