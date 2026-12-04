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

  MagickCore private methods of utility-path.c: the path component helpers of
  GetPathComponent, SelectPathHeadComponent to OpenPathComponent; included
  by that file only.
*/
#ifndef MAGICKCORE_UTILITY_PATH_PRIVATE_H
#define MAGICKCORE_UTILITY_PATH_PRIVATE_H

static void SelectPathHeadComponent(char *component,PathType type,char *p)
{
  switch (type)
  {
    case RootPath:
    {
      if (*component != '\0')
        {
          RemoveRootExtension(component);
          break;
        }
      magick_fallthrough;
    }
    case HeadPath:
    {
      *p='\0';
      break;
    }
    case TailPath:
    {
      CopyBasenameTail(component,p);
      break;
    }
    default:
      break;
  }
}

static void SelectPathTailComponent(const char *path,PathType type,
  char *component,char *p)
{
  switch (type)
  {
    case BasePath:
    {
      CopyBasenameTail(component,p);
      RemoveBaseExtension(component);
      break;
    }
    case BasePathSansCompressExtension:
    {
      GetBasePathSansCompressExtension(path,component);
      break;
    }
    case ExtensionPath:
    {
      GetExtensionComponent(component,p);
      break;
    }
    default:
    {
      SelectPathHeadComponent(component,type,p);
      break;
    }
  }
}

static void CopyMagickComponent(const char *path,char *component,
  const size_t magick_length)
{
  if (magick_length != 0)
    (void) CopyMagickString(component,path,magick_length);
  else
    *component='\0';
}

static inline MagickBooleanType IsSubimageComponent(const size_t magick_length,
  const size_t subimage_offset,const size_t subimage_length)
{
  return((MagickBooleanType) ((subimage_length != 0) &&
    (magick_length < subimage_offset)));
}

static void LogPathComponent(const char *path)
{
  if (IsEventLogging() != MagickFalse)
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"%s",path);
}

static MagickBooleanType OpenPathComponent(const char *path,char *component)
{
  assert(path != (const char *) NULL);
  assert(component != (char *) NULL);
  LogPathComponent(path);
  if (*path == '\0')
    {
      *component='\0';
      return(MagickFalse);
    }
  return(MagickTrue);
}

#endif
