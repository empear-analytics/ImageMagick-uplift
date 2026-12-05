/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%               U   U  TTTTT  IIIII  L      IIIII  TTTTT  Y   Y               %
%               U   U    T      I    L        I      T     Y Y                %
%               U   U    T      I    L        I      T      Y                 %
%               U   U    T      I    L        I      T      Y                 %
%                UUU     T    IIIII  LLLLL  IIIII    T      Y                 %
%                                                                             %
%                         PPPP    AAA   TTTTT  H   H                          %
%                         P   P  A   A    T    H   H                          %
%                         PPPP   AAAAA    T    HHHHH                          %
%                         P      A   A    T    H   H                          %
%                         P      A   A    T    H   H                          %
%                                                                             %
%     CCCC   OOO   M   M  PPPP    OOO   N   N  EEEEE  N   N  TTTTT  SSSSS     %
%    C      O   O  MM MM  P   P  O   O  NN  N  E      NN  N    T    SS        %
%    C      O   O  M M M  PPPP   O   O  N N N  EEE    N N N    T     SSS      %
%    C      O   O  M   M  P      O   O  N  NN  E      N  NN    T       SS     %
%     CCCC   OOO   M   M  P       OOO   N   N  EEEEE  N   N    T    SSSSS     %
%                                                                             %
%                                                                             %
%                      MagickCore Path Component Methods                      %
%                                                                             %
%                             Software Design                                 %
%                                  Cristy                                     %
%                              January 1993                                   %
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
#include "MagickCore/property.h"
#include "MagickCore/blob.h"
#include "MagickCore/color.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/geometry.h"
#include "MagickCore/image-private.h"
#include "MagickCore/list.h"
#include "MagickCore/log.h"
#include "MagickCore/magick-private.h"
#include "MagickCore/memory_.h"
#include "MagickCore/nt-base-private.h"
#include "MagickCore/option.h"
#include "MagickCore/policy.h"
#include "MagickCore/policy-private.h"
#include "MagickCore/random_.h"
#include "MagickCore/registry.h"
#include "MagickCore/resource_.h"
#include "MagickCore/semaphore.h"
#include "MagickCore/signature-private.h"
#include "MagickCore/statistic.h"
#include "MagickCore/string_.h"
#include "MagickCore/string-private.h"
#include "MagickCore/token.h"
#include "MagickCore/token-private.h"
#include "MagickCore/utility.h"
#include "MagickCore/utility-private.h"
#if defined(MAGICKCORE_HAVE_PROCESS_H)
#include <process.h>
#endif
#if defined(MAGICKCORE_HAVE_MACH_O_DYLD_H)
#include <mach-o/dyld.h>
#endif

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%  G e t P a t h C o m p o n e n t s                                          %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  GetPathComponents() returns a list of path components.
%
%  The format of the GetPathComponents method is:
%
%      char **GetPathComponents(const char *path,
%        size_t *number_components)
%
%  A description of each parameter follows:
%
%    o path:  Specifies the string to segment into a list.
%
%    o number_components:  return the number of components in the list
%
*/
static MagickBooleanType CheckPathComponent(char **components,
  const ssize_t i)
{
  if (components[i] == (char*)NULL)
    {
      ssize_t
        j;

      for (j=0; j < i; j++)
        components[j]=DestroyString(components[j]);
      components=(char **) RelinquishMagickMemory(components);
      return(MagickFalse);
    }
  return(MagickTrue);
}

static void CountPathComponents(const char *path,size_t *number_components)
{
  const char
    *p;

  *number_components=1;
  for (p=path; *p != '\0'; p++)
    if (IsBasenameSeparator(*p))
      (*number_components)++;
}

static const char *LocatePathComponentEnd(const char *p)
{
  const char
    *q;

  for (q=p; *q != '\0'; q++)
    if (IsBasenameSeparator(*q))
      break;
  return(q);
}

MagickPrivate char **GetPathComponents(const char *path,
  size_t *number_components)
{
  char
    **components;

  const char
    *p,
    *q;

  ssize_t
    i;

  if (path == (char *) NULL)
    return((char **) NULL);
  CountPathComponents(path,number_components);
  components=(char **) AcquireQuantumMemory((size_t) *number_components+1UL,
    sizeof(*components));
  if (components == (char **) NULL)
    return((char **) NULL);
  p=path;
  for (i=0; i < (ssize_t) *number_components; i++)
  {
    q=LocatePathComponentEnd(p);
    components[i]=(char *) AcquireQuantumMemory((size_t) (q-p)+MagickPathExtent,
      sizeof(**components));
    if (CheckPathComponent(components,i) == MagickFalse)
      return((char **) NULL);
    (void) CopyMagickString(components[i],p,(size_t) (q-p+1));
    p=q+1;
  }
  components[i]=(char *) NULL;
  return(components);
}
