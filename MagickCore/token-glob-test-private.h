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

  MagickCore private glob pattern test methods.
*/
#ifndef MAGICKCORE_TOKEN_GLOB_TEST_PRIVATE_H
#define MAGICKCORE_TOKEN_GLOB_TEST_PRIVATE_H

static MagickBooleanType CheckGlobSubimagePath(
  const char *magick_restrict pattern)
{
  if ((strchr(pattern,'{') == NULL) &&
      (strchr(pattern,'*') == NULL) &&
      (strchr(pattern,'?') == NULL))
    {
      char
        path[MagickPathExtent]= { 0 };

      /*
        If no glob characters exist, ensure no subimage specifier.
      */
      GetPathComponent(pattern,SubimagePath,path);
      if (*path != '\0')
        return(MagickFalse);
    }
  return(MagickTrue);
}

static MagickBooleanType MatchGlobCharacter(const int ecode,const int pcode,
  const MagickBooleanType case_insensitive)
{
  int
    ec = ecode,
    pc = pcode;

  if (ecode == 0)
    return(MagickFalse);
  if (case_insensitive != MagickFalse)
    {
      pc=LocaleToLowercase(pc);
      ec=LocaleToLowercase(ec);
    }
  if (pc != ec)
    return(MagickFalse);
  return(MagickTrue);
}

#endif
