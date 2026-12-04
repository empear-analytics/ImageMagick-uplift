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

  MagickCore private methods of utility-path.c: the format prefix test and the
  extension helpers of GetPathComponent, IsImageFormatPrefix to
  GetExtensionComponent; included by utility-path.c only.
*/
#ifndef MAGICKCORE_UTILITY_PATH_EXTENSION_PRIVATE_H
#define MAGICKCORE_UTILITY_PATH_EXTENSION_PRIVATE_H

static inline MagickBooleanType IsImageFormatPrefix(const char *component,
  const char *p)
{
  return((MagickBooleanType) ((p != component) && (*p == ':') &&
    (IsPathDirectory(component) < 0) &&
    (IsPathAccessible(component) == MagickFalse)));
}

static inline MagickBooleanType IsCompressionExtension(const char *extension)
{
  return((MagickBooleanType) ((LocaleCompare(extension,"bz2") == 0) ||
    (LocaleCompare(extension,"gz") == 0) ||
    (LocaleCompare(extension,"svgz") == 0) ||
    (LocaleCompare(extension,"wmz") == 0) ||
    (LocaleCompare(extension,"Z") == 0)));
}

static void RemoveRootExtension(char *component)
{
  char
    *p;

  for (p=component+(strlen(component)-1); p > component; p--)
  {
    if (IsBasenameSeparator(*p) != MagickFalse)
      break;
    if (*p == '.')
      break;
  }
  if (*p == '.')
    *p='\0';
}

static void RemoveBaseExtension(char *component)
{
  char
    *p;

  if (*component != '\0')
    for (p=component+(strlen(component)-1); p > component; p--)
      if (*p == '.')
        {
          *p='\0';
          break;
        }
}

static void CopyBasenameTail(char *component,const char *p)
{
  if (IsBasenameSeparator(*p) != MagickFalse)
    (void) CopyMagickString(component,p+1,MagickPathExtent);
}

static void GetExtensionComponent(char *component,char *p)
{
  CopyBasenameTail(component,p);
  if (*component != '\0')
    for (p=component+strlen(component)-1; p > component; p--)
      if (*p == '.')
        break;
  *component='\0';
  if (*p == '.')
    (void) CopyMagickString(component,p+1,MagickPathExtent);
}

#endif
