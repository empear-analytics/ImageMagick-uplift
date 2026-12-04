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

  MagickCore private accessors of color.c's color cache and its semaphore,
  and its cache loader, shared with color-name.c; included by those two
  files only.
*/
#ifndef MAGICKCORE_COLOR_CACHE_PRIVATE_H
#define MAGICKCORE_COLOR_CACHE_PRIVATE_H

#include "MagickCore/exception.h"
#include "MagickCore/linked-list.h"
#include "MagickCore/semaphore.h"

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

extern MagickPrivate LinkedListInfo
  **ColorCacheReference(void);

extern MagickPrivate MagickBooleanType
  IsColorCacheInstantiated(ExceptionInfo *);

extern MagickPrivate SemaphoreInfo
  **ColorSemaphoreReference(void);

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
