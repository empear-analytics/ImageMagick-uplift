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

static const char *GetSizeProperty(Image *image,
  const PropertyLetterInfo *property_letter,ExceptionInfo *exception)
{
  const char
    letter = property_letter->letter;

  char
    *const value = property_letter->value;

  switch (letter)
  {
    case 'h': /* Image height (current) */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",(double)
        (image->rows != 0 ? image->rows : image->magick_rows));
      return(value);
    }
    case 'w': /* Image width (current) */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",(double)
        (image->columns != 0 ? image->columns : image->magick_columns));
      return(value);
    }
    case 'G': /* Image size as geometry = "%wx%h" */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17gx%.17g",
        (double) image->magick_columns,(double) image->magick_rows);
      return(value);
    }
    case 'P': /* layer canvas page size = "%Wx%H" */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17gx%.17g",
        (double) image->page.width,(double) image->page.height);
      return(value);
    }
    default:
      return(GetPageProperty(image,property_letter,exception));
  }
}

static const char *GetGeometryProperty(Image *image,
  const PropertyLetterInfo *property_letter,ExceptionInfo *exception)
{
  const char
    letter = property_letter->letter;

  char
    *const value = property_letter->value;

  switch (letter)
  {
    case 'g': /* Image geometry, canvas and offset  %Wx%H+%X+%Y */
    {
      (void) FormatLocaleString(value,MagickPathExtent,
        "%.17gx%.17g%+.20g%+.20g",(double) image->page.width,(double)
        image->page.height,(double) image->page.x,(double) image->page.y);
      return(value);
    }
    case 'O': /* layer canvas offset with sign = "+%X+%Y" */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%+ld%+ld",(long)
        image->page.x,(long) image->page.y);
      return(value);
    }
    case '@': /* Trim bounding box, without actually trimming! */
    {
      RectangleInfo
        page;

      page=GetImageBoundingBox(image,exception);
      (void) FormatLocaleString(value,MagickPathExtent,
        "%.17gx%.17g%+.20g%+.20g",(double) page.width,(double) page.height,
        (double) page.x,(double) page.y);
      return(value);
    }
    default:
      return(GetSizeProperty(image,property_letter,exception));
  }
}

static const char *GetNameProperty(Image *image,
  const PropertyLetterInfo *property_letter,ExceptionInfo *exception)
{
  const char
    letter = property_letter->letter;

  char
    *const value = property_letter->value;

  switch (letter)
  {
    case 'i': /* Filename last used for an image (read or write) */
      return(image->filename);
    case 'm': /* Image format (file magick) */
      return(image->magick);
    case 'F':
    {
      /*
        Magick filename - filename given incl. coder & read mods.
      */
      (void) CopyMagickString(value,image->magick_filename,MagickPathExtent);
      return(value);
    }
    case 'M': /* Magick filename - filename given incl. coder & read mods */
      return(image->magick_filename);
    default:
      return(GetGeometryProperty(image,property_letter,exception));
  }
}

static const char *GetPathProperty(Image *image,
  const PropertyLetterInfo *property_letter,ExceptionInfo *exception)
{
  const char
    letter = property_letter->letter;

  char
    *const value = property_letter->value;

  switch (letter)
  {
    case 'd':  /* Directory component of filename */
    {
      GetPathComponent(image->magick_filename,HeadPath,value);
      return(value);
    }
    case 'e': /* Filename extension (suffix) of image file */
    {
      GetPathComponent(image->magick_filename,ExtensionPath,value);
      return(value);
    }
    case 'f': /* Filename without directory component */
    {
      GetPathComponent(image->magick_filename,TailPath,value);
      return(value);
    }
    case 't': /* Base filename without directory or extension */
    {
      GetPathComponent(image->magick_filename,BasePath,value);
      return(value);
    }
    default:
      return(GetNameProperty(image,property_letter,exception));
  }
}

static const char *GetImageInfoProperty(const ImageInfo *image_info,
  const PropertyLetterInfo *property_letter)
{
  const char
    letter = property_letter->letter;

  char
    *const value = property_letter->value;

  switch (letter)
  {
    case 'a': /* authentication passphrase */
      return(GetImageOption(image_info,"authenticate"));
    case 'o': /* Output Filename */
      return(image_info->filename);
    case 'u': /* Unique filename */
      return(image_info->unique);
    default:
    {
      /* Number of scenes in image list.  */
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",(double)
        (image_info->number_scenes == 0 ? 2147483647 :
         image_info->number_scenes));
      return(value);
    }
  }
}

static void OpenMagickPropertyLetter(const ImageInfo *image_info,
  const Image *image)
{
  if ((image != (Image *) NULL) && (IsEventLogging() != MagickFalse))
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"%s",image->filename);
  else
    if ((image_info != (ImageInfo *) NULL) && (IsEventLogging() != MagickFalse))
      (void) LogMagickEvent(TraceEvent,GetMagickModule(),"%s","no-images");
}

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
