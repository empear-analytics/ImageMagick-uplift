/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%               PPPP   RRRR    OOO   FFFFF  IIIII  L      EEEEE               %
%               P   P  R   R  O   O  F        I    L      E                   %
%               PPPP   RRRR   O   O  FFF      I    L      EEE                 %
%               P      R R    O   O  F        I    L      E                   %
%               P      R  R    OOO   F      IIIII  LLLLL  EEEEE               %
%                                                                             %
%           PPPP   RRRR    OOO   PPPP   EEEEE  RRRR   TTTTT  Y   Y            %
%           P   P  R   R  O   O  P   P  E      R   R    T     Y Y             %
%           PPPP   RRRR   O   O  PPPP   EEE    RRRR     T      Y              %
%           P      R R    O   O  P      E      R R      T      Y              %
%           P      R  R    OOO   P      EEEEE  R  R     T      Y              %
%                                                                             %
%                                                                             %
%                  MagickCore Image Profile Property Methods                  %
%                                                                             %
%                              Software Design                                %
%                                   Cristy                                    %
%                                 July 1992                                   %
%                                                                             %
%                                                                             %
%  Copyright @ 1999 ImageMagick Studio LLC, a non-profit organization         %
%  dedicated to making software imaging solutions freely available.           %
%                                                                             %
%  You may not use this file except in compliance with the License.  You may  %
%  obtain a copy of the License at                                            %
%                                                                             %
%    https://imagemagick.org/license/                                         %
%                                                                             %
%  Unless required by applicable law or agreed to in writing, software        %
%  distributed under the License is distributed on an "AS IS" BASIS,          %
%  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.   %
%  See the License for the specific language governing permissions and        %
%  limitations under the License.                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%
*/

/*
  Include declarations.
*/
#include "MagickCore/studio.h"
#include "MagickCore/artifact.h"
#include "MagickCore/attribute.h"
#include "MagickCore/cache.h"
#include "MagickCore/color.h"
#include "MagickCore/colorspace-private.h"
#include "MagickCore/configure.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/image.h"
#include "MagickCore/linked-list.h"
#include "MagickCore/memory_.h"
#include "MagickCore/monitor.h"
#include "MagickCore/monitor-private.h"
#include "MagickCore/option.h"
#include "MagickCore/option-private.h"
#include "MagickCore/pixel-accessor.h"
#include "MagickCore/profile.h"
#include "MagickCore/profile-private.h"
#include "MagickCore/property.h"
#include "MagickCore/quantum.h"
#include "MagickCore/quantum-private.h"
#include "MagickCore/resource_.h"
#include "MagickCore/splay-tree.h"
#include "MagickCore/string_.h"
#include "MagickCore/string-private.h"
#include "MagickCore/thread-private.h"
#include "MagickCore/token.h"
#include "MagickCore/utility.h"
#if defined(MAGICKCORE_LCMS_DELEGATE)
#include <wchar.h>
#if defined(MAGICKCORE_HAVE_LCMS_LCMS2_H)
#include <lcms/lcms2.h>
#else
#include "lcms2.h"
#endif
#endif
#if defined(MAGICKCORE_XML_DELEGATE)
#  include <libxml/parser.h>
#  include <libxml/tree.h>
#endif

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   A p p e n d I m a g e P r o f i l e P r o p e r t y                       %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  AppendImageProfileProperty() appends a semicolon-delimited value to an image
%  property when the image contains the requested profile.
%
%  The format of the AppendImageProfileProperty method is:
%
%      void AppendImageProfileProperty(Image *image,
%        const ImageProfilePropertyEntry *entry,ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o entry: the image profile name (profile), the image property name
%      (property) and the property value to append (value).
%
%    o exception: return any errors or warnings in this structure.
%
*/
MagickPrivate void AppendImageProfileProperty(Image *image,
  const ImageProfilePropertyEntry *entry,ExceptionInfo *exception)
{
  char
    *property_value;

  const char
    *current;

  const char
    *const profile = entry->profile,
    *const property = entry->property,
    *const value = entry->value;

  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  assert(profile != (const char *) NULL);
  assert(property != (const char *) NULL);
  assert(value != (const char *) NULL);
  if (GetImageProfile(image,profile) == (const StringInfo *) NULL)
    return;
  current=GetImageProperty(image,property,exception);
  if ((current == (const char *) NULL) || (*current == '\0'))
    {
      (void) SetImageProperty(image,property,value,exception);
      return;
    }
  property_value=AcquireString(current);
  (void) ConcatenateString(&property_value,";");
  (void) ConcatenateString(&property_value,value);
  (void) SetImageProperty(image,property,property_value,exception);
  property_value=DestroyString(property_value);
}
