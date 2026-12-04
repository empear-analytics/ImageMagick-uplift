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

  MagickCore private module handle type and filter module lookup of
  module.c, shared with module-filter.c; included by those two files only.
*/
#ifndef MAGICKCORE_MODULE_FILTER_PRIVATE_H
#define MAGICKCORE_MODULE_FILTER_PRIVATE_H

#if defined(MAGICKCORE_MODULES_SUPPORT)
#if defined(MAGICKCORE_LTDL_DELEGATE)
#include "ltdl.h"
typedef lt_dlhandle ModuleHandle;
#else
typedef void *ModuleHandle;
#endif

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

extern MagickPrivate MagickBooleanType
  FindImageFilterModule(const char *,char *,ExceptionInfo *);

extern MagickPrivate void
  TagToFilterModuleName(const char *,char *);

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif
#endif

#endif
