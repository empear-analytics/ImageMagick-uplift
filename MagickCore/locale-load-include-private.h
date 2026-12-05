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

  MagickCore private methods of locale.c: the locale configuration include
  handling, ChopLocalePathComponents to LoadLocaleInclude; included by that
  file only.
*/
#ifndef MAGICKCORE_LOCALE_LOAD_INCLUDE_PRIVATE_H
#define MAGICKCORE_LOCALE_LOAD_INCLUDE_PRIVATE_H

static ssize_t ChopLocalePathComponents(const char *path,char *p,
  const size_t components)
{
  ssize_t
    count;

  for (count=0; (count < (ssize_t) components) && (p > path); p--)
    if (*p == '/')
      {
        *p='\0';
        count++;
      }
  return(count);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
+   L o a d L o c a l e C a c h e                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  LoadLocaleCache() loads the locale configurations which provides a mapping
%  between locale attributes and a locale name.
%
%  The format of the LoadLocaleCache method is:
%
%      MagickBooleanType LoadLocaleCache(const LocaleLoadTarget *target,
%        const char *xml,const char *filename,const size_t depth)
%
%  A description of each parameter follows:
%
%    o target: the cache to load into, the locale to load, and the exception
%      structure to return any errors or warnings in.
%
%    o xml:  The locale list in XML format.
%
%    o filename:  The locale list filename.
%
%    o depth: depth of <include /> statements.
%
*/

static void ChopLocaleComponents(char *path,const size_t components)
{
  char
    *p;

  ssize_t
    count;

  if (*path == '\0')
    return;
  p=path+strlen(path)-1;
  if (*p == '/')
    *p='\0';
  count=ChopLocalePathComponents(path,p,components);
  if (count < (ssize_t) components)
    *path='\0';
}


static void LocaleFatalErrorHandler(const ExceptionType severity,
  const char *reason,const char *description) magick_attribute((__noreturn__));

static void LocaleFatalErrorHandler(
  const ExceptionType magick_unused(severity),
  const char *reason,const char *description)
{
  magick_unreferenced(severity);

  (void) FormatLocaleFile(stderr,"%s: ",GetClientName());
  if (reason != (char *) NULL)
    (void) FormatLocaleFile(stderr," %s",reason);
  if (description != (char *) NULL)
    (void) FormatLocaleFile(stderr," (%s)",description);
  (void) FormatLocaleFile(stderr,".\n");
  (void) fflush(stderr);
  exit(1);
}

static inline MagickBooleanType IsIncludeElementOpen(const char *token,
  const char *q)
{
  return((((*token != '/') && (*(token+1) != '>')) && (*q != '\0')) ?
    MagickTrue : MagickFalse);
}

static void GetIncludePath(const char *filename,const char *token,
  char *path)
{
  GetPathComponent(filename,HeadPath,path);
  if (*path != '\0')
    (void) ConcatenateMagickString(path,DirectorySeparator,
      MagickPathExtent);
  if (*token == *DirectorySeparator)
    (void) CopyMagickString(path,token,MagickPathExtent);
  else
    (void) ConcatenateMagickString(path,token,MagickPathExtent);
}

static MagickBooleanType LoadLocaleInclude(const LocaleLoadTarget *target,
  const char *filename,const char *token,const size_t depth)
{
  const LocaleLoadTarget include_target = { target->cache, target->locale,
    target->exception };

  char
    path[MagickPathExtent],
    *file_xml;

  MagickBooleanType
    status;

  status=MagickTrue;
  *path='\0';
  GetIncludePath(filename,token,path);
  file_xml=FileToXML(path,~0UL);
  if (file_xml != (char *) NULL)
    {
      status=LoadLocaleCache(&include_target,file_xml,path,depth+1);
      file_xml=DestroyString(file_xml);
    }
  return(status);
}

#endif
