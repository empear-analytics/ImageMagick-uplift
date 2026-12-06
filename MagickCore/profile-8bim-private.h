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

  MagickCore private methods of profile.c: the 8BIM resource-block readers,
  from IsInvalidResourceCount to GetProfilesFromResourceBlock; included by
  that file only.
*/
#ifndef MAGICKCORE_PROFILE_8BIM_PRIVATE_H
#define MAGICKCORE_PROFILE_8BIM_PRIVATE_H

static inline MagickBooleanType IsInvalidResourceCount(const unsigned char *p,
  const unsigned char *datum,const size_t length,const ssize_t count)
{
  return(((p > (datum+length-count)) || (count > (ssize_t) length) ||
    (count <= 0)) ? MagickTrue : MagickFalse);
}

static const unsigned char *ReadResolutionResource(Image *image,
  const unsigned char *p)
{
  unsigned int
    resolution;

  unsigned short
    units;

  p=ReadResourceLong(p,&resolution);
  image->resolution.x=((double) resolution)/65536.0;
  p=ReadResourceShort(p,&units)+2;
  p=ReadResourceLong(p,&resolution)+4;
  image->resolution.y=((double) resolution)/65536.0;
  /*
    Values are always stored as pixels per inch.
  */
  if ((ResolutionType) units != PixelsPerCentimeterResolution)
    image->units=PixelsPerInchResolution;
  else
    {
      image->units=PixelsPerCentimeterResolution;
      image->resolution.x/=2.54;
      image->resolution.y/=2.54;
    }
  return(p);
}

typedef struct _ResourceBlockEntry
{
  Image
    *image;

  ssize_t
    count;

  unsigned short
    id;

  ExceptionInfo
    *exception;
} ResourceBlockEntry;

static void SetResourceBlockProfile(const ResourceBlockEntry *entry,
  const unsigned char **p)
{
  Image
    *const image = entry->image;

  const ssize_t
    count = entry->count;

  const unsigned short
    id = entry->id;

  ExceptionInfo
    *const exception = entry->exception;

  const ProfileTarget
    target = { image, exception };

  switch (id)
  {
    case 0x0404:
    {
      /*
        IPTC profile.
      */
      SetProfileFromResource(&target,"iptc",(*p),count);
      (*p)+=(ptrdiff_t) count;
      break;
    }
    case 0x040c:
    {
      /*
        Thumbnail.
      */
      (*p)+=(ptrdiff_t) count;
      break;
    }
    case 0x040f:
    {
      /*
        ICC Profile.
      */
      SetProfileFromResource(&target,"icc",(*p),count);
      (*p)+=(ptrdiff_t) count;
      break;
    }
    case 0x0422:
    {
      /*
        EXIF Profile.
      */
      SetProfileFromResource(&target,"exif",(*p),count);
      (*p)+=(ptrdiff_t) count;
      break;
    }
    case 0x0424:
    {
      /*
        XMP Profile.
      */
      SetProfileFromResource(&target,"xmp",(*p),count);
      (*p)+=(ptrdiff_t) count;
      break;
    }
    default:
    {
      (*p)+=(ptrdiff_t) count;
      break;
    }
  }
}

static const unsigned char *ReadResolutionResourceBlock(Image *image,
  const ssize_t count,const unsigned char *p)
{
  /*
    Resolution.
  */
  if (count < 16)
    return(p);
  p=ReadResolutionResource(image,p);
  return(p);
}

static const unsigned char *SkipResourcePadding(const ssize_t count,
  const unsigned char *p)
{
  if ((count & 0x01) != 0)
    p++;
  return(p);
}

static void GetProfilesFromResourceBlock(Image *image,
  const StringInfo *resource_block,ExceptionInfo *exception)
{
  const unsigned char
    *datum;

  const unsigned char
    *p;

  size_t
    length;

  ssize_t
    count;

  unsigned char
    length_byte;

  unsigned int
    value;

  unsigned short
    id;

  datum=GetStringInfoDatum(resource_block);
  length=GetStringInfoLength(resource_block);
  for (p=datum; p < (datum+length-16); )
  {
    if (LocaleNCompare((char *) p,"8BIM",4) != 0)
      break;
    p+=(ptrdiff_t) 4;
    p=ReadResourceShort(p,&id);
    p=ReadResourceByte(p,&length_byte);
    p+=(ptrdiff_t) length_byte;
    if (((length_byte+1) & 0x01) != 0)
      p++;
    if (p > (datum+length-4))
      break;
    p=ReadResourceLong(p,&value);
    count=(ssize_t) value;
    if (IsInvalidResourceCount(p,datum,length,count) != MagickFalse)
      break;
    switch (id)
    {
      case 0x03ed:
      {
        p=ReadResolutionResourceBlock(image,count,p);
        break;
      }
      default:
      {
        ResourceBlockEntry
          entry;

        entry.image=image;
        entry.count=count;
        entry.id=id;
        entry.exception=exception;
        SetResourceBlockProfile(&entry,&p);
        break;
      }
    }
    p=SkipResourcePadding(count,p);
  }
}

#endif
