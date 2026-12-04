/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%                  SSSSS  TTTTT  RRRR   IIIII  N   N   GGGG                   %
%                  SS       T    R   R    I    NN  N  G                       %
%                   SSS     T    RRRR     I    N N N  G  GG                   %
%                     SS    T    R R      I    N  NN  G   G                   %
%                  SSSSS    T    R  R   IIIII  N   N   GGG                    %
%                                                                             %
%                      SSSSS  TTTTT  RRRR   IIIII  PPPP                       %
%                      SS       T    R   R    I    P   P                      %
%                       SSS     T    RRRR     I    PPPP                       %
%                         SS    T    R R      I    P                          %
%                      SSSSS    T    R  R   IIIII  P                          %
%                                                                             %
%                                                                             %
%               MagickCore String Strip and Substitute Methods                %
%                                                                             %
%                             Software Design                                 %
%                                  Cristy                                     %
%                               August 2003                                   %
%                                                                             %
%                                                                             %
%  Copyright @ 1999 ImageMagick Studio LLC, a non-profit organization         %
%  dedicated to making software imaging solutions freely available.           %
%                                                                             %
%  You may not use this file except in compliance with the license.  You may  %
%  obtain a copy of the license at                                            %
%                                                                             %
%    https://imagemagick.org/license/                                         %
%                                                                             %
%  unless required by applicable law or agreed to in writing, software        %
%  distributed under the license is distributed on an "as is" basis,          %
%  without warranties or conditions of any kind, either express or implied.   %
%  See the license for the specific language governing permissions and        %
%  limitations under the license.                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%
*/

/*
  Include declarations.
*/
#include "MagickCore/studio.h"
#include "MagickCore/blob.h"
#include "MagickCore/blob-private.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/image-private.h"
#include "MagickCore/list.h"
#include "MagickCore/locale_.h"
#include "MagickCore/log.h"
#include "MagickCore/memory_.h"
#include "MagickCore/memory-private.h"
#include "MagickCore/nt-base-private.h"
#include "MagickCore/property.h"
#include "MagickCore/policy.h"
#include "MagickCore/resource_.h"
#include "MagickCore/resource-private.h"
#include "MagickCore/signature-private.h"
#include "MagickCore/string_.h"
#include "MagickCore/string-private.h"
#include "MagickCore/utility-private.h"

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   S t r i p M a g i c k S t r i n g                                         %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  StripMagickString() strips any whitespace or quotes from the beginning and
%  end of a string of characters. It returns the stripped string length.
%
%  The format of the StripMagickString method is:
%
%      size_t StripMagickString(char *message)
%
%  A description of each parameter follows:
%
%    o message: Specifies an array of characters.
%
*/

MagickExport void StripString(char *message)
{
  (void) StripMagickString(message);
}

static char *SkipLeadingSpaceAndQuote(char *message)
{
  char
    *p;

  p=message;
  while (isspace((int) ((unsigned char) *p)) != 0)
    p++;
  if ((*p == '\'') || (*p == '"'))
    p++;
  return(p);
}

typedef struct _MessageTrim
{
  char
    *message;

  const char
    *p;
} MessageTrim;

static char *TrimTrailingSpaceAndQuote(const MessageTrim *trim)
{
  char
    *const message = trim->message;

  const char
    *const p = trim->p;

  char
    *q;

  q=message+strlen(message)-1;
  while ((isspace((int) ((unsigned char) *q)) != 0) && (q > p))
    q--;
  if (q > p)
    if ((*q == '\'') || (*q == '"'))
      q--;
  return(q);
}

MagickExport size_t StripMagickString(char *message)
{
  char
    *p,
    *q;

  assert(message != (char *) NULL);
  if (*message == '\0')
    return(0);
  if (strlen(message) == 1)
    return(1);
  p=SkipLeadingSpaceAndQuote(message);
  {
    const MessageTrim trim = { message, p };

    q=TrimTrailingSpaceAndQuote(&trim);
  }
  (void) memmove(message,p,(size_t) (q-p+1));
  message[q-p+1]='\0';
  for (p=message; *p != '\0'; p++)
    if (*p == '\n')
      *p=' ';
  return((size_t) (q-p+1));
}

typedef struct _MatchReplacement
{
  char
    *p;

  const char
    *replace;

  size_t
    search_extent,
    replace_extent;
} MatchReplacement;

static void ReplaceMatch(const MatchReplacement *match)
{
  char
    *const p = match->p;

  const char
    *const replace = match->replace;

  const size_t
    search_extent = match->search_extent,
    replace_extent = match->replace_extent;

  if (search_extent != replace_extent)
    (void) memmove(p+replace_extent,p+search_extent,
      strlen(p+search_extent)+1);
  (void) memcpy(p,replace,replace_extent);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   S u b s t i t u t e S t r i n g                                           %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  SubstituteString() performs string substitution on a string, replacing the
%  string with the substituted version. Buffer must be allocated from the heap.
%  If the string is matched and status, MagickTrue is returned otherwise
%  MagickFalse.
%
%  The format of the SubstituteString method is:
%
%      MagickBooleanType SubstituteString(char **string,const char *search,
%        const char *replace)
%
%  A description of each parameter follows:
%
%    o string: the string to perform replacements on;  replaced with new
%      allocation if a replacement is made.
%
%    o search: search for this string.
%
%    o replace: replace any matches with this string.
%
*/
typedef struct _ReplacementRoom
{
  char
    **string,
    *p;

  size_t
    search_extent,
    replace_extent;
} ReplacementRoom;

static char *MakeRoomForReplacement(const ReplacementRoom *room)
{
  char
    **const string = room->string,
    *p = room->p;

  const size_t
    search_extent = room->search_extent,
    replace_extent = room->replace_extent;

  size_t
    extent;

  ssize_t
    offset;

  offset=(ssize_t) (p-(*string));
  extent=strlen(*string)+replace_extent-search_extent+1;
  *string=(char *) ResizeQuantumMemory(*string,
    OverAllocateMemory(extent+MagickPathExtent),sizeof(*p));
  if (*string == (char *) NULL)
    ThrowFatalException(ResourceLimitFatalError,"UnableToAcquireString");
  p=(*string)+offset;
  return(p);
}

MagickExport MagickBooleanType SubstituteString(char **string,
  const char *search,const char *replace)
{
  MagickBooleanType
    status;

  char
    *p;

  size_t
    replace_extent,
    search_extent;

  status=MagickFalse;
  search_extent=0,
  replace_extent=0;
  for (p=strchr(*string,*search); p != (char *) NULL; p=strchr(p+1,*search))
  {
    if (search_extent == 0)
      search_extent=strlen(search);
    if (strncmp(p,search,search_extent) != 0)
      continue;
    /*
      We found a match.
    */
    status=MagickTrue;
    if (replace_extent == 0)
      replace_extent=strlen(replace);
    if (replace_extent > search_extent)
      {
        /*
          Make room for the replacement string.
        */
        {
          const ReplacementRoom room = { string, p, search_extent,
            replace_extent };

          p=MakeRoomForReplacement(&room);
        }
      }
    /*
      Replace string.
    */
    {
      const MatchReplacement match = { p, replace, search_extent,
        replace_extent };

      ReplaceMatch(&match);
    }
    p+=(ptrdiff_t) replace_extent-1;
  }
  return(status);
}
