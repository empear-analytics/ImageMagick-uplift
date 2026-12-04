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

  MagickCore private methods of utility-expand.c: the wildcard and file list
  helpers of ExpandFilenames, ParseExpandableArgument to ListArgumentFiles;
  included by utility-expand-private.h only.
*/
#ifndef MAGICKCORE_UTILITY_EXPAND_WILDCARD_PRIVATE_H
#define MAGICKCORE_UTILITY_EXPAND_WILDCARD_PRIVATE_H

static MagickBooleanType ParseExpandableArgument(const char *option,
  char *filename,char *magick)
{
  if ((*option == '"') || (*option == '\''))
    return(MagickFalse);
  GetPathComponent(option,TailPath,filename);
  GetPathComponent(option,MagickPath,magick);
  if (IsTextMagick(magick) != MagickFalse)
    return(MagickFalse);
  if ((IsGlob(filename) == MagickFalse) && (*option != '@'))
    return(MagickFalse);
  if (IsPathAccessible(option) != MagickFalse)
    return(MagickFalse);
  return(MagickTrue);
}

static void ComposeListedFilename(char *filename,const char *path,
  char **filelist,const ssize_t j)
{
  (void) CopyMagickString(filename,path,MagickPathExtent);
  if (*path != '\0')
    (void) ConcatenateMagickString(filename,DirectorySeparator,
      MagickPathExtent);
  if (filelist[j] != (char *) NULL)
    (void) ConcatenateMagickString(filename,filelist[j],MagickPathExtent);
  filelist[j]=DestroyString(filelist[j]);
}

typedef struct _FileListTransfer
{
  char
    **vector,
    **filelist;

  size_t
    number_files;

  const char
    *path,
    *magick,
    *subimage;
} FileListTransfer;

static void TransferFileList(const FileListTransfer *transfer,char *filename,
  ssize_t *count,MagickBooleanType *destroy)
{
  char
    **const vector = transfer->vector,
    **const filelist = transfer->filelist,
    *option;

  const size_t
    number_files = transfer->number_files;

  const char
    *const path = transfer->path,
    *const magick = transfer->magick,
    *const subimage = transfer->subimage;

  ssize_t
    j,
    parameters;

  for (j=0; j < (ssize_t) number_files; j++)
  {
    option=filelist[j];
    parameters=ParseCommandOption(MagickCommandOptions,MagickFalse,option);
    if (parameters > 0)
      {
        FileListParameters
          list;

        /*
          Do not expand command option parameters.
        */
        vector[(*count)++]=ConstantString(option);
        list.vector=vector;
        list.filelist=filelist;
        list.number_files=number_files;
        list.parameters=parameters;
        CopyFileListParameters(&list,&j,&(*count));
        continue;
      }
    ComposeListedFilename(filename,path,filelist,j);
    CheckFilenameLength(filename);
    if (IsPathDirectory(filename) <= 0)
      {
        char
          file_path[MagickPathExtent];

        FormatExpandedPath(file_path,magick,filename,subimage);
        CheckFilenameLength(file_path);
        DestroyOriginalArgument(vector,&(*count),&(*destroy));
        vector[(*count)++]=ConstantString(file_path);
      }
  }
}

typedef struct _WildcardArgument
{
  char
    *option,
    *filename,
    *path,
    *subimage,
    *home_directory;
} WildcardArgument;

static void ListWildcardFiles(const WildcardArgument *wildcard,
  char ***filelist,size_t *number_files)
{
  char
    *const option = wildcard->option,
    *const filename = wildcard->filename,
    *const path = wildcard->path,
    *const subimage = wildcard->subimage,
    *const home_directory = wildcard->home_directory;

  /*
    Generate file list from wildcard filename (e.g. *.jpg).
  */
  GetPathComponent(option,HeadPath,path);
  GetPathComponent(option,SubimagePath,subimage);
  ExpandFilename(path);
  if (*home_directory == '\0')
    getcwd_utf8(home_directory,MagickPathExtent-1);
  (*filelist)=ListFiles(*path == '\0' ? home_directory : path,filename,
    number_files);
}

static MagickBooleanType ListArgumentFiles(const WildcardArgument *wildcard,
  char ***filelist,size_t *number_files)
{
  char
    *const option = wildcard->option;

  if (*option != '@')
    ListWildcardFiles(wildcard,filelist,number_files);
  else
    {
      ArgumentFileTargets
        targets;

      /*
        Generate file list from file list (e.g. @filelist.txt).
      */
      targets.filelist=filelist;
      targets.number_files=number_files;
      if (ReadFileList(option,&targets) == MagickFalse)
        return(MagickFalse);
    }
  return(MagickTrue);
}

#endif
