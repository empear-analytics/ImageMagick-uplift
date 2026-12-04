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

  MagickCore private path policy component methods.
*/
#ifndef MAGICKCORE_POLICY_PATH_COMPONENT_PRIVATE_H
#define MAGICKCORE_POLICY_PATH_COMPONENT_PRIVATE_H

static inline MagickBooleanType IsPolicyPathComponentCharacter(const char c)
{
  return((MagickBooleanType) ((c != '\0') &&
    (IsPolicyPathSeparator(c) == MagickFalse)));
}

static MagickBooleanType AppendPolicyPathRoot(char *partial,
  const size_t extent,ssize_t *offset,const char **p)
{
  if (IsPolicyPathSeparator(*(*p)) != MagickFalse)
    {
      /*
        Path starts with a directory separator, include it.
      */
      if (((*offset)+1) >= (ssize_t) extent)
        return(MagickFalse);
      partial[(*offset)++]=(*DirectorySeparator);
      (*p)++;
      partial[(*offset)]='\0';
    }
  return(MagickTrue);
}

static MagickBooleanType AppendPolicyPathSeparator(char *partial,
  const size_t extent,ssize_t *offset)
{
  if (((*offset) > 0) && (partial[(*offset)-1] != *DirectorySeparator))
    {
      /*
        Append separator if needed.
      */
      if (((*offset)+1) >= (ssize_t) extent)
        return MagickFalse;
      partial[(*offset)++]=(*DirectorySeparator);
      partial[(*offset)]='\0';
    }
  return(MagickTrue);
}

#endif
