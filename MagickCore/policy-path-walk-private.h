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

  MagickCore private path policy walk methods.
*/
#ifndef MAGICKCORE_POLICY_PATH_WALK_PRIVATE_H
#define MAGICKCORE_POLICY_PATH_WALK_PRIVATE_H

static void SkipPolicyPathSeparator(const char **p)
{
  if (IsPolicyPathSeparator(*(*p)) != MagickFalse)
    (*p)++;
}

static void CopyPolicyPathComponent(char *component,const size_t extent,
  const char **p,ssize_t *i)
{
  while ((IsPolicyPathComponentCharacter(*(*p)) != MagickFalse) &&
         (((*i)+1) < (ssize_t) extent))
    component[(*i)++]=(*(*p)++);
  component[(*i)]='\0';
}

static MagickBooleanType ReservePolicyPathComponent(char *partial,
  const size_t extent,ssize_t *offset,const ssize_t i)
{
  if (AppendPolicyPathSeparator(partial,extent,offset) == MagickFalse)
    return(MagickFalse);
  /*
    Append component.
  */
  if (((*offset)+i) >= (ssize_t) extent)
    return(MagickFalse);
  return(MagickTrue);
}

#endif
