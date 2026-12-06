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
%  GGGG  H   H   OOO   SSSSS  TTTTT  SSSSS   CCCC  RRRR   IIIII  PPPP   TTTTT %
% G      H   H  O   O  SS       T    SS     C      R   R    I    P   P    T   %
% G  GG  HHHHH  O   O   SSS     T     SSS   C      RRRR     I    PPPP     T   %
% G   G  H   H  O   O     SS    T       SS  C      R R      I    P        T   %
%  GGG   H   H   OOO   SSSSS    T    SSSSS   CCCC  R  R   IIIII  P        T   %
%                                                                             %
%                                                                             %
%                         Windows Ghostscript Loader                          %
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
  Typedef declarations.
*/
/*
  We need to make sure only one instance is created for each process and that
  is why we wrap the new/delete instance methods.

  From: http://www.ghostscript.com/doc/current/API.htm
    "The Win32 DLL gsdll32.dll can be used by multiple programs simultaneously,
     but only once within each process"
*/
typedef struct _NTGhostInfo
{
  void
    (MagickDLLCall *delete_instance)(gs_main_instance *);

  int
    (MagickDLLCall *new_instance)(gs_main_instance **,void *);

  MagickBooleanType
    has_instance;
} NTGhostInfo;

typedef struct _GhostscriptVersionTargets
{
  int
    *root_index;

  const char
    **product_family;

  int
    *major_version,
    *minor_version,
    *patch_version;
} GhostscriptVersionTargets;

/*
  Constant declarations.
*/
static NTGhostInfo
  nt_ghost_info;

static GhostInfo
  ghost_info;

static void
  *ghost_handle = (void *) NULL;

static SemaphoreInfo
  *ghost_semaphore = (SemaphoreInfo *) NULL;

struct
{
  const HKEY
    hkey;

  const char
    *name;
}
const registry_roots[2] =
{
  { HKEY_CURRENT_USER,  "HKEY_CURRENT_USER"  },
  { HKEY_LOCAL_MACHINE, "HKEY_LOCAL_MACHINE" }
};

/*
  External declarations.
*/
static void MagickDLLCall NTGhostscriptDeleteInstance(
  gs_main_instance *instance)
{
  LockSemaphoreInfo(ghost_semaphore);
  nt_ghost_info.delete_instance(instance);
  nt_ghost_info.has_instance=MagickFalse;
  UnlockSemaphoreInfo(ghost_semaphore);
}

static int MagickDLLCall NTGhostscriptNewInstance(gs_main_instance **pinstance,
  void *caller_handle)
{
  int
    status;

  LockSemaphoreInfo(ghost_semaphore);
  status=-1;
  if (nt_ghost_info.has_instance == MagickFalse)
    {
      status=nt_ghost_info.new_instance(pinstance,caller_handle);
      if (status >= 0)
        nt_ghost_info.has_instance=MagickTrue;
    }
  UnlockSemaphoreInfo(ghost_semaphore);
  return(status);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   N T G h o s t s c r i p t D L L V e c t o r s                             %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  NTGhostscriptDLLVectors() returns a GhostInfo structure that includes
%  function vectors to invoke Ghostscript DLL functions. A null pointer is
%  returned if there is an error when loading the DLL or retrieving the
%  function vectors.
%
%  The format of the NTGhostscriptDLLVectors method is:
%
%      const GhostInfo *NTGhostscriptDLLVectors(void)
%
*/
static inline MagickBooleanType IsNewerGhostscriptVersion(
  const GhostscriptVersionTargets *version,const int major,const int minor,
  const int patch)
{
  int
    *const major_version = version->major_version,
    *const minor_version = version->minor_version,
    *const patch_version = version->patch_version;

  return(((major > *major_version) ||
    ((major == *major_version) && (minor > *minor_version)) ||
    ((minor == *minor_version) && (patch > *patch_version))) ?
    MagickTrue : MagickFalse);
}

static MagickBooleanType UpdateGhostscriptVersion(
  const GhostscriptVersionTargets *version,const char *key,const int j,
  const char *product)
{
  int
    *const root_index = version->root_index;

  const char
    **const product_family = version->product_family;

  int
    *const major_version = version->major_version,
    *const minor_version = version->minor_version,
    *const patch_version = version->patch_version;

  int
    major,
    minor,
    patch;

  MagickBooleanType
    status;

  status=MagickFalse;
  major=0;
  minor=0;
  patch=0;
  if (MagickSscanf(key,"%d.%d.%d",&major,&minor,&patch) != 3)
    if (MagickSscanf(key,"%d.%d",&major,&minor) != 2)
      return(status);
  if (IsNewerGhostscriptVersion(version,major,minor,patch) != MagickFalse)
    {
      *root_index=j;
      *product_family=product;
      *major_version=major;
      *minor_version=minor;
      *patch_version=patch;
      status=MagickTrue;
    }
  return(status);
}

typedef struct _GhostscriptRegistryScan
{
  const GhostscriptVersionTargets
    *version;

  const char
    **products;

  int
    i,
    j;

  REGSAM
    mode;
} GhostscriptRegistryScan;

static MagickBooleanType ScanGhostscriptRegistryRoot(
  const GhostscriptRegistryScan *scan,char *key,const size_t key_extent)
{
  const GhostscriptVersionTargets
    *const version = scan->version;

  const char
    **const products = scan->products;

  const int
    i = scan->i,
    j = scan->j;

  const REGSAM
    mode = scan->mode;

  HKEY
    hkey;

  MagickBooleanType
    status;

  status=MagickFalse;
  if (RegOpenKeyExA(registry_roots[j].hkey,key,0,mode,&hkey) ==
        ERROR_SUCCESS)
    {
      DWORD
        extent;

      int
        k;

      /*
        Now enumerate the keys.
      */
      extent=(DWORD) (key_extent/sizeof(char));
      for (k=0; RegEnumKeyA(hkey,k,key,extent) == ERROR_SUCCESS; k++)
        if (UpdateGhostscriptVersion(version,key,j,products[i]) !=
              MagickFalse)
          status=MagickTrue;
     (void) RegCloseKey(hkey);
   }
  return(status);
}

static int NTLocateGhostscript(DWORD flags,
  const GhostscriptVersionTargets *version)
{
  int
    *const root_index = version->root_index;

  const char
    **const product_family = version->product_family;

  int
    *const major_version = version->major_version,
    *const minor_version = version->minor_version,
    *const patch_version = version->patch_version;

  int
    i;

  MagickBooleanType
    status;

  static const char
    *products[2] =
    {
      "Artifex Ghostscript",
      "GPL Ghostscript"
    };

  /*
    Find the most recent version of Ghostscript.
  */
  status=MagickFalse;
  *root_index=0;
  *product_family=NULL;
  *major_version=5;
  *minor_version=49; /* min version of Ghostscript is 5.50 */
  for (i=0; i < (ssize_t) (sizeof(products)/sizeof(products[0])); i++)
  {
    char
      key[MagickPathExtent];

    GhostscriptRegistryScan
      scan;

    int
      j;

    REGSAM
      mode;

    (void) FormatLocaleString(key,MagickPathExtent,"SOFTWARE\\%s",products[i]);
    for (j=0; j < (ssize_t) (sizeof(registry_roots)/sizeof(registry_roots[0]));
         j++)
    {
      mode=KEY_READ | flags;
      scan.version=version;
      scan.products=products;
      scan.i=i;
      scan.j=j;
      scan.mode=mode;
      if (ScanGhostscriptRegistryRoot(&scan,key,sizeof(key)) != MagickFalse)
        status=MagickTrue;
    }
  }
  if (status == MagickFalse)
    {
      *major_version=0;
      *minor_version=0;
      *patch_version=0;
    }
  (void) LogMagickEvent(ConfigureEvent,GetMagickModule(),"Ghostscript (%s) "
    "version %d.%d.%d",*product_family,*major_version,*minor_version,*patch_version);
  return(status);
}

static void NTFindGhostscriptProduct(const GhostscriptVersionTargets *version,
  int *flags,BOOL *is_64_bit_version)
{
  const char
    **const product_family = version->product_family;

  if ((*product_family) == (const char *) NULL)
    {
      (*flags)=0;
#if defined(KEY_WOW64_32KEY)
#if defined(_WIN64)
      (*flags)=KEY_WOW64_64KEY;
#else
      (*flags)=KEY_WOW64_32KEY;
#endif
      (void) NTLocateGhostscript((*flags),version);
      if ((*product_family) == (const char *) NULL)
#if defined(_WIN64)
        (*flags)=KEY_WOW64_32KEY;
      else
        (*is_64_bit_version)=TRUE;
#else
      (*flags)=KEY_WOW64_64KEY;
#endif
#endif
    }
  if ((*product_family) == (const char *) NULL)
    {
      (void) NTLocateGhostscript((*flags),version);
#if !defined(_WIN64)
      (*is_64_bit_version)=TRUE;
#endif
    }
}

typedef struct _GhostscriptStringTarget
{
  BOOL
    *is_64_bit;

  char
    *value;

  size_t
    length;
} GhostscriptStringTarget;

static inline void SetGhostscriptBitness(BOOL *is_64_bit,const BOOL value)
{
  if (is_64_bit != NULL)
    *is_64_bit=value;
}

static MagickBooleanType TryGhostscriptPathDLL(const char *name,
  const GhostscriptStringTarget *target,MagickBooleanType *result)
{
  BOOL
    *const is_64_bit = target->is_64_bit;

  char
    *const value = target->value;

  const size_t
    length = target->length;

  char
    buffer[MagickPathExtent],
    *directory;

  directory=(char *) NULL;
  if (LocaleCompare(name,"GS_DLL") != 0)
    return(MagickFalse);
  directory=GetEnvironmentValue("MAGICK_GHOSTSCRIPT_PATH");
  if (directory == (char *) NULL)
    return(MagickFalse);
  (void) FormatLocaleString(buffer,MagickPathExtent,"%s%sgsdll64.dll",
    directory,DirectorySeparator);
  if (IsPathAccessible(buffer) != MagickFalse)
    {
      directory=DestroyString(directory);
      (void) CopyMagickString(value,buffer,length);
      SetGhostscriptBitness(is_64_bit,TRUE);
      (*result)=MagickTrue;
      return(MagickTrue);
    }
  (void) FormatLocaleString(buffer,MagickPathExtent,"%s%sgsdll32.dll",
    directory,DirectorySeparator);
  if (IsPathAccessible(buffer) != MagickFalse)
    {
      directory=DestroyString(directory);
      (void) CopyMagickString(value,buffer,length);
      SetGhostscriptBitness(is_64_bit,FALSE);
      (*result)=MagickTrue;
      return(MagickTrue);
    }
  (*result)=MagickFalse;
  return(MagickTrue);
}

static unsigned char *GetGhostscriptRegistryValue(
  const GhostscriptVersionTargets *version,const int flags,const char *name,
  char *buffer)
{
  const int
    root_index = *version->root_index;

  const char
    *const product_family = *version->product_family;

  const int
    major_version = *version->major_version,
    minor_version = *version->minor_version,
    patch_version = *version->patch_version;

  unsigned char
    *registry_value;

  (void) FormatLocaleString(buffer,MagickPathExtent,"SOFTWARE\\%s\\%d.%.2d.%d",
    product_family,major_version,minor_version,patch_version);
  registry_value=NTGetRegistryValue(registry_roots[root_index].hkey,buffer,
    flags,name);
  if (registry_value == (unsigned char *) NULL)
    {
      (void) FormatLocaleString(buffer,MagickPathExtent,"SOFTWARE\\%s\\%d.%02d",
        product_family,major_version,minor_version);
      registry_value=NTGetRegistryValue(registry_roots[root_index].hkey,buffer,
        flags,name);
    }
  return(registry_value);
}

static MagickBooleanType NTGhostscriptGetString(const char *name,
  BOOL *is_64_bit,char *value,const size_t length)
{
  char
    buffer[MagickPathExtent];

  GhostscriptStringTarget
    target;

  MagickBooleanType
    returned;

  static const char
    *product_family = (const char *) NULL;

  static BOOL
    is_64_bit_version = FALSE;

  static int
    flags = 0,
    major_version = 0,
    minor_version = 0,
    patch_version = 0,
    root_index = 0;

  unsigned char
    *registry_value;

  const GhostscriptVersionTargets
    version = { &root_index, &product_family, &major_version, &minor_version,
      &patch_version };

  /*
    Get a string from the installed Ghostscript.
  */
  *value='\0';
  target.is_64_bit=is_64_bit;
  target.value=value;
  target.length=length;
  if (TryGhostscriptPathDLL(name,&target,&returned) != MagickFalse)
    return(returned);
  NTFindGhostscriptProduct(&version,&flags,&is_64_bit_version);
  if (product_family == (const char *) NULL)
    return(MagickFalse);
  if (is_64_bit != NULL)
    *is_64_bit=is_64_bit_version;
  registry_value=GetGhostscriptRegistryValue(&version,flags,name,buffer);
  if (registry_value == (unsigned char *) NULL)
    return(MagickFalse);
  (void) CopyMagickString(value,(const char *) registry_value,length);
  registry_value=(unsigned char *) RelinquishMagickMemory(registry_value);
  (void) LogMagickEvent(ConfigureEvent,GetMagickModule(),
    "registry: \"%s\\%s\\%s\"=\"%s\"",registry_roots[root_index].name,
    buffer,name,value);
  return(MagickTrue);
}

static MagickBooleanType NTGhostscriptDLL(char *path,int length)
{
  static char
    dll[MagickPathExtent] = { "" };

  static BOOL
    is_64_bit;

  *path='\0';
  if ((*dll == '\0') &&
      (NTGhostscriptGetString("GS_DLL",&is_64_bit,dll,sizeof(dll)) != MagickTrue))
    return(MagickFalse);
#if defined(_WIN64)
  if (!is_64_bit)
    return(MagickFalse);
#else
  if (is_64_bit)
    return(MagickFalse);
#endif
  (void) CopyMagickString(path,dll,length);
  return(MagickTrue);
}

static inline MagickBooleanType NTGhostscriptHasValidHandle()
{
  if (nt_ghost_info.delete_instance == NULL)
    return(MagickFalse);
  if (ghost_info.exit == NULL)
    return(MagickFalse);
  if (nt_ghost_info.new_instance == NULL)
    return(MagickFalse);
  if (ghost_info.set_stdio == NULL)
    return(MagickFalse);
  if (ghost_info.init_with_args == NULL)
    return(MagickFalse);
  if (ghost_info.revision == NULL)
    return(MagickFalse);
  return(MagickTrue);
}

static void LockGhostscriptSemaphore(void)
{
  if (ghost_semaphore == (SemaphoreInfo *) NULL)
    ActivateSemaphoreInfo(&ghost_semaphore);
  LockSemaphoreInfo(ghost_semaphore);
}

static void NTBindGhostscriptVectors(void)
{
  (void) memset((void *) &nt_ghost_info,0,sizeof(NTGhostInfo));
  nt_ghost_info.delete_instance=(void (MagickDLLCall *)(gs_main_instance *)) (
    lt_dlsym(ghost_handle,"gsapi_delete_instance"));
  nt_ghost_info.new_instance=(int (MagickDLLCall *)(gs_main_instance **,
    void *)) (lt_dlsym(ghost_handle,"gsapi_new_instance"));
  nt_ghost_info.has_instance=MagickFalse;
  (void) memset((void *) &ghost_info,0,sizeof(GhostInfo));
  ghost_info.delete_instance=NTGhostscriptDeleteInstance;
  ghost_info.exit=(int (MagickDLLCall *)(gs_main_instance*))
    lt_dlsym(ghost_handle,"gsapi_exit");
  ghost_info.init_with_args=(int (MagickDLLCall *)(gs_main_instance *,int,
    char **)) (lt_dlsym(ghost_handle,"gsapi_init_with_args"));
  ghost_info.new_instance=NTGhostscriptNewInstance;
  ghost_info.run_string=(int (MagickDLLCall *)(gs_main_instance *,const char *,
    int,int *)) (lt_dlsym(ghost_handle,"gsapi_run_string"));
  ghost_info.set_arg_encoding=(int (MagickDLLCall*)(gs_main_instance*, int)) (
    lt_dlsym(ghost_handle, "gsapi_set_arg_encoding"));
  ghost_info.set_stdio=(int (MagickDLLCall *)(gs_main_instance *,int(
    MagickDLLCall *)(void *,char *,int),int(MagickDLLCall *)(void *,
    const char *,int),int(MagickDLLCall *)(void *,const char *,int)))
    (lt_dlsym(ghost_handle,"gsapi_set_stdio"));
  ghost_info.revision=(int (MagickDLLCall *)(gsapi_revision_t *,int)) (
    lt_dlsym(ghost_handle,"gsapi_revision"));
}

MagickPrivate const GhostInfo *NTGhostscriptDLLVectors(void)
{
  char
    path[MagickPathExtent];

  LockGhostscriptSemaphore();
  if (ghost_handle != (void *) NULL)
    {
      UnlockSemaphoreInfo(ghost_semaphore);
      if (NTGhostscriptHasValidHandle() == MagickTrue)
        return(&ghost_info);
      return((GhostInfo *) NULL);
    }
  if (NTGhostscriptDLL(path,sizeof(path)) != MagickTrue)
    {
      UnlockSemaphoreInfo(ghost_semaphore);
      return((GhostInfo *) NULL);
    }
  ghost_handle=lt_dlopen(path);
  if (ghost_handle == (void *) NULL)
    {
      UnlockSemaphoreInfo(ghost_semaphore);
      return((GhostInfo *) NULL);
    }
  NTBindGhostscriptVectors();
  UnlockSemaphoreInfo(ghost_semaphore);
  if (NTGhostscriptHasValidHandle() == MagickTrue)
    return(&ghost_info);
  return((GhostInfo *) NULL);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   N T G h o s t s c r i p t E X E                                           %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  NTGhostscriptEXE() obtains the path to the latest Ghostscript executable.
%  The method returns FALSE if a full path value is not obtained and returns
%  a default path of gswin32c.exe.
%
%  The format of the NTGhostscriptEXE method is:
%
%      void NTGhostscriptEXE(char *path,int length)
%
%  A description of each parameter follows:
%
%    o path: return the Ghostscript executable path here.
%
%    o length: length of buffer.
%
*/
MagickPrivate void NTGhostscriptEXE(char *path,int length)
{
  char
    *p;

  static char
    program[MagickPathExtent] = { "" };

  static BOOL
    is_64_bit_version = FALSE;

  if (*program == '\0')
    {
      LockGhostscriptSemaphore();
      if (*program == '\0')
        {
          if (NTGhostscriptGetString("GS_DLL",&is_64_bit_version,program,
                sizeof(program)) == MagickFalse)
            {
              UnlockSemaphoreInfo(ghost_semaphore);
#if defined(_WIN64)
              (void) CopyMagickString(program,"gswin64c.exe",sizeof(program));
#else
              (void) CopyMagickString(program,"gswin32c.exe",sizeof(program));
#endif
              (void) CopyMagickString(path,program,length);
              return;
            }
          p=strrchr(program,'\\');
          if (p != (char *) NULL)
            {
              p++;
              *p='\0';
              (void) ConcatenateMagickString(program,is_64_bit_version ?
                "gswin64c.exe" : "gswin32c.exe",sizeof(program));
            }
        }
      UnlockSemaphoreInfo(ghost_semaphore);
    }
  (void) CopyMagickString(path,program,length);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   N T G h o s t s c r i p t F o n t s                                       %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  NTGhostscriptFonts() obtains the path to the Ghostscript fonts.  The method
%  returns false if it cannot determine the font path.
%
%  The format of the NTGhostscriptFonts method is:
%
%      MagickBooleanType NTGhostscriptFonts(char *path,int length)
%
%  A description of each parameter follows:
%
%    o path: return the font path here.
%
%    o length: length of the path buffer.
%
*/
static MagickBooleanType NTGhostscriptFontPath(char *buffer,char *path,
  int length)
{
  char
    filename[MagickPathExtent];

  char
    *p,
    *q;

  for (p=buffer-1; p != (char *) NULL; p=strchr(p+1,DirectoryListSeparator))
  {
    (void) CopyMagickString(path,p+1,length+1);
    q=strchr(path,DirectoryListSeparator);
    if (q != (char *) NULL)
      *q='\0';
    (void) FormatLocaleString(filename,MagickPathExtent,"%s%sfonts.dir",path,
      DirectorySeparator);
    if (IsPathAccessible(filename) != MagickFalse)
      return(MagickTrue);
    (void) FormatLocaleString(filename,MagickPathExtent,"%s%sn019003l.pfb",path,
      DirectorySeparator);
    if (IsPathAccessible(filename) != MagickFalse)
      return(MagickTrue);
  }
  *path='\0';
  return(MagickFalse);
}

MagickPrivate MagickBooleanType NTGhostscriptFonts(char *path,int length)
{
  char
    buffer[MagickPathExtent],
    *directory;

  *path='\0';
  directory=GetEnvironmentValue("MAGICK_GHOSTSCRIPT_FONT_PATH");
  if (directory != (char *) NULL)
    {
      (void) CopyMagickString(buffer,directory,MagickPathExtent);
      directory=DestroyString(directory);
    }
  else
    {
      if (NTGhostscriptGetString("GS_LIB",NULL,buffer,
            MagickPathExtent) == MagickFalse)
        return(MagickFalse);
    }
  return(NTGhostscriptFontPath(buffer,path,length));
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   N T G h o s t s c r i p t U n L o a d D L L                               %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  NTGhostscriptUnLoadDLL() unloads the Ghostscript DLL and returns TRUE if
%  it succeeds.
%
%  The format of the NTGhostscriptUnLoadDLL method is:
%
%      int NTGhostscriptUnLoadDLL(void)
%
*/
MagickPrivate void NTGhostscriptUnLoadDLL(void)
{
  LockGhostscriptSemaphore();
  if (ghost_handle != (void *) NULL)
    {
      (void) lt_dlclose(ghost_handle);
      ghost_handle=(void *) NULL;
      (void) memset((void *) &ghost_info,0,sizeof(GhostInfo));
    }
  UnlockSemaphoreInfo(ghost_semaphore);
  RelinquishSemaphoreInfo(&ghost_semaphore);
}
#endif
