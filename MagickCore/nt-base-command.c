/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%                                N   N  TTTTT                                 %
%                                NN  N    T                                   %
%                                N N N    T                                   %
%                                N  NN    T                                   %
%                                N   N    T                                   %
%                                                                             %
%                         BBBB    AAA   SSSSS  EEEEE                          %
%                         B   B  A   A  SS     E                              %
%                         BBBB   AAAAA   SSS   EEE                            %
%                         B   B  A   A     SS  E                              %
%                         BBBB   A   A  SSSSS  EEEEE                          %
%                                                                             %
%                CCCC   OOO   M   M  M   M   AAA   N   N  DDDD                %
%               C      O   O  MM MM  MM MM  A   A  NN  N  D   D               %
%               C      O   O  M M M  M M M  AAAAA  N N N  D   D               %
%               C      O   O  M   M  M   M  A   A  N  NN  D   D               %
%                CCCC   OOO   M   M  M   M  A   A  N   N  DDDD                %
%                                                                             %
%                                                                             %
%                           Windows System Command                            %
%                                                                             %
%                               Software Design                               %
%                                    Cristy                                   %
%                                December 1996                                %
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
#if defined(MAGICKCORE_WINDOWS_SUPPORT)
#include "MagickCore/client.h"
#include "MagickCore/distribute-cache-private.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/image-private.h"
#include "MagickCore/locale_.h"
#include "MagickCore/log.h"
#include "MagickCore/magick.h"
#include "MagickCore/memory_.h"
#include "MagickCore/memory-private.h"
#include "MagickCore/nt-base.h"
#include "MagickCore/nt-base-private.h"
#include "MagickCore/resource_.h"
#include "MagickCore/resource-private.h"
#include "MagickCore/timer.h"
#include "MagickCore/string_.h"
#include "MagickCore/string-private.h"
#include "MagickCore/utility.h"
#include "MagickCore/utility-private.h"
#include "MagickCore/version.h"
#if defined(MAGICKCORE_LTDL_DELEGATE)
#  include "ltdl.h"
#endif
#if defined(MAGICKCORE_CIPHER_SUPPORT)
#include <ntsecapi.h>
#include <wincrypt.h>
#endif
#include "MagickCore/nt-base-shared-private.h"

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   N T S y s t e m C o m m a n d                                             %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  NTSystemCommand() executes the specified command and waits until it
%  terminates.  The returned value is the exit status of the command.
%
%  The format of the NTSystemCommand method is:
%
%      int NTSystemCommand(MagickFalse,const char *command)
%
%  A description of each parameter follows:
%
%    o command: This string is the command to execute.
%
%    o output: an optional buffer to store the output from stderr/stdout.
%
*/
#define CleanupOutputHandles \
  if (read_output != (HANDLE) NULL) \
    { \
       CloseHandle(read_output); \
       read_output=(HANDLE) NULL; \
       CloseHandle(write_output); \
       write_output=(HANDLE) NULL; \
    }

#define CopyLastError \
  last_error=GetLastError(); \
  if (output != (char *) NULL) \
    { \
      error=NTGetLastErrorMessage(last_error); \
      if (error != (char *) NULL) \
        { \
          (void) CopyMagickString(output,error,MagickPathExtent); \
          error=DestroyString(error); \
        } \
    }

static void CreateCommandOutputPipe(const char *output,
  HANDLE *caller_read_output,HANDLE *caller_write_output,
  STARTUPINFO *caller_startup_info)
{
  HANDLE
    read_output = (*caller_read_output),
    write_output = (*caller_write_output);

  STARTUPINFO
    startup_info = (*caller_startup_info);

  if (output != (char *) NULL)
    {
      if (CreatePipe(&read_output,&write_output,NULL,0))
        {
          if (SetHandleInformation(write_output,HANDLE_FLAG_INHERIT,
              HANDLE_FLAG_INHERIT))
            {
              startup_info.dwFlags|=STARTF_USESTDHANDLES;
              startup_info.hStdOutput=write_output;
              startup_info.hStdError=write_output;
            }
          else
            CleanupOutputHandles;
        }
      else
        read_output=(HANDLE) NULL;
    }
  (*caller_read_output)=read_output;
  (*caller_write_output)=write_output;
  (*caller_startup_info)=startup_info;
}

static size_t ReadCommandOutputPipe(HANDLE read_output,char *output,
  size_t output_offset,DWORD size)
{
  while (size > 0)
  {
    char
      buffer[MagickPathExtent];

    DWORD
      bytes_read;

    if (ReadFile(read_output,buffer,MagickPathExtent-1,&bytes_read,NULL))
      {
        size_t
          count;

        count=MagickMin(MagickPathExtent-output_offset,
          (size_t) bytes_read+1);
        if (count > 0)
          {
            (void) CopyMagickString(output+output_offset,buffer,count);
            output_offset+=count-1;
          }
      }
    if (!PeekNamedPipe(read_output,NULL,0,NULL,&size,NULL))
      break;
  }
  return(output_offset);
}

static int WaitForCommandProcess(const PROCESS_INFORMATION process_info,
  HANDLE read_output,char *output)
{
  int
    status;

  size_t
    output_offset;

  output_offset=0;
  status=STATUS_TIMEOUT;
  while (status == STATUS_TIMEOUT)
  {
    DWORD
      size;

    status=WaitForSingleObject(process_info.hProcess,1000);
    size=0;
    if (read_output != (HANDLE) NULL)
      if (!PeekNamedPipe(read_output,NULL,0,NULL,&size,NULL))
        break;
    output_offset=ReadCommandOutputPipe(read_output,output,output_offset,
      size);
  }
  return(status);
}

static int FinishCommandProcess(const PROCESS_INFORMATION process_info,
  HANDLE read_output,HANDLE write_output,char *output)
{
  char
    *error;

  DWORD
    child_status,
    last_error;

  int
    status;

  status=WaitForCommandProcess(process_info,read_output,output);
  if (status != WAIT_OBJECT_0)
    {
      CopyLastError;
      CleanupOutputHandles;
      return(status);
    }
  status=GetExitCodeProcess(process_info.hProcess,&child_status);
  if (status == 0)
    {
      CopyLastError;
      CleanupOutputHandles;
      return(-1);
    }
  CloseHandle(process_info.hProcess);
  CloseHandle(process_info.hThread);
  CleanupOutputHandles;
  return((int) child_status);
}

static inline MagickBooleanType IsAsynchronousCommand(const char *command)
{
  return(command[strlen(command)-1] == '&' ? MagickTrue : MagickFalse);
}

MagickPrivate int NTSystemCommand(const char *command,char *output)
{
  char
    *error,
    local_command[MagickPathExtent];

  DWORD
    last_error;

  int
    status;

  MagickBooleanType
    asynchronous;

  HANDLE
    read_output,
    write_output;

  PROCESS_INFORMATION
    process_info;

  STARTUPINFO
    startup_info;

  if (command == (char *) NULL)
    return(-1);
  read_output=(HANDLE) NULL;
  write_output=(HANDLE) NULL;
  GetStartupInfo(&startup_info);
  startup_info.dwFlags=STARTF_USESHOWWINDOW;
  startup_info.wShowWindow=SW_SHOWMINNOACTIVE;
  (void) CopyMagickString(local_command,command,MagickPathExtent);
  asynchronous=IsAsynchronousCommand(command);
  if (asynchronous != MagickFalse)
    {
      local_command[strlen(command)-1]='\0';
      startup_info.wShowWindow=SW_SHOWDEFAULT;
    }
  else
    {
      if (command[strlen(command)-1] == '|')
        local_command[strlen(command)-1]='\0';
      else
        startup_info.wShowWindow=SW_HIDE;
      read_output=(HANDLE) NULL;
      CreateCommandOutputPipe(output,&read_output,&write_output,
        &startup_info);
    }
  status=CreateProcess((LPCTSTR) NULL,local_command,(LPSECURITY_ATTRIBUTES)
    NULL,(LPSECURITY_ATTRIBUTES) NULL,(BOOL) TRUE,(DWORD)
    NORMAL_PRIORITY_CLASS,(LPVOID) NULL,(LPCSTR) NULL,&startup_info,
    &process_info);
  if (status == 0)
    {
      CopyLastError;
      CleanupOutputHandles;
      return(last_error == ERROR_FILE_NOT_FOUND ? 127 : -1);
    }
  if (output != (char *) NULL)
    *output='\0';
  if (asynchronous != MagickFalse)
    return(status == 0);
  return(FinishCommandProcess(process_info,read_output,write_output,output));
}
#endif
