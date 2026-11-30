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

  MagickCore image composite private methods.
*/
#ifndef MAGICKCORE_COMPOSITE_PRIVATE_H
#define MAGICKCORE_COMPOSITE_PRIVATE_H


#include "MagickCore/color.h"
#include "MagickCore/image.h"
#include "MagickCore/artifact.h"
#include "MagickCore/image-private.h"
#include "MagickCore/pixel-accessor.h"
#include "MagickCore/composite-pixel-over-private.h"
#include "MagickCore/composite-pixel-blend-private.h"
#include "MagickCore/composite-pixel-blend-area-private.h"

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline void DisableCompositeClampUnlessSpecified(Image *image)
{
  if (GetImageArtifact(image,"compose:clamp") == (const char *) NULL)
    (void) SetImageArtifact(image,"compose:clamp","off");
}

static const CompositeOperator
  NoClipComposeOperators[] =
  {
    ClearCompositeOp,
    SrcCompositeOp,
    InCompositeOp,
    SrcInCompositeOp,
    OutCompositeOp,
    SrcOutCompositeOp,
    DstInCompositeOp,
    DstAtopCompositeOp,
    CopyAlphaCompositeOp,
    ChangeMaskCompositeOp
  };

static inline MagickBooleanType GetCompositeClipToSelf(
  const CompositeOperator compose)
{
  size_t
    i;

  for (i=0; i < (sizeof(NoClipComposeOperators)/
       sizeof(*NoClipComposeOperators)); i++)
    if (NoClipComposeOperators[i] == compose)
      return(MagickFalse);
  return(MagickTrue);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
