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

  MagickCore private methods of utility-expand.c: the argument expansion
  helpers of ExpandFilenames, FormatExpandedPath to getcwd_utf8; included by
  that file only.
*/
#ifndef MAGICKCORE_UTILITY_EXPAND_PRIVATE_H
#define MAGICKCORE_UTILITY_EXPAND_PRIVATE_H

static void FormatExpandedPath(char *file_path,const char *magick,
  const char *filename,const char *subimage)
{
  *file_path='\0';
  if (*magick != '\0')
    {
      (void) ConcatenateMagickString(file_path,magick,
        MagickPathExtent);
      (void) ConcatenateMagickString(file_path,":",MagickPathExtent);
    }
  (void) ConcatenateMagickString(file_path,filename,MagickPathExtent);
  if (*subimage != '\0')
    {
      (void) ConcatenateMagickString(file_path,"[",MagickPathExtent);
      (void) ConcatenateMagickString(file_path,subimage,
        MagickPathExtent);
      (void) ConcatenateMagickString(file_path,"]",MagickPathExtent);
    }
}

static char *AcquireCommandLine(char **vector,const ssize_t count)
{
  char
    *command_line;

  ssize_t
    i;

  command_line=AcquireString(vector[0]);
  for (i=1; i < count; i++)
  {
    (void) ConcatenateString(&command_line," {");
    (void) ConcatenateString(&command_line,vector[i]);
    (void) ConcatenateString(&command_line,"}");
  }
  return(command_line);
}

static inline void getcwd_utf8(char *path,size_t extent)
{
#if !defined(MAGICKCORE_WINDOWS_SUPPORT) || defined(__CYGWIN__)
  char
    *directory;

   directory=getcwd(path,extent);
   (void) directory;
#else
  wchar_t
    wide_path[MagickPathExtent];

  (void) _wgetcwd(wide_path,MagickPathExtent-1);
  (void) WideCharToMultiByte(CP_UTF8,0,wide_path,-1,path,(int) extent,NULL,NULL);
#endif
}

#include "MagickCore/utility-expand-args-private.h"

#include "MagickCore/utility-expand-wildcard-private.h"

#endif
