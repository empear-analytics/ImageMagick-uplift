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

  MagickCore private raw blob write methods for compressed, custom and
  file streams.
*/
#ifndef MAGICKCORE_BLOB_RAW_WRITE_STREAM_PRIVATE_H
#define MAGICKCORE_BLOB_RAW_WRITE_STREAM_PRIVATE_H

#if defined(MAGICKCORE_ZLIB_DELEGATE)
static ssize_t WriteBlobGzip(BlobInfo *magick_restrict blob_info,
  const size_t length,unsigned char *q,ssize_t count)
{
  size_t
    i;

  for (i=0; i < length; i+=(size_t) count)
  {
    count=(ssize_t) gzwrite(blob_info->file_info.gzfile,q+i,
      (unsigned int) MagickMin(length-i,MagickMaxBufferExtent));
    if (count <= 0)
      {
        count=0;
        if (errno != EINTR)
          break;
      }
  }
  count=(ssize_t) i;
  return(count);
}
#endif

#if defined(MAGICKCORE_BZLIB_DELEGATE)
static ssize_t WriteBlobBZip(BlobInfo *magick_restrict blob_info,
  const size_t length,unsigned char *q,ssize_t count)
{
  size_t
    i;

  for (i=0; i < length; i+=(size_t) count)
  {
    count=(ssize_t) BZ2_bzwrite(blob_info->file_info.bzfile,q+i,
      (int) MagickMin(length-i,MagickMaxBufferExtent));
    if (count <= 0)
      {
        count=0;
        if (errno != EINTR)
          break;
      }
  }
  count=(ssize_t) i;
  return(count);
}
#endif

static ssize_t WriteBlobCustom(BlobInfo *magick_restrict blob_info,
  const size_t length,const void *data,ssize_t count)
{
  if (blob_info->custom_stream->writer != (CustomStreamHandler) NULL)
    count=blob_info->custom_stream->writer((unsigned char *) data,
      length,blob_info->custom_stream->data);
  return(count);
}

static ssize_t WriteBlobFileTail(ssize_t count,const unsigned char *p,
  const size_t length,BlobInfo *magick_restrict blob_info)
{
  int
    c;

  switch (length)
  {
    default:
    {
      count=(ssize_t) fwrite((const char *) p,1,length,
        blob_info->file_info.file);
      break;
    }
    case 2:
    {
      c=putc((int) *p++,blob_info->file_info.file);
      if (c == EOF)
        break;
      count++;
      magick_fallthrough;
    }
    case 1:
    {
      c=putc((int) *p++,blob_info->file_info.file);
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
