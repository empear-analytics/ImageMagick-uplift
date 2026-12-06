/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%                                                                             %
%                                 N   N  TTTTT                                %
%                                 NN  N    T                                  %
%                                 N N N    T                                  %
%                                 N  NN    T                                  %
%                                 N   N    T                                  %
%                                                                             %
%                                                                             %
%                   Windows NT Feature Methods for MagickCore                 %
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
#if defined(MAGICKCORE_WINDOWS_SUPPORT) || defined(__CYGWIN__)
#include "MagickCore/cache.h"
#include "MagickCore/colorspace.h"
#include "MagickCore/colorspace-private.h"
#include "MagickCore/draw.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/image-private.h"
#include "MagickCore/locale-private.h"
#include "MagickCore/memory_.h"
#include "MagickCore/memory-private.h"
#include "MagickCore/monitor.h"
#include "MagickCore/monitor-private.h"
#include "MagickCore/nt-base.h"
#include "MagickCore/nt-base-private.h"
#include "MagickCore/nt-feature.h"
#include "MagickCore/pixel-accessor.h"
#include "MagickCore/quantum.h"
#include "MagickCore/string_.h"
#include "MagickCore/token.h"
#include "MagickCore/splay-tree.h"
#include "MagickCore/utility.h"
#if defined(__CYGWIN__)
#define WIN32_LEAN_AND_MEAN
#define VC_EXTRALEAN
#include <windows.h>
#endif

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   I s M a g i c k C o n f l i c t                                           %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  IsMagickConflict() returns true if the image format conflicts with a logical
%  drive (.e.g. X:).
%
%  The format of the IsMagickConflict method is:
%
%      MagickBooleanType IsMagickConflict(const char *magick)
%
%  A description of each parameter follows:
%
%    o magick: Specifies the image format.
%
*/
MagickExport MagickBooleanType NTIsMagickConflict(const char *magick)
{
  MagickBooleanType
    status;

  assert(magick != (char *) NULL);
  if (strlen(magick) > 1)
    return(MagickFalse);
  status=(GetLogicalDrives() & (1 << ((LocaleToUppercase((int)
    (*magick)))-'A'))) != 0 ? MagickTrue : MagickFalse;
  return(status);
}

static const char
  *const TypeStyleNames[] =
  {
    "Italic",
    "Oblique"
  };

static const StyleType
  TypeStyles[] =
  {
    ItalicStyle,
    ObliqueStyle
  };

static const char
  *const TypeWeightNames[] =
  {
    "Bold",
    "Thin",
    "ExtraLight",
    "UltraLight",
    "Light",
    "Normal",
    "Regular",
    "Medium",
    "SemiBold",
    "DemiBold",
    "ExtraBold",
    "UltraBold",
    "Heavy",
    "Black"
  };

static const size_t
  TypeWeights[] =
  {
    700,
    100,
    200,
    200,
    300,
    400,
    400,
    500,
    600,
    600,
    800,
    800,
    900,
    900
  };

static const char
  *const TypeStretchNames[] =
  {
    "Condensed",
    "Expanded",
    "ExtraCondensed",
    "ExtraExpanded",
    "SemiCondensed",
    "SemiExpanded",
    "UltraCondensed",
    "UltraExpanded"
  };

static const StretchType
  TypeStretches[] =
  {
    CondensedStretch,
    ExpandedStretch,
    ExtraCondensedStretch,
    ExtraExpandedStretch,
    SemiCondensedStretch,
    SemiExpandedStretch,
    UltraCondensedStretch,
    UltraExpandedStretch
  };

static const char
  *const AppleRomanTypeNames[] =
  {
    "Symbol",
    "Wingdings",
    "Wingdings-2",
    "Wingdings-3"
  };

typedef struct _TypeTokenTable
{
  const char
    *const *names;

  size_t
    count;
} TypeTokenTable;

static const TypeTokenTable
  TypeStyleTable =
  {
    TypeStyleNames,
    sizeof(TypeStyleNames)/sizeof(*TypeStyleNames)
  },
  TypeWeightTable =
  {
    TypeWeightNames,
    sizeof(TypeWeightNames)/sizeof(*TypeWeightNames)
  },
  TypeStretchTable =
  {
    TypeStretchNames,
    sizeof(TypeStretchNames)/sizeof(*TypeStretchNames)
  },
  AppleRomanTypeTable =
  {
    AppleRomanTypeNames,
    sizeof(AppleRomanTypeNames)/sizeof(*AppleRomanTypeNames)
  };

static size_t GetTypeTokenIndex(const TypeTokenTable *table,const char *token)
{
  size_t
    i;

  for (i=0; i < table->count; i++)
    if (LocaleCompare(token,table->names[i]) == 0)
      break;
  return(i);
}

static MagickBooleanType SetTypeInfoToken(TypeInfo *type_info,
  const char *token)
{
  size_t
    i;

  i=GetTypeTokenIndex(&TypeStyleTable,token);
  if (i < TypeStyleTable.count)
    {
      type_info->style=TypeStyles[i];
      return(MagickTrue);
    }
  i=GetTypeTokenIndex(&TypeWeightTable,token);
  if (i < TypeWeightTable.count)
    {
      type_info->weight=TypeWeights[i];
      return(MagickTrue);
    }
  i=GetTypeTokenIndex(&TypeStretchTable,token);
  if (i < TypeStretchTable.count)
    {
      type_info->stretch=TypeStretches[i];
      return(MagickTrue);
    }
  return(MagickFalse);
}

static char *GetTypeFamilyExtent(TypeInfo *type_info,char *utf8)
{
  char
    *family_extent,
    *q;

  family_extent=utf8;
  for (q=utf8; *q != '\0'; )
    {
      char
        token[MagickPathExtent];

      (void) GetNextToken(q,(const char **) &q,MagickPathExtent,token);
      if (*token == '\0')
        break;
      if (SetTypeInfoToken(type_info,token) == MagickFalse)
        family_extent=q;
    }
  return(family_extent);
}

typedef struct _WindowsFontsFolder
{
  char
    path[MagickPathExtent];
} WindowsFontsFolder;

static void SetWindowsFontsFolder(WindowsFontsFolder *folder,
  const DWORD length)
{
  (void) ConcatenateMagickString(folder->path,"\\fonts\\arial.ttf",
    MagickPathExtent);
  if (IsPathAccessible(folder->path) != MagickFalse)
    {
      folder->path[length-1]=0;
      (void) ConcatenateMagickString(folder->path,"\\fonts\\",MagickPathExtent);
    }
  else
    {
      folder->path[length-1]=0;
      (void) ConcatenateMagickString(folder->path,"\\",MagickPathExtent);
    }
}

static MagickBooleanType OpenWindowsFontsKey(HKEY *reg_key,
  WindowsFontsFolder *folder)
{
  LONG
    res;

  DWORD
    type,
    length;

  (*reg_key)=(HKEY) INVALID_HANDLE_VALUE;
  res=RegOpenKeyExA(HKEY_LOCAL_MACHINE,
    "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",0,KEY_READ,reg_key);
  length=sizeof(folder->path)-1;
  if (res == ERROR_SUCCESS)
    res=RegQueryValueExA((*reg_key),"SystemRoot",NULL,&type,
      (BYTE*) folder->path,&length);
  if (res != ERROR_SUCCESS)
    {
      res=RegOpenKeyExA(HKEY_LOCAL_MACHINE,
        "SOFTWARE\\Microsoft\\Windows\\CurrentVersion",0,KEY_READ,reg_key);
      if (res == ERROR_SUCCESS)
        res=RegQueryValueExA((*reg_key),"SystemRoot",NULL,&type,
          (BYTE*) folder->path,&length);
    }
  if (res == ERROR_SUCCESS)
    res=RegOpenKeyExA((*reg_key),"Fonts",0,KEY_READ,reg_key);
  if (res != ERROR_SUCCESS)
    return(MagickFalse);
  SetWindowsFontsFolder(folder,length);
  return(MagickTrue);
}

static TypeInfo *AcquireWindowsTypeInfo(char *utf8)
{
  char
    buffer[MagickPathExtent],
    *family_extent,
    *pos;

  TypeInfo
    *type_info;

  type_info=(TypeInfo *) AcquireCriticalMemory(sizeof(*type_info));
  (void) memset(type_info,0,sizeof(TypeInfo));
  type_info->path=ConstantString("Windows Fonts");
  type_info->signature=MagickCoreSignature;
  (void) CopyMagickString(buffer,utf8,MagickPathExtent);
  for (pos=buffer; *pos != 0; pos++)
    if (*pos == ' ')
      *pos = '-';
  type_info->name=ConstantString(buffer);
  type_info->description=ConstantString(utf8);
  type_info->format=ConstantString("truetype");
  type_info->stretch=NormalStretch;
  type_info->style=NormalStyle;
  type_info->weight=400;
  /* Some fonts are known to require special encodings */
  if (GetTypeTokenIndex(&AppleRomanTypeTable,type_info->name) <
      AppleRomanTypeTable.count)
    type_info->encoding=ConstantString("AppleRoman");
  family_extent=GetTypeFamilyExtent(type_info,utf8);
  (void) CopyMagickString(buffer,utf8,family_extent-utf8+1);
  (void) StripMagickString(buffer);
  type_info->family=ConstantString(buffer);
  return(type_info);
}

static void SetWindowsTypeGlyphs(TypeInfo *type_info,const char *utf8,
  const WindowsFontsFolder *folder)
{
  char
    buffer[MagickPathExtent];

  if (strchr(utf8,'\\') != (char *) NULL)
    (void) CopyMagickString(buffer,utf8,MagickPathExtent);
  else
    {
      (void) CopyMagickString(buffer,folder->path,MagickPathExtent);
      (void) ConcatenateMagickString(buffer,utf8,MagickPathExtent);
    }
  LocaleLower(buffer);
  type_info->glyphs=ConstantString(buffer);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   N T A c q u i r e T y p e C a c h e                                       %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  NTAcquireTypeCache() loads a Windows TrueType fonts.
%
%  The format of the NTAcquireTypeCache method is:
%
%      MagickBooleanType NTAcquireTypeCache(SplayTreeInfo *type_cache)
%
%  A description of each parameter follows:
%
%    o type_cache: A linked list of fonts.
%
*/
MagickExport MagickBooleanType NTAcquireTypeCache(SplayTreeInfo *type_cache,
  ExceptionInfo *exception)
{
  HKEY
    reg_key;

  LONG
    res;

  WindowsFontsFolder
    fonts_folder;

  DWORD
    type;

  MagickBooleanType
    status;

  /*
    Try to find the right Windows*\CurrentVersion key, the SystemRoot and
    then the Fonts key
  */
  if (OpenWindowsFontsKey(&reg_key,&fonts_folder) == MagickFalse)
    return(MagickFalse);

  {
    TypeInfo
      *type_info;

    DWORD
      registry_index;

    char
      utf8[MagickPathExtent];

    wchar_t
      wide_name[MagickPathExtent],
      wide_value[MagickPathExtent];

    registry_index=0;
    res=ERROR_SUCCESS;
    while (res != ERROR_NO_MORE_ITEMS)
      {
        char
          *pos;

        DWORD
          name_length,
          value_length;

        name_length=MagickPathExtent-1;
        value_length=MagickPathExtent-1;
        res=RegEnumValueW(reg_key,registry_index,(wchar_t *) wide_name,
          &name_length,0,&type,(BYTE *) wide_value,&value_length);
        registry_index++;
        if (res != ERROR_SUCCESS)
          continue;
        WideCharToMultiByte(CP_UTF8,0,wide_name,-1,utf8,sizeof(utf8),NULL,
          NULL);
        if ((pos=strstr(utf8," (TrueType)")) == (char*) NULL)
          continue;
        *pos='\0'; /* Remove (TrueType) from string */
        type_info=AcquireWindowsTypeInfo(utf8);
        WideCharToMultiByte(CP_UTF8,0,wide_value,-1,utf8,sizeof(utf8),NULL,
          NULL);
        SetWindowsTypeGlyphs(type_info,utf8,&fonts_folder);
        status=AddValueToSplayTree(type_cache,type_info->name,type_info);
        if (status == MagickFalse)
          (void) ThrowMagickException(exception,GetMagickModule(),
            ResourceLimitError,"MemoryAllocationFailed","`%s'",type_info->name);
      }
  }
  RegCloseKey(reg_key);
  return(MagickTrue);
}

#endif
