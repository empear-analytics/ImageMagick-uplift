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

  MagickCore private methods of cache-access.c that its split files share:
  GetImageCacheInfo.
*/
#ifndef MAGICKCORE_CACHE_ACCESS_PRIVATE_H
#define MAGICKCORE_CACHE_ACCESS_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline CacheInfo *GetImageCacheInfo(const Image *image)
{
  CacheInfo
    *magick_restrict cache_info;

  assert(image->signature == MagickCoreSignature);
  assert(image->cache != (Cache) NULL);
  cache_info=(CacheInfo *) image->cache;
  assert(cache_info->signature == MagickCoreSignature);
  return(cache_info);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
