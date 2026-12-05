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

  MagickCore private raw blob write methods for memory and compressed
  streams.
*/
#ifndef MAGICKCORE_BLOB_RAW_WRITE_MEMORY_PRIVATE_H
#define MAGICKCORE_BLOB_RAW_WRITE_MEMORY_PRIVATE_H

static ssize_t WriteBlobMemory(Image *image,const size_t length,
  const unsigned char *p,unsigned char *q)
{
  BlobInfo
    *magick_restrict blob_info;

  MagickSizeType
    extent;

  ssize_t
    count;

  blob_info=image->blob;
  if (blob_info->offset > (MagickOffsetType) (MAGICK_SSIZE_MAX-length))
    {
      errno=EOVERFLOW;
      return(0);
    }
  extent=(MagickSizeType) (blob_info->offset+(MagickOffsetType) length);
  if (extent >= blob_info->extent)
    {
      extent+=blob_info->quantum+length;
      blob_info->quantum<<=1;
      if (SetBlobExtent(image,extent) == MagickFalse)
        return(0);
    }
  q=blob_info->data+blob_info->offset;
  (void) memcpy(q,p,length);
  blob_info->offset+=(MagickOffsetType) length;
  if (blob_info->offset >= (MagickOffsetType) blob_info->length)
    blob_info->length=(size_t) blob_info->offset;
  count=(ssize_t) length;
  return(count);
}

#if defined(MAGICKCORE_BZLIB_DELEGATE)
static ssize_t WriteBlobBZipStream(BlobInfo *magick_restrict blob_info,
  const size_t length,const void *data)
{
  int
    status;

  unsigned char
    *q;

  ssize_t
    count;

  count=0;
  q=(unsigned char *) data;
  count=WriteBlobBZip(blob_info,length,q,count);
  status=BZ_OK;
  (void) BZ2_bzerror(blob_info->file_info.bzfile,&status);
  if ((count != (ssize_t) length) && (status != BZ_OK))
    ThrowBlobException(blob_info);
  return(count);
}
#endif

#if defined(MAGICKCORE_ZLIB_DELEGATE)
static ssize_t WriteBlobZipTail(ssize_t count,BlobInfo *magick_restrict blob_info,
  const size_t length,const unsigned char *p)
{
  int
    c;

  switch (length)
  {
    default:
    {
      count=WriteBlobGzip(blob_info,length,(unsigned char *) p,count);
      break;
    }
    case 2:
    {
      c=gzputc(blob_info->file_info.gzfile,(int) *p++);
      if (c == EOF)
        break;
      count++;
      magick_fallthrough;
    }
    case 1:
    {
      c=gzputc(blob_info->file_info.gzfile,(int) *p++);
      if (c == EOF)
        break;
      count++;
      magick_fallthrough;
    }
    case 0:
      break;
  }
  return(count);
}
#endif

#endif
