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

  MagickCore private glob character class methods.
*/
#ifndef MAGICKCORE_TOKEN_GLOB_CLASS_PRIVATE_H
#define MAGICKCORE_TOKEN_GLOB_CLASS_PRIVATE_H

static void ReadGlobRangeEnd(const char **next,int *ncode)
{
  *next+=GetUTFOctets(*next);
  *ncode=GetUTFCode(*next);
  if (*ncode == '\\')
    {
      *next+=GetUTFOctets(*next);
      *ncode=GetUTFCode(*next);
    }
}

typedef struct _GlobRangeInput
{
  const char
    **p;

  int
    code,
    ecode;

  MagickBooleanType
    *matched;
} GlobRangeInput;

static void MatchGlobRange(const GlobRangeInput *input,const char *next)
{
  const char
    **const p = input->p;

  const int
    code = input->code,
    ecode = input->ecode;

  MagickBooleanType
    *const matched = input->matched;

  int
    ncode;

  ReadGlobRangeEnd(&next,&ncode);
  if ((ecode >= code) && (ecode <= ncode))
    *matched=MagickTrue;
  (*p)=next+GetUTFOctets(next);
}

static void MatchCharacterClassItem(const char **p,const char *q,
  const int ecode,MagickBooleanType *matched)
{
  const char
    *next;

  int
    code = GetUTFCode((*p));

  size_t
    octets = GetUTFOctets((*p));

  if (code == '\\')
    {
      (*p)+=octets;
      code=GetUTFCode((*p));
      octets=GetUTFOctets((*p));
    }
  next=(*p)+octets;
  if ((next < q) && (GetUTFCode(next) == '-'))
    {
      GlobRangeInput
        input;

      input.p=p;
      input.code=code;
      input.ecode=ecode;
      input.matched=matched;
      MatchGlobRange(&input,next);
    }
  else
    {
      if (ecode == code)
        *matched=MagickTrue;
      (*p)+=octets;
    }
}

static MagickBooleanType MatchCharacterClass(const char *p,const char *q,
  const int ecode)
{
  MagickBooleanType
    matched = MagickFalse;

  while (p < q)
  {
    MatchCharacterClassItem(&p,q,ecode,&matched);
  }
  return(matched);
}

#endif
