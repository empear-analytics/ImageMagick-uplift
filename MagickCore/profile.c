/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%               PPPP   RRRR    OOO   FFFFF  IIIII  L      EEEEE               %
%               P   P  R   R  O   O  F        I    L      E                   %
%               PPPP   RRRR   O   O  FFF      I    L      EEE                 %
%               P      R R    O   O  F        I    L      E                   %
%               P      R  R    OOO   F      IIIII  LLLLL  EEEEE               %
%                                                                             %
%                                                                             %
%                       MagickCore Image Profile Methods                      %
%                                                                             %
%                              Software Design                                %
%                                   Cristy                                    %
%                                 July 1992                                   %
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
#include "MagickCore/artifact.h"
#include "MagickCore/attribute.h"
#include "MagickCore/cache.h"
#include "MagickCore/color.h"
#include "MagickCore/colorspace-private.h"
#include "MagickCore/configure.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/image.h"
#include "MagickCore/linked-list.h"
#include "MagickCore/memory_.h"
#include "MagickCore/monitor.h"
#include "MagickCore/monitor-private.h"
#include "MagickCore/option.h"
#include "MagickCore/option-private.h"
#include "MagickCore/pixel-accessor.h"
#include "MagickCore/profile.h"
#include "MagickCore/profile-private.h"
#include "MagickCore/property.h"
#include "MagickCore/quantum.h"
#include "MagickCore/quantum-private.h"
#include "MagickCore/resource_.h"
#include "MagickCore/splay-tree.h"
#include "MagickCore/string_.h"
#include "MagickCore/string-private.h"
#include "MagickCore/thread-private.h"
#include "MagickCore/token.h"
#include "MagickCore/utility.h"
#if defined(MAGICKCORE_LCMS_DELEGATE)
#include <wchar.h>
#if defined(MAGICKCORE_HAVE_LCMS_LCMS2_H)
#include <lcms/lcms2.h>
#else
#include "lcms2.h"
#endif
#endif
#if defined(MAGICKCORE_XML_DELEGATE)
#  include <libxml/parser.h>
#  include <libxml/tree.h>
#endif

/*
  Typedef declarations.
*/
typedef struct _ProfileTarget
{
  Image
    *image;

  ExceptionInfo
    *exception;
} ProfileTarget;

/*
  Forward declarations
*/
static MagickBooleanType
  SetImageProfileInternal(const ProfileTarget *,const char *,StringInfo *,
    const MagickBooleanType);

static void
  WriteTo8BimProfile(Image *,const char*,const StringInfo *);

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   A p p e n d I m a g e P r o f i l e P r o p e r t y                       %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  AppendImageProfileProperty() appends a semicolon-delimited value to an image
%  property when the image contains the requested profile.
%
%  The format of the AppendImageProfileProperty method is:
%
%      void AppendImageProfileProperty(Image *image,const char *profile,
%        const char *property,const char *value,ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o profile: the image profile name.
%
%    o property: the image property name.
%
%    o value: the property value to append.
%
%    o exception: return any errors or warnings in this structure.
%
*/
MagickPrivate void AppendImageProfileProperty(Image *image,const char *profile,
  const char *property,const char *value,ExceptionInfo *exception)
{
  char
    *property_value;

  const char
    *current;

  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  assert(profile != (const char *) NULL);
  assert(property != (const char *) NULL);
  assert(value != (const char *) NULL);
  if (GetImageProfile(image,profile) == (const StringInfo *) NULL)
    return;
  current=GetImageProperty(image,property,exception);
  if ((current == (const char *) NULL) || (*current == '\0'))
    {
      (void) SetImageProperty(image,property,value,exception);
      return;
    }
  property_value=AcquireString(current);
  (void) ConcatenateString(&property_value,";");
  (void) ConcatenateString(&property_value,value);
  (void) SetImageProperty(image,property,property_value,exception);
  property_value=DestroyString(property_value);
}

/*
  Typedef declarations
*/
struct _ProfileInfo
{
  char
    *name;

  size_t
    length;

  unsigned char
    *info;

  size_t
    signature;
};

typedef struct _ResourceSpliceSpan
{
  const unsigned char
    *datum;

  size_t
    length;

  const unsigned char
    *p,
    *q;

  ssize_t
    count;
} ResourceSpliceSpan;


/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   C l o n e I m a g e P r o f i l e s                                       %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  CloneImageProfiles() clones one or more image profiles.
%
%  The format of the CloneImageProfiles method is:
%
%      MagickBooleanType CloneImageProfiles(Image *image,
%        const Image *clone_image)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o clone_image: the clone image.
%
*/

typedef char
  *(*CloneKeyFunc)(const char *);

typedef StringInfo
  *(*CloneValueFunc)(const StringInfo *);

static inline void *CloneProfileKey(void *key)
{
  return((void *) ((CloneKeyFunc) ConstantString)((const char *) key));
}

static inline void *CloneProfileValue(void *value)
{
  return((void *) ((CloneValueFunc) CloneStringInfo)((const StringInfo *) value));
}

MagickExport MagickBooleanType CloneImageProfiles(Image *image,
  const Image *clone_image)
{
  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  assert(clone_image != (const Image *) NULL);
  assert(clone_image->signature == MagickCoreSignature);
  if (IsEventLogging() != MagickFalse)
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"%s",image->filename);
  if (clone_image->profiles != (void *) NULL)
    {
      if (image->profiles != (void *) NULL)
        DestroyImageProfiles(image);
      image->profiles=CloneSplayTree((SplayTreeInfo *) clone_image->profiles,
        CloneProfileKey,CloneProfileValue);
    }
  return(MagickTrue);
}

static void TraceImageProfiles(const Image *image)
{
  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  if (IsEventLogging() != MagickFalse)
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"%s",image->filename);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   D e l e t e I m a g e P r o f i l e                                       %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  DeleteImageProfile() deletes a profile from the image by its name.
%
%  The format of the DeleteImageProfile method is:
%
%      MagickBooleanType DeleteImageProfile(Image *image,const char *name)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o name: the profile name.
%
*/
MagickExport MagickBooleanType DeleteImageProfile(Image *image,const char *name)
{
  TraceImageProfiles(image);
  if (image->profiles == (SplayTreeInfo *) NULL)
    return(MagickFalse);
  WriteTo8BimProfile(image,name,(StringInfo *) NULL);
  return(DeleteNodeFromSplayTree((SplayTreeInfo *) image->profiles,name));
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   D e s t r o y I m a g e P r o f i l e s                                   %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  DestroyImageProfiles() releases memory associated with an image profile map.
%
%  The format of the DestroyProfiles method is:
%
%      void DestroyImageProfiles(Image *image)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
*/
MagickExport void DestroyImageProfiles(Image *image)
{
  if (image->profiles != (SplayTreeInfo *) NULL)
    image->profiles=DestroySplayTree((SplayTreeInfo *) image->profiles);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   G e t I m a g e P r o f i l e                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  GetImageProfile() gets a profile associated with an image by name.
%
%  The format of the GetImageProfile method is:
%
%      const StringInfo *GetImageProfile(const Image *image,const char *name)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o name: the profile name.
%
*/
MagickExport const StringInfo *GetImageProfile(const Image *image,
  const char *name)
{
  const StringInfo
    *profile;

  TraceImageProfiles(image);
  if (image->profiles == (SplayTreeInfo *) NULL)
    return((StringInfo *) NULL);
  profile=(const StringInfo *) GetValueFromSplayTree((SplayTreeInfo *)
    image->profiles,name);
  return(profile);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   G e t N e x t I m a g e P r o f i l e                                     %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  GetNextImageProfile() gets the next profile name for an image.
%
%  The format of the GetNextImageProfile method is:
%
%      char *GetNextImageProfile(const Image *image)
%
%  A description of each parameter follows:
%
%    o hash_info: the hash info.
%
*/
MagickExport char *GetNextImageProfile(const Image *image)
{
  TraceImageProfiles(image);
  if (image->profiles == (SplayTreeInfo *) NULL)
    return((char *) NULL);
  return((char *) GetNextKeyInSplayTree((SplayTreeInfo *) image->profiles));
}


/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   R e m o v e I m a g e P r o f i l e                                       %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  RemoveImageProfile() removes a named profile from the image and returns its
%  value.
%
%  The format of the RemoveImageProfile method is:
%
%      void *RemoveImageProfile(Image *image,const char *name)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o name: the profile name.
%
*/
MagickExport StringInfo *RemoveImageProfile(Image *image,const char *name)
{
  StringInfo
    *profile;

  TraceImageProfiles(image);
  if (image->profiles == (SplayTreeInfo *) NULL)
    return((StringInfo *) NULL);
  WriteTo8BimProfile(image,name,(StringInfo *) NULL);
  profile=(StringInfo *) RemoveNodeFromSplayTree((SplayTreeInfo *)
    image->profiles,name);
  return(profile);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   R e s e t P r o f i l e I t e r a t o r                                   %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  ResetImageProfileIterator() resets the image profile iterator.  Use it in
%  conjunction with GetNextImageProfile() to iterate over all the profiles
%  associated with an image.
%
%  The format of the ResetImageProfileIterator method is:
%
%      void ResetImageProfileIterator(const Image *image)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
*/
MagickExport void ResetImageProfileIterator(const Image *image)
{
  TraceImageProfiles(image);
  if (image->profiles == (SplayTreeInfo *) NULL)
    return;
  ResetSplayTreeIterator((SplayTreeInfo *) image->profiles);
}

static void SetProfileFromResource(const ProfileTarget *target,
  const char *name,const unsigned char *p,const ssize_t count)
{
  ExceptionInfo
    *const exception = target->exception;

  StringInfo
    *profile;

  profile=BlobToProfileStringInfo(name,p,(size_t) count,exception);
  if (profile != (StringInfo *) NULL)
    (void) SetImageProfileInternal(target,GetStringInfoName(profile),
      profile,MagickTrue);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   S e t I m a g e P r o f i l e                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  SetImageProfile() adds a named profile to the image.  If a profile with the
%  same name already exists, it is replaced.  This method differs from the
%  ProfileImage() method in that it does not apply CMS color profiles.
%
%  The format of the SetImageProfile method is:
%
%      MagickBooleanType SetImageProfile(Image *image,const char *name,
%        const StringInfo *profile)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o name: the profile name, for example icc, exif, and 8bim (8bim is the
%      Photoshop wrapper for iptc profiles).
%
%    o profile: A StringInfo structure that contains the named profile.
%
*/

static void *DestroyProfile(void *profile)
{
  return((void *) DestroyStringInfo((StringInfo *) profile));
}

static inline const unsigned char *ReadResourceByte(const unsigned char *p,
  unsigned char *quantum)
{
  *quantum=(*p++);
  return(p);
}

static inline const unsigned char *ReadResourceLong(const unsigned char *p,
  unsigned int *quantum)
{
  *quantum=(unsigned int) (*p++) << 24;
  *quantum|=(unsigned int) (*p++) << 16;
  *quantum|=(unsigned int) (*p++) << 8;
  *quantum|=(unsigned int) (*p++);
  return(p);
}

static inline const unsigned char *ReadResourceShort(const unsigned char *p,
  unsigned short *quantum)
{
  *quantum=(unsigned short) (*p++) << 8;
  *quantum|=(unsigned short) (*p++);
  return(p);
}

static inline void WriteResourceLong(unsigned char *p,
  const unsigned int quantum)
{
  unsigned char
    buffer[4];

  buffer[0]=(unsigned char) (quantum >> 24);
  buffer[1]=(unsigned char) (quantum >> 16);
  buffer[2]=(unsigned char) (quantum >> 8);
  buffer[3]=(unsigned char) quantum;
  (void) memcpy(p,buffer,4);
}

static inline MagickBooleanType IsInvalid8BimCount(const ssize_t count,
  const unsigned char *p,const unsigned char *datum,const size_t length)
{
  return(((count < 0) || (p > (datum+length-count)) ||
    (count > (ssize_t) length)) ? MagickTrue : MagickFalse);
}

static void SpliceProfileInto8Bim(Image *image,const StringInfo *profile,
  const ResourceSpliceSpan *span)
{
  const unsigned char
    *const datum = span->datum;

  const size_t
    length = span->length;

  const unsigned char
    *const p = span->p,
    *const q = span->q;

  const ssize_t
    count = span->count;

  size_t
    extent,
    offset;

  ssize_t
    extract_extent;

  StringInfo
    *extract_profile;

  extract_extent=0;
  extent=(size_t) ((datum+length)-(p+count));
  if (profile == (StringInfo *) NULL)
    {
      offset=(size_t) (q-datum);
      extract_profile=AcquireStringInfo(offset+extent);
      (void) memcpy(extract_profile->datum,datum,offset);
    }
  else
    {
      offset=(size_t) (p-datum);
      extract_extent=(ssize_t) profile->length;
      if ((extract_extent & 0x01) != 0)
        extract_extent++;
      extract_profile=AcquireStringInfo(offset+(size_t) extract_extent+
        extent);
      (void) memcpy(extract_profile->datum,datum,offset-4);
      WriteResourceLong(extract_profile->datum+offset-4,(unsigned int)
        profile->length);
      (void) memcpy(extract_profile->datum+offset,
        profile->datum,profile->length);
    }
  (void) memcpy(extract_profile->datum+offset+extract_extent,
    p+count,extent);
  (void) AddValueToSplayTree((SplayTreeInfo *) image->profiles,
    ConstantString("8bim"),CloneStringInfo(extract_profile));
  extract_profile=DestroyStringInfo(extract_profile);
}

typedef struct _ResourceHeaderTargets
{
  const unsigned char
    **q,
    **p;

  unsigned short
    *id;

  ssize_t
    *count;
} ResourceHeaderTargets;

static MagickBooleanType Read8BimResourceHeader(const unsigned char *datum,
  const size_t length,const ResourceHeaderTargets *targets)
{
  const unsigned char
    **const q = targets->q,
    **const p = targets->p;

  unsigned short
    *const id = targets->id;

  ssize_t
    *const count = targets->count;

  unsigned char
    length_byte;

  unsigned int
    value;

  (*q)=(*p);
  if (LocaleNCompare((char *) (*p),"8BIM",4) != 0)
    return(MagickFalse);
  (*p)+=(ptrdiff_t) 4;
  (*p)=ReadResourceShort((*p),id);
  (*p)=ReadResourceByte((*p),&length_byte);
  (*p)+=(ptrdiff_t) length_byte;
  if (((length_byte+1) & 0x01) != 0)
    (*p)++;
  if ((*p) > (datum+length-4))
    return(MagickFalse);
  (*p)=ReadResourceLong((*p),&value);
  (*count)=(ssize_t) value;
  if (((*count) & 0x01) != 0)
    (*count)++;
  return(MagickTrue);
}

static MagickBooleanType Get8BimProfileId(const char *name,
  unsigned short *profile_id)
{
  if (LocaleCompare(name,"icc") == 0)
    (*profile_id)=0x040f;
  else
    if (LocaleCompare(name,"iptc") == 0)
      (*profile_id)=0x0404;
    else
      if (LocaleCompare(name,"xmp") == 0)
        (*profile_id)=0x0424;
      else
        return(MagickFalse);
  return(MagickTrue);
}

static void WriteTo8BimProfile(Image *image,const char *name,
  const StringInfo *profile)
{
  const unsigned char
    *datum,
    *q;

  const unsigned char
    *p;

  size_t
    length;

  StringInfo
    *profile_8bim;

  ssize_t
    count;

  unsigned short
    id,
    profile_id;

  const ResourceHeaderTargets
    targets = { &q, &p, &id, &count };

  if (Get8BimProfileId(name,&profile_id) == MagickFalse)
    return;
  profile_8bim=(StringInfo *) GetValueFromSplayTree((SplayTreeInfo *)
    image->profiles,"8bim");
  if (profile_8bim == (StringInfo *) NULL)
    return;
  datum=GetStringInfoDatum(profile_8bim);
  length=GetStringInfoLength(profile_8bim);
  for (p=datum; p < (datum+length-16); )
  {
    if (Read8BimResourceHeader(datum,length,&targets) == MagickFalse)
      break;
    if (IsInvalid8BimCount(count,p,datum,length) != MagickFalse)
      break;
    if (id != profile_id)
      p+=(ptrdiff_t) count;
    else
      {
        const ResourceSpliceSpan
          span = { datum, length, p, q, count };

        SpliceProfileInto8Bim(image,profile,&span);
        break;
      }
  }
}

#include "MagickCore/profile-8bim-private.h"

static inline MagickBooleanType IsExifProfileName(const char *name,
  const StringInfo *profile)
{
  return((((LocaleCompare(name, "exif") == 0) ||
    (LocaleCompare(name, "app1") == 0)) &&
    (GetStringInfoLength(profile) > 2)) ? MagickTrue : MagickFalse);
}

static void TrimXMPPacket(StringInfo *profile)
{
  unsigned char
    *p;

  size_t
    length;

  /*
    Remove garbage after xpacket end.
  */
  p=GetStringInfoDatum(profile);
  p=(unsigned char *) strstr((const char *) p,"<?xpacket end=\"w\"?>");
  if (p != (unsigned char *) NULL)
    {
      p+=(ptrdiff_t) 19;
      length=(size_t) (p-GetStringInfoDatum(profile));
      if (length != GetStringInfoLength(profile))
        {
          *p='\0';
          SetStringInfoLength(profile,length);
        }
    }
}

static void PatchCorruptProfile(const char *name,StringInfo *profile)
{
  unsigned char
    *p;

  /*
    Detect corrupt profiles and if discovered, repair.
  */
  if (LocaleCompare(name,"xmp") == 0)
    {
      TrimXMPPacket(profile);
      return;
    }
  if (IsExifProfileName(name,profile) != MagickFalse)
    {
      /*
        Check if profile starts with byte order marker instead of Exif.
      */
      p=GetStringInfoDatum(profile);
      if ((LocaleNCompare((const char *) p,"MM",2) == 0) ||
          (LocaleNCompare((const char *) p,"II",2) == 0))
        {
          const unsigned char
            profile_start[] = "Exif\0\0";

          StringInfo
            *exif_profile;

          exif_profile=AcquireStringInfo(6);
          if (exif_profile != (StringInfo *) NULL)
            {
              SetStringInfoDatum(exif_profile,profile_start);
              ConcatenateStringInfo(exif_profile,profile);
              SetStringInfoLength(profile,GetStringInfoLength(exif_profile));
              SetStringInfo(profile,exif_profile);
              exif_profile=DestroyStringInfo(exif_profile);
            }
        }
    }
}

static MagickBooleanType ValidateXMPProfile(Image *image,
  const StringInfo *profile,ExceptionInfo *exception)
{
#if defined(MAGICKCORE_XML_DELEGATE)
  xmlDocPtr
    document;

  /*
    Validate XMP profile.
  */
  const char *artifact=GetImageArtifact(image,"xmp:validate");
  if (IsStringTrue(artifact) == MagickFalse)
    return(MagickTrue);
  document=xmlReadMemory((const char *) GetStringInfoDatum(profile),(int)
    GetStringInfoLength(profile),"xmp.xml",NULL,XML_PARSE_NOERROR |
    XML_PARSE_NOWARNING);
  if (document == (xmlDocPtr) NULL)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),ImageWarning,
        "CorruptImageProfile","`%s' (XMP)",image->filename);
      return(MagickFalse);
    }
  xmlFreeDoc(document);
  return(MagickTrue);
#else
  (void) profile;
  (void) ThrowMagickException(exception,GetMagickModule(),
    MissingDelegateWarning,"DelegateLibrarySupportNotBuiltIn","`%s' (XML)",
    image->filename);
  return(MagickFalse);
#endif
}

static inline MagickBooleanType IsInvalidXMPProfile(Image *image,
  const char *name,const StringInfo *profile,ExceptionInfo *exception)
{
  return(((LocaleCompare(name,"xmp") == 0) &&
    (ValidateXMPProfile(image,profile,exception) == MagickFalse)) ?
    MagickTrue : MagickFalse);
}

static inline MagickBooleanType IsExifInApp1(const size_t length,
  const char *key,const StringInfo *profile)
{
  return(((length > 4) && (LocaleCompare(key,"app1") == 0) &&
    (LocaleNCompare((const char *) GetStringInfoDatum(profile),"exif",4) ==
    0)) ? MagickTrue : MagickFalse);
}

static MagickBooleanType DiscardOversizedProfile(StringInfo *profile,
  const size_t length,ExceptionInfo *exception)
{
  if (length != 0)
    (void) ThrowMagickException(exception,GetMagickModule(),
      ResourceLimitWarning,"ProfileSizeExceedsLimit","`%llu'",
      (unsigned long long) length);
  profile=DestroyStringInfo(profile);
  return(MagickTrue);
}

typedef struct _StoredProfileInfo
{
  Image
    *image;

  StringInfo
    *profile;

  MagickBooleanType
    recursive;

  ExceptionInfo
    *exception;
} StoredProfileInfo;

static void SyncStoredProfile(const StoredProfileInfo *stored,
  const char *key)
{
  Image
    *const image = stored->image;

  StringInfo
    *const profile = stored->profile;

  const MagickBooleanType
    recursive = stored->recursive;

  ExceptionInfo
    *const exception = stored->exception;

  if (LocaleCompare(key,"8bim") == 0)
    GetProfilesFromResourceBlock(image,profile,exception);
  else
    if (recursive == MagickFalse)
      WriteTo8BimProfile(image,key,profile);
}

static MagickBooleanType SetImageProfileInternal(const ProfileTarget *target,
  const char *name,StringInfo *profile,const MagickBooleanType recursive)
{
  Image
    *const image = target->image;

  ExceptionInfo
    *const exception = target->exception;

  char
    key[MagickPathExtent];

  MagickBooleanType
    status;

  size_t
    length;

  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  assert(profile != (StringInfo *) NULL);
  assert(name != (const char *) NULL);
  if (IsEventLogging() != MagickFalse)
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"%s",image->filename);
  length=GetStringInfoLength(profile);
  if ((length == 0) || (length > GetMaxProfileSize()))
    return(DiscardOversizedProfile(profile,length,exception));
  PatchCorruptProfile(name,profile);
  if (IsInvalidXMPProfile(image,name,profile,exception) != MagickFalse)
    {
      profile=DestroyStringInfo(profile);
      return(MagickTrue);
    }
  if (image->profiles == (SplayTreeInfo *) NULL)
    image->profiles=NewSplayTree(CompareSplayTreeString,RelinquishMagickMemory,
      DestroyProfile);
  (void) CopyMagickString(key,name,MagickPathExtent);
  /*
   * When an app1 profile starts with an exif header then store it as an exif
   * profile instead. The PatchCorruptProfile method already ensures that the
   * profile starts with exif instead of MM or II.
   */
  if (IsExifInApp1(length,key,profile) != MagickFalse)
    (void) CopyMagickString(key,"exif",MagickPathExtent);
  else
    LocaleLower(key);
  status=AddValueToSplayTree((SplayTreeInfo *) image->profiles,
    ConstantString(key),profile);
  if (status == MagickFalse)
    profile=DestroyStringInfo(profile);
  else
    {
      StoredProfileInfo
        stored;

      stored.image=image;
      stored.profile=profile;
      stored.recursive=recursive;
      stored.exception=exception;
      SyncStoredProfile(&stored,key);
    }
  return(status);
}

MagickExport StringInfo *AcquireProfileStringInfo(const char *name,
  const size_t length,ExceptionInfo *exception)
{
  StringInfo
    *profile = (StringInfo *) NULL;

  if (length > GetMaxProfileSize())
    (void) ThrowMagickException(exception,GetMagickModule(),
      ResourceLimitWarning,"ProfileSizeExceedsLimit","`%llu'",
      (unsigned long long) length);
  else
    {
      profile=AcquireStringInfo(length);
      SetStringInfoName(profile,name);
    }
  return(profile);
}

MagickExport StringInfo *BlobToProfileStringInfo(const char *name,
  const void *blob,const size_t length,ExceptionInfo *exception)
{
  StringInfo
    *profile;

  profile=AcquireProfileStringInfo(name,length,exception);
  if (profile != (const StringInfo *) NULL)
    (void) memcpy(profile->datum,blob,length);
  return(profile);
}

MagickExport MagickBooleanType SetImageProfile(Image *image,const char *name,
  const StringInfo *profile,ExceptionInfo *exception)
{
  const ProfileTarget
    target = { image, exception };

  StringInfo
    *clone_profile;

  if (profile == (const StringInfo *) NULL)
    return(MagickFalse);
  clone_profile=CloneStringInfo(profile);
  return(SetImageProfileInternal(&target,name,clone_profile,MagickFalse));
}

MagickExport MagickBooleanType SetImageProfilePrivate(Image *image,
  StringInfo *profile,ExceptionInfo *exception)
{
  const ProfileTarget
    target = { image, exception };

  if (profile == (const StringInfo *) NULL)
    return(MagickFalse);
  return(SetImageProfileInternal(&target,GetStringInfoName(profile),profile,
    MagickFalse));
}

