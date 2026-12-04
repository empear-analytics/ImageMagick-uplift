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

  MagickCore private methods of cache.c: the region predicates and the disk
  unlock that the pixel and metacontent writers share; included by that file
  only.
*/
#ifndef MAGICKCORE_CACHE_WRITE_REGION_PRIVATE_H
#define MAGICKCORE_CACHE_WRITE_REGION_PRIVATE_H

static inline MagickBooleanType IsDiskRegionContiguous(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,const MagickSizeType extent)
{
  return(((cache_info->columns == nexus_info->region.width) &&
    (extent <= MagickMaxBufferExtent)) ? MagickTrue : MagickFalse);
}

static inline MagickBooleanType IsDistributedRegionSplit(
  const CacheInfo *magick_restrict cache_info,
  const NexusInfo *magick_restrict nexus_info,const MagickSizeType extent)
{
  return(((cache_info->columns != nexus_info->region.width) ||
    (extent > MagickMaxBufferExtent)) ? MagickTrue : MagickFalse);
}

static void UnlockPixelCacheOnDisk(CacheInfo *cache_info)
{
  if (IsFileDescriptorLimitExceeded() != MagickFalse)
    (void) ClosePixelCacheOnDisk(cache_info);
  UnlockSemaphoreInfo(cache_info->file_semaphore);
}

#endif
