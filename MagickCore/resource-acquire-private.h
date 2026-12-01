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

  MagickCore private methods of resource.c: the resource semaphore and size
  helpers and the acquire helpers of AcquireMagickResource; included by that
  file only, after the file-scope objects they name.
*/
#ifndef MAGICKCORE_RESOURCE_ACQUIRE_PRIVATE_H
#define MAGICKCORE_RESOURCE_ACQUIRE_PRIVATE_H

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

static void AcquireFileResourceCounter(const MagickOffsetType request,
  MagickSizeType *limit,MagickBooleanType *status,MagickOffsetType *current)
{
  *limit=resource_info.file_limit;
  if (resource_info.file <= (MagickOffsetMax-request))
    {
      resource_info.file+=request;
      if ((*limit == MagickResourceInfinity) ||
          (resource_info.file < (MagickOffsetType) *limit))
        *status=MagickTrue;
    }
  *current=resource_info.file;
}

typedef struct _AcquireTargets
{
  MagickSizeType
    *limit;

  MagickBooleanType
    *status;

  MagickOffsetType
    *current;

  MagickBooleanType
    *bi;
} AcquireTargets;

static void AcquireMagickResourceTail(const ResourceType type,
  const MagickSizeType size,const MagickOffsetType request,
  const AcquireTargets *targets)
{
  MagickBooleanType
    *const bi = targets->bi,
    *const status = targets->status;

  MagickOffsetType
    *const current = targets->current;

  MagickSizeType
    *const limit = targets->limit;

  switch (type)
  {
    case ThreadResource:
    {
      (*limit)=resource_info.thread_limit;
      (*status)=IsOffsetWithinLimit(resource_info.thread,(*limit));
      break;
    }
    case ThrottleResource:
    {
      (*limit)=resource_info.throttle_limit;
      (*status)=IsOffsetWithinLimit(resource_info.throttle,(*limit));
      break;
    }
    case TimeResource:
    {
      (*limit)=resource_info.time_limit;
      (*status)=AcquireResourceCounter(&resource_info.time,request,(*limit));
      (*current)=resource_info.time;
      break;
    }
    case WidthResource:
    {
      (*bi)=MagickTrue;
      resource_info.width=request;
      (*limit)=resource_info.width_limit;
      (*status)=IsSizeWithinLimit(size,(*limit));
      break;
    }
    default:
    {
      (*current)=0;
      break;
    }
  }
}

static void AcquireMagickResourceMiddle(const ResourceType type,
  const MagickSizeType size,const MagickOffsetType request,
  const AcquireTargets *targets)
{
  MagickBooleanType
    *const bi = targets->bi,
    *const status = targets->status;

  MagickOffsetType
    *const current = targets->current;

  MagickSizeType
    *const limit = targets->limit;

  switch (type)
  {
    case HeightResource:
    {
      (*bi)=MagickTrue;
      resource_info.height=request;
      (*limit)=resource_info.height_limit;
      (*status)=IsSizeWithinLimit(size,(*limit));
      break;
    }
    case ListLengthResource:
    {
      resource_info.list_length=request;
      (*limit)=resource_info.list_length_limit;
      (*status)=IsSizeWithinLimit(size,(*limit));
      break;
    }
    case MapResource:
    {
      (*bi)=MagickTrue;
      (*limit)=resource_info.map_limit;
      (*status)=AcquireResourceCounter(&resource_info.map,request,(*limit));
      (*current)=resource_info.map;
      break;
    }
    case MemoryResource:
    {
      (*bi)=MagickTrue;
      (*limit)=resource_info.memory_limit;
      (*status)=AcquireResourceCounter(&resource_info.memory,request,(*limit));
      (*current)=resource_info.memory;
      break;
    }
    default:
    {
      AcquireMagickResourceTail(type,size,request,targets);
      break;
    }
  }
}

#endif
