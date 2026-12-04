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

  MagickCore private methods of cache.c: the disk-to-disk pixel cache clone,
  WritePixelCacheCloneBuffer to ClonePixelCacheOnDisk; included by that file
  only.
*/
#ifndef MAGICKCORE_CACHE_CLONE_DISK_PRIVATE_H
#define MAGICKCORE_CACHE_CLONE_DISK_PRIVATE_H

static MagickBooleanType WritePixelCacheCloneBuffer(
  CacheInfo *magick_restrict clone_info,unsigned char *buffer,
  const ssize_t count,MagickSizeType *extent)
{
  ssize_t
    number_bytes,
    offset = 0;

  while (offset < count)
  {
    number_bytes=MagickWrite(clone_info->file,buffer+offset,(size_t) (count-
      offset));
    if (number_bytes <= 0)
      return(MagickFalse);
    offset+=number_bytes;
  }
  *extent+=(MagickSizeType) offset;
  return(MagickTrue);
}

static MagickBooleanType OpenPixelCacheClonePair(
  CacheInfo *magick_restrict cache_info,CacheInfo *magick_restrict clone_info)
{
  if ((OpenPixelCacheOnDisk(cache_info,ReadMode) == MagickFalse) ||
      (OpenPixelCacheOnDisk(clone_info,IOMode) == MagickFalse))
    return(MagickFalse);
  if ((lseek(cache_info->file,0,SEEK_SET) < 0) ||
      (lseek(clone_info->file,0,SEEK_SET) < 0))
    return(MagickFalse);
  return(MagickTrue);
}

static MagickBooleanType CopyPixelCacheOnDisk(
  CacheInfo *magick_restrict cache_info,CacheInfo *magick_restrict clone_info,
  const size_t quantum)
{
  MagickSizeType
    extent;

  ssize_t
    count;

  unsigned char
    *buffer;

  buffer=(unsigned char *) AcquireQuantumMemory(quantum,sizeof(*buffer));
  if (buffer == (unsigned char *) NULL)
    return(MagickFalse);
  extent=0;
  while (extent < cache_info->length)
  {
    size_t
      length;

    length=(size_t) MagickMin((MagickSizeType) quantum,cache_info->length-
      extent);
    count=MagickRead(cache_info->file,buffer,length);
    if (count <= 0)
      {
        buffer=(unsigned char *) RelinquishMagickMemory(buffer);
        return(MagickFalse);
      }
    if (WritePixelCacheCloneBuffer(clone_info,buffer,count,&extent) ==
        MagickFalse)
      {
        buffer=(unsigned char *) RelinquishMagickMemory(buffer);
        return(MagickFalse);
      }
  }
  buffer=(unsigned char *) RelinquishMagickMemory(buffer);
  return(extent == cache_info->length ? MagickTrue : MagickFalse);
}

#if defined(MAGICKCORE_HAVE_LINUX_SENDFILE)
static MagickBooleanType SendPixelCacheOnDisk(
  CacheInfo *magick_restrict cache_info,CacheInfo *magick_restrict clone_info,
  MagickBooleanType *result)
{
  ssize_t
    count;

  if (cache_info->length < 0x7ffff000)
    {
      do
      {
        count=sendfile(clone_info->file,cache_info->file,(off_t *) NULL,
          (size_t) cache_info->length);
      } while ((count < 0) && (errno == EINTR));
      if (count == (ssize_t) cache_info->length)
        {
          (*result)=MagickTrue;
          return(MagickTrue);
        }
      if (count < 0)
        {
          (*result)=MagickFalse;
          return(MagickTrue);
        }
      if ((lseek(cache_info->file,0,SEEK_SET) < 0) ||
          (lseek(clone_info->file,0,SEEK_SET) < 0))
        {
          (*result)=MagickFalse;
          return(MagickTrue);
        }
    }
  return(MagickFalse);
}
#endif

static MagickBooleanType ClonePixelCacheOnDisk(
  CacheInfo *magick_restrict cache_info,CacheInfo *magick_restrict clone_info)
{
  size_t
    quantum;

#if defined(MAGICKCORE_HAVE_LINUX_SENDFILE)
  MagickBooleanType
    returned;
#endif

  struct stat
    file_stats;

  /*
    Clone pixel cache on disk with identical morphology.
  */
  if (OpenPixelCacheClonePair(cache_info,clone_info) == MagickFalse)
    return(MagickFalse);
  quantum=(size_t) MagickMaxBufferExtent;
  if ((fstat(cache_info->file,&file_stats) == 0) && (file_stats.st_size > 0))
    {
#if defined(MAGICKCORE_HAVE_LINUX_SENDFILE)
      if (SendPixelCacheOnDisk(cache_info,clone_info,&returned) != MagickFalse)
        return(returned);
#endif
      quantum=(size_t) MagickMin(file_stats.st_size,MagickMaxBufferExtent);
    }
  return(CopyPixelCacheOnDisk(cache_info,clone_info,quantum));
}

#endif
