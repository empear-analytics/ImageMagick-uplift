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

  MagickCore private delegate property letter and escape methods.
*/
#ifndef MAGICKCORE_DELEGATE_PROPERTY_PRIVATE_H
#define MAGICKCORE_DELEGATE_PROPERTY_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static char *GetMagickPropertyLetter(ImageInfo *image_info,Image *image,
  const char letter,ExceptionInfo *exception)
{
  char
    value[MagickPathExtent];

  const char
    *string;

  const PropertyLetterInfo
    property_letter = { letter, value };

  OpenMagickPropertyLetter(image_info,image);
  /*
    Get properties that are directly defined by images.
  */
  *value='\0';           /* formatted string */
  string=(const char *) value;
  if ((IsImageInfoLetter(letter) != MagickFalse) &&
      (image_info == (ImageInfo *) NULL))
    (void) ThrowMagickException(exception,GetMagickModule(),OptionWarning,
      "NoImageInfoForProperty","\"%%%c\"",letter);
  else
    if ((IsImageLetter(letter) != MagickFalse) && (image == (Image *) NULL))
      (void) ThrowMagickException(exception,GetMagickModule(),OptionWarning,
        "NoImageForProperty","\"%%%c\"",letter);
    else
      if (IsImageInfoLetter(letter) != MagickFalse)
        string=GetImageInfoProperty(image_info,&property_letter);
      else
        string=GetPathProperty(image,&property_letter,exception);
  return(SanitizeDelegateString(string));
}

static inline MagickBooleanType IsPropertyEnd(const char *p)
{
  return((MagickBooleanType) ((*p == '\0') || (*p == '\'') || (*p == '"')));
}

static void DecodeDelegateEscape(const char **p,char **q)
{
  switch (*(*p+1))
  {
    case '\0':
      return;
    case 'r':  /* convert to RETURN */
    {
      *(*q)++='\r';
      (*p)++;
      return;
    }
    case 'n':  /* convert to NEWLINE */
    {
      *(*q)++='\n';
      (*p)++;
      return;
    }
    case '\n':  /* EOL removal UNIX,MacOSX */
    {
      (*p)++;
      return;
    }
    case '\r':  /* EOL removal DOS,Windows */
    {
      (*p)++;
      if (**p == '\n') /* return-newline EOL */
        (*p)++;
      return;
    }
    default:
    {
      (*p)++;
      *(*q)++=(**p);
    }
  }
}

static void DecodeDelegateEntity(const char **p,char **q)
{
  if (LocaleNCompare("&lt;",*p,4) == 0)
    {
      *(*q)++='<';
      *p+=(ptrdiff_t) 3;
    }
  else
    if (LocaleNCompare("&gt;",*p,4) == 0)
      {
        *(*q)++='>';
        *p+=(ptrdiff_t) 3;
      }
    else
      if (LocaleNCompare("&amp;",*p,5) == 0)
        {
          *(*q)++='&';
          *p+=(ptrdiff_t) 4;
        }
      else
        *(*q)++=(**p);
}

#define ExtendInterpretText(string_length) \
{ \
  size_t length=(string_length); \
  if ((size_t) (q-interpret_text+(ssize_t) length+1) >= extent) \
    { \
      extent+=length; \
      interpret_text=(char *) ResizeQuantumMemory(interpret_text,extent+ \
        MagickPathExtent,sizeof(*interpret_text)); \
      if (interpret_text == (char *) NULL) \
        return((char *) NULL); \
      q=interpret_text+strlen(interpret_text); \
   } \
}

#define AppendKeyValue2Text(key,value)\
{ \
  size_t length=strlen(key)+strlen(value)+2; \
  if ((size_t) (q-interpret_text+length+1) >= extent) \
    { \
      extent+=length; \
      interpret_text=(char *) ResizeQuantumMemory(interpret_text,extent+ \
        MagickPathExtent,sizeof(*interpret_text)); \
      if (interpret_text == (char *) NULL) \
        return((char *) NULL); \
      q=interpret_text+strlen(interpret_text); \
     } \
   q+=(ptrdiff_t) FormatLocaleString(q,extent,"%s=%s\n",(key),(value)); \
}

#define AppendString2Text(string) \
{ \
  size_t length=strlen((string)); \
  if ((size_t) (q-interpret_text+(ssize_t) length+1) >= extent) \
    { \
      extent+=length; \
      interpret_text=(char *) ResizeQuantumMemory(interpret_text,extent+ \
        MagickPathExtent,sizeof(*interpret_text)); \
      if (interpret_text == (char *) NULL) \
        return((char *) NULL); \
      q=interpret_text+strlen(interpret_text); \
    } \
  (void) CopyMagickString(q,(string),extent); \
  q+=(ptrdiff_t) length; \
}

static MagickBooleanType DecodeDelegatePercent(const char **p,char **q,
  const MagickBooleanType number)
{
  /*
    Doubled percent - or percent at end of string - and a percent that follows
    a number are literal.
  */
  (*p)++; /* advance beyond the percent */
  if (IsPropertyEnd(*p) != MagickFalse)
    (*p)--;
  if (**p == '%')
    {
      *(*q)++='%';
      return(MagickTrue);
    }
  if (number != MagickFalse)
    {
      /*
        But only if not preceded by a number!
      */
      *(*q)++='%'; /* do NOT substitute the percent */
      (*p)--;      /* back up one */
      return(MagickTrue);
    }
  return(MagickFalse);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
