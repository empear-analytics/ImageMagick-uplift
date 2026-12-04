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

  MagickCore private delegate property letter methods: letter classes, list
  and mnemonic properties.
*/
#ifndef MAGICKCORE_DELEGATE_PROPERTY_MNEMONIC_PRIVATE_H
#define MAGICKCORE_DELEGATE_PROPERTY_MNEMONIC_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline MagickBooleanType IsImageInfoLetter(const char letter)
{
  return((MagickBooleanType) ((letter != '\0') && (strchr("aouS",letter)
    != (char *) NULL)));
}

static inline MagickBooleanType IsImageLetter(const char letter)
{
  return((MagickBooleanType) ((letter != '\0') &&
    (strchr("bdefghimpqrstwxyzACDFGHIMOPQTUWXY~@#",letter) != (char *) NULL)));
}

typedef struct _PropertyLetterInfo
{
  const char
    letter;

  char
    *value;
} PropertyLetterInfo;

static const char *GetListProperty(const Image *image,
  const PropertyLetterInfo *property_letter)
{
  const char
    letter = property_letter->letter;

  char
    *const value = property_letter->value;

  switch (letter)
  {
    case 'n': /* Number of images in the list.  */
    {
      if (image != (Image *) NULL)
        (void) FormatLocaleString(value,MagickPathExtent,"%.17g",(double)
          GetImageListLength(image));
      return(value);
    }
    case '%': /* percent escaped */
      return("%");
    default:
      return(value);
  }
}

static void FormatClassColorspaceAlpha(const Image *image,char *value)
{
  ColorspaceType
    colorspace;

  colorspace=image->colorspace;
  (void) FormatLocaleString(value,MagickPathExtent,"%s %s %s",
    CommandOptionToMnemonic(MagickClassOptions,(ssize_t)
    image->storage_class),CommandOptionToMnemonic(MagickColorspaceOptions,
    (ssize_t) colorspace),image->alpha_trait != UndefinedPixelTrait ?
    "Alpha" : "");
}

static const char *GetMnemonicProperty(Image *image,
  const PropertyLetterInfo *property_letter,ExceptionInfo *exception)
{
  const char
    letter = property_letter->letter;

  char
    *const value = property_letter->value;

  switch (letter)
  {
    case 'r': /* Image storage class, colorspace, and alpha enabled.  */
    {
      FormatClassColorspaceAlpha(image,value);
      return(value);
    }
    case 'A': /* Image alpha channel  */
      return(CommandOptionToMnemonic(MagickPixelTraitOptions,(ssize_t)
        image->alpha_trait));
    case 'C': /* Image compression method.  */
      return(CommandOptionToMnemonic(MagickCompressOptions,
        (ssize_t) image->compression));
    case 'D': /* Image dispose method.  */
      return(CommandOptionToMnemonic(MagickDisposeOptions,
        (ssize_t) image->dispose));
    case 'U': /* Image resolution units. */
      return(CommandOptionToMnemonic(MagickResolutionOptions,
        (ssize_t) image->units));
    case '#':
    {
      /*
        Image signature.
      */
      (void) SignatureImage(image,exception);
      return(GetImageProperty(image,"signature",exception));
    }
    default:
      return(GetListProperty(image,property_letter));
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
