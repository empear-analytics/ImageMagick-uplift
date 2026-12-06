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

  MagickCore private raw blob read methods for memory and custom
  streams, and the tail of the gzip byte chain.
*/
#ifndef MAGICKCORE_BLOB_RAW_READ_MEMORY_PRIVATE_H
#define MAGICKCORE_BLOB_RAW_READ_MEMORY_PRIVATE_H

static ssize_t ReadBlobMemory(BlobInfo *magick_restrict blob_info,
  const size_t length,unsigned char *q,ssize_t count)
{
  const unsigned char
    *p;

  if (blob_info->offset >= (MagickOffsetType) blob_info->length)
    {
      blob_info->eof=MagickTrue;
      return(count);
    }
  p=blob_info->data+blob_info->offset;
  count=(ssize_t) MagickMin((MagickOffsetType) length,(MagickOffsetType)
    blob_info->length-blob_info->offset);
  blob_info->offset+=count;
  if (count != (ssize_t) length)
    blob_info->eof=MagickTrue;
  (void) memcpy(q,p,(size_t) count);
  return(count);
}

static ssize_t ReadBlobCustom(BlobInfo *magick_restrict blob_info,
  const size_t length,unsigned char *q,ssize_t count)
{
  if (blob_info->custom_stream->reader != (CustomStreamHandler) NULL)
    {
      count=blob_info->custom_stream->reader(q,length,
        blob_info->custom_stream->data);
      if (count <= 0)
        {
          blob_info->eof=MagickTrue;
          count=0;
        }
    }
  return(count);
}

#if defined(MAGICKCORE_ZLIB_DELEGATE)
static ssize_t ReadBlobZipTail(ssize_t count,BlobInfo *magick_restrict blob_info,
  const size_t length,unsigned char *q)
{
  int
    c;

  switch (length)
  {
    default:
    {
      count=ReadBlobGzip(blob_info,length,q,count);
      break;
    }
    case 2:
    {
      c=gzgetc(blob_info->file_info.gzfile);
      if (c == EOF)
        break;
      *q++=(unsigned char) c;
      count++;
      magick_fallthrough;
    }
    case 1:
    {
      c=gzgetc(blob_info->file_info.gzfile);
      if (c == EOF)
        break;
      *q++=(unsigned char) c;
      count++;
    }
    case 0:
      break;
  }
  return(count);
}
#endif

#endif
