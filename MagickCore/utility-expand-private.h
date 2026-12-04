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

  MagickCore private methods of utility.c: the argument expansion helpers of
  ExpandFilenames, FormatExpandedPath to FindNonDirectory; included by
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

static inline MagickBooleanType IsTextMagick(const char *magick)
{
  return(((LocaleCompare(magick,"CAPTION") == 0) ||
    (LocaleCompare(magick,"LABEL") == 0) ||
    (LocaleCompare(magick,"PANGO") == 0) ||
    (LocaleCompare(magick,"VID") == 0)) ? MagickTrue : MagickFalse);
}

static char **DestroyFileList(char **filelist,const size_t number_files)
{
  ssize_t
    j;

  for (j=0; j < (ssize_t) number_files; j++)
    filelist[j]=DestroyString(filelist[j]);
  filelist=(char **) RelinquishMagickMemory(filelist);
  return(filelist);
}

static void DestroyOriginalArgument(char **vector,ssize_t *count,
  MagickBooleanType *destroy)
{
  if ((*destroy) != MagickFalse)
    {
      (*count)--;
      vector[(*count)]=DestroyString(vector[(*count)]);
      (*destroy)=MagickFalse;
    }
}

typedef struct _FileListParameters
{
  char
    **vector,
    **filelist;

  size_t
    number_files;

  ssize_t
    parameters;
} FileListParameters;

static void CopyFileListParameters(const FileListParameters *list,ssize_t *j,
  ssize_t *count)
{
  char
    **const vector = list->vector,
    **const filelist = list->filelist,
    *option;

  const size_t
    number_files = list->number_files;

  const ssize_t
    parameters = list->parameters;

  ssize_t
    k;

  for (k=0; k < parameters; k++)
  {
    (*j)++;
    if ((*j) == (ssize_t) number_files)
      break;
    option=filelist[(*j)];
    vector[(*count)++]=ConstantString(option);
  }
}

static void CheckFilenameLength(const char *filename)
{
  if (strlen(filename) >= (MagickPathExtent-1))
    ThrowFatalException(OptionFatalError,"FilenameTruncated");
}

typedef struct _ArgumentParameters
{
  int
    *number_arguments;

  char
    ***arguments,
    **vector;

  ssize_t
    parameters;
} ArgumentParameters;

static void CopyArgumentParameters(const ArgumentParameters *list,ssize_t *i,
  ssize_t *count)
{
  int
    *const number_arguments = list->number_arguments;

  char
    ***const arguments = list->arguments,
    **const vector = list->vector,
    *option;

  const ssize_t
    parameters = list->parameters;

  ssize_t
    j;

  for (j=0; j < parameters; j++)
  {
    (*i)++;
    if ((*i) == (ssize_t) *number_arguments)
      break;
    option=(*arguments)[(*i)];
    vector[(*count)++]=ConstantString(option);
  }
}

typedef struct _ArgumentFileTargets
{
  char
    ***filelist;

  size_t
    *number_files;
} ArgumentFileTargets;

static MagickBooleanType ReadFileList(const char *option,
  const ArgumentFileTargets *targets)
{
  char
    ***const filelist = targets->filelist;

  size_t
    *const number_files = targets->number_files;

  char
    *files;

  ExceptionInfo
    *exception;

  int
    length;

  ssize_t
    j;

  exception=AcquireExceptionInfo();
  files=FileToString(option,~0UL,exception);
  exception=DestroyExceptionInfo(exception);
  if (files == (char *) NULL)
    return(MagickFalse);
  (*filelist)=StringToArgv(files,&length);
  if ((*filelist) == (char **) NULL)
    return(MagickFalse);
  files=DestroyString(files);
  (*filelist)[0]=DestroyString((*filelist)[0]);
  for (j=0; j < (ssize_t) (length-1); j++)
    (*filelist)[j]=(*filelist)[j+1];
  (*number_files)=(size_t) length-1;
  return(MagickTrue);
}

static ssize_t FindNonDirectory(char **filelist,const size_t number_files)
{
  ssize_t
    j;

  for (j=0; j < (ssize_t) number_files; j++)
    if (IsPathDirectory(filelist[j]) <= 0)
      break;
  return(j);
}

#include "MagickCore/utility-expand-wildcard-private.h"

#endif
