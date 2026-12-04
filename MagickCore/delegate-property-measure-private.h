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

  MagickCore private delegate property letter methods: quality, measure,
  counter and page properties.
*/
#ifndef MAGICKCORE_DELEGATE_PROPERTY_MEASURE_PRIVATE_H
#define MAGICKCORE_DELEGATE_PROPERTY_MEASURE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static const char *GetQualityProperty(Image *image,
  const PropertyLetterInfo *property_letter,ExceptionInfo *exception)
{
  const char
    letter = property_letter->letter;

  char
    *const value = property_letter->value;

  switch (letter)
  {
    case '~': /* BPG image compression quality */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",(double)
        (100-(image->quality == 0 ? 42 : image->quality))/2);
      return(value);
    }
    case 'Q': /* image compression quality */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",(double)
        (image->quality == 0 ? 92 : image->quality));
      return(value);
    }
    default:
      return(GetMnemonicProperty(image,property_letter,exception));
  }
}

static double GetResolutionValue(const double resolution,
  const ResolutionType units)
{
  return(fabs(resolution) > MagickEpsilon ? resolution :
    units == PixelsPerCentimeterResolution ? DefaultResolution/2.54 :
    DefaultResolution);
}

static const char *GetMeasureProperty(Image *image,
  const PropertyLetterInfo *property_letter,ExceptionInfo *exception)
{
  const char
    letter = property_letter->letter;

  char
    *const value = property_letter->value;

  switch (letter)
  {
    case 'b':  /* image size read in - in bytes */
    {
      (void) FormatMagickSize(image->extent,MagickFalse,"B",MagickPathExtent,
        value);
      if (image->extent == 0)
        (void) FormatMagickSize(GetBlobSize(image),MagickFalse,"B",
          MagickPathExtent,value);
      return(value);
    }
    case 'x': /* Image horizontal resolution (with units) */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",
        GetResolutionValue(image->resolution.x,image->units));
      return(value);
    }
    case 'y': /* Image vertical resolution (with units) */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",
        GetResolutionValue(image->resolution.y,image->units));
      return(value);
    }
    default:
      return(GetQualityProperty(image,property_letter,exception));
  }
}

static const char *GetCounterProperty(Image *image,
  const PropertyLetterInfo *property_letter,ExceptionInfo *exception)
{
  const char
    letter = property_letter->letter;

  char
    *const value = property_letter->value;

  switch (letter)
  {
    case 'p': /* Image index in current image list */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",(double)
        GetImageIndexInList(image));
      return(value);
    }
    case 'q': /* Quantum depth of image in memory */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",(double)
        MAGICKCORE_QUANTUM_DEPTH);
      return(value);
    }
    case 's': /* Image scene number */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",(double)
        image->scene);
      return(value);
    }
    case 'z': /* Image depth as read in */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",
        (double) image->depth);
      return(value);
    }
    case 'I': /* image iterations for animations */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",(double)
        image->iterations);
      return(value);
    }
    case 'T': /* image time delay for animations */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",(double)
        image->delay);
      return(value);
    }
    default:
      return(GetMeasureProperty(image,property_letter,exception));
  }
}

static const char *GetPageProperty(Image *image,
  const PropertyLetterInfo *property_letter,ExceptionInfo *exception)
{
  const char
    letter = property_letter->letter;

  char
    *const value = property_letter->value;

  switch (letter)
  {
    case 'H': /* layer canvas height */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",
        (double) image->page.height);
      return(value);
    }
    case 'W': /* layer canvas width */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%.17g",(double)
        image->page.width);
      return(value);
    }
    case 'X': /* layer canvas X offset */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%+.20g",(double)
        image->page.x);
      return(value);
    }
    case 'Y': /* layer canvas Y offset */
    {
      (void) FormatLocaleString(value,MagickPathExtent,"%+.20g",(double)
        image->page.y);
      return(value);
    }
    default:
      return(GetCounterProperty(image,property_letter,exception));
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
