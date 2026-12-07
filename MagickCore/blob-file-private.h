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

  MagickCore private methods of blob-file.c that its split files share:
  GetFileBufferQuantum.
*/
#ifndef MAGICKCORE_BLOB_FILE_PRIVATE_H
#define MAGICKCORE_BLOB_FILE_PRIVATE_H

static size_t GetFileBufferQuantum(int file)
{
  size_t
    quantum;

  struct stat
    file_stats;

  quantum=(size_t) MagickMaxBufferExtent;
  if ((fstat(file,&file_stats) == 0) && (file_stats.st_size > 0))
    quantum=(size_t) MagickMin(file_stats.st_size,MagickMaxBufferExtent);
  return(quantum);
}

#endif
