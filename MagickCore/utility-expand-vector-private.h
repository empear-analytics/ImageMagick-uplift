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

  MagickCore private methods of utility-expand.c: the argument vector helpers of
  ExpandFilenames, HasFileListFiles to FinishArgumentVector; included by
  that file only.
*/
#ifndef MAGICKCORE_UTILITY_EXPAND_VECTOR_PRIVATE_H
#define MAGICKCORE_UTILITY_EXPAND_VECTOR_PRIVATE_H

static MagickBooleanType HasFileListFiles(char ***filelist,
  const size_t number_files)
{
  ssize_t
    j;

  if ((*filelist) == (char **) NULL)
    return(MagickFalse);
  j=FindNonDirectory((*filelist),number_files);
  if (j == (ssize_t) number_files)
    {
      (*filelist)=DestroyFileList((*filelist),number_files);
      return(MagickFalse);
    }
  return(MagickTrue);
}

static void LogExpandedCommandLine(char **vector,const ssize_t count)
{
  if (IsEventLogging() != MagickFalse)
    {
      char
        *command_line;

      command_line=AcquireCommandLine(vector,count);
      (void) LogMagickEvent(ConfigureEvent,GetMagickModule(),
        "Command line: %s",command_line);
      command_line=DestroyString(command_line);
    }
}

static char **AcquireArgumentVector(const int *number_arguments,
  char ***arguments)
{
  char
    **vector;

  magick_unreferenced(arguments);
  /*
    Allocate argument vector.
  */
  assert(number_arguments != (int *) NULL);
  assert(arguments != (char ***) NULL);
  if (IsEventLogging() != MagickFalse)
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"...");
  vector=(char **) AcquireQuantumMemory((size_t) (*number_arguments+1),
    sizeof(*vector));
  if (vector == (char **) NULL)
    ThrowFatalException(ResourceLimitFatalError,"MemoryAllocationFailed");
  return(vector);
}

static MagickBooleanType CollectArgumentFiles(
  const WildcardArgument *wildcard,char *magick,
  const ArgumentFileTargets *targets)
{
  char
    *const option = wildcard->option,
    *const filename = wildcard->filename;

  char
    ***const filelist = targets->filelist;

  size_t
    *const number_files = targets->number_files;

  if (ParseExpandableArgument(option,filename,magick) == MagickFalse)
    return(MagickFalse);
  if (ListArgumentFiles(wildcard,filelist,number_files) == MagickFalse)
    return(MagickFalse);
  if (HasFileListFiles(filelist,*number_files) == MagickFalse)
    return(MagickFalse);
  return(MagickTrue);
}

static void FinishArgumentVector(int *number_arguments,char ***arguments,
  char **vector,const ssize_t count)
{
  vector[count]=(char *) NULL;
  LogExpandedCommandLine(vector,count);
  *number_arguments=(int) count;
  *arguments=vector;
}

#endif
