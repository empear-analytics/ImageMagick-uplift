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

  MagickCore private pixel cache methods of cache.c that cache-persist.c's
  PersistPixelCache calls; included by those two files only.
*/
#ifndef MAGICKCORE_CACHE_PERSIST_PRIVATE_H
#define MAGICKCORE_CACHE_PERSIST_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

extern MagickPrivate MagickBooleanType
  ClonePixelCacheRepository(CacheInfo *magick_restrict,
    CacheInfo *magick_restrict,ExceptionInfo *),
  OpenPixelCache(Image *,const MapMode,ExceptionInfo *),
  OpenPixelCacheOnDisk(CacheInfo *,const MapMode);

#if defined(MAGICKCORE_OPENCL_SUPPORT)
extern MagickPrivate void
  CopyOpenCLBuffer(CacheInfo *magick_restrict);
#endif

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
