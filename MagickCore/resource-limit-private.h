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


  MagickCore private methods of resource.c: the resource semaphore, size
  format and limit helpers of AcquireMagickResource, LockResourceSemaphore to
  AcquireResourceCounter; included by that file only, after the file-scope
  objects they name.
*/
#ifndef MAGICKCORE_RESOURCE_LIMIT_PRIVATE_H
#define MAGICKCORE_RESOURCE_LIMIT_PRIVATE_H

static void LockResourceSemaphore(const ResourceType type)
{
  switch (type)
  {
    case DiskResource:
    case FileResource:
    case MapResource:
    case MemoryResource:
    case TimeResource:
    {
      if (resource_semaphore[type] == (SemaphoreInfo *) NULL)
        ActivateSemaphoreInfo(&resource_semaphore[type]);
      LockSemaphoreInfo(resource_semaphore[type]);
      break;
    }
    default: ;
  }
}

static void FormatResourceSize(const MagickSizeType size,
  const MagickBooleanType bi,char *format)
{
  (void) FormatMagickSize(size,bi,(bi != MagickFalse) ? "B" :
    (const char *) NULL,MagickFormatExtent,format);
}

static void UnlockResourceSemaphore(const ResourceType type)
{
  switch (type)
  {
    case DiskResource:
    case FileResource:
    case MapResource:
    case MemoryResource:
    case TimeResource:
    {
      UnlockSemaphoreInfo(resource_semaphore[type]);
      break;
    }
    default: ;
  }
}

static MagickBooleanType IsSizeWithinLimit(const MagickSizeType size,
  const MagickSizeType limit)
{
  return(((limit == MagickResourceInfinity) || (size < limit)) ? MagickTrue :
    MagickFalse);
}

static MagickBooleanType IsOffsetWithinLimit(const MagickOffsetType value,
  const MagickSizeType limit)
{
  return(((limit == MagickResourceInfinity) ||
    (value < (MagickOffsetType) limit)) ? MagickTrue : MagickFalse);
}

static MagickBooleanType AcquireResourceCounter(MagickOffsetType *counter,
  const MagickOffsetType request,const MagickSizeType limit)
{
  if (*counter > (MagickOffsetMax-request))
    return(MagickFalse);
  *counter+=request;
  if (IsOffsetWithinLimit(*counter,limit) != MagickFalse)
    return(MagickTrue);
  *counter-=request;
  return(MagickFalse);
}

#endif
