/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%     CCCC   OOO   L       OOO   RRRR   SSSSS  PPPP    AAA    CCCC  EEEEE     %
%    C      O   O  L      O   O  R   R  SS     P   P  A   A  C      E         %
%    C      O   O  L      O   O  RRRR    SSS   PPPP   AAAAA  C      EEE       %
%    C      O   O  L      O   O  R R       SS  P      A   A  C      E         %
%     CCCC   OOO   LLLLL   OOO   R  R   SSSSS  P      A   A   CCCC  EEEEE     %
%                                                                             %
%                GGGG  EEEEE  N   N  EEEEE  RRRR   IIIII   CCCC               %
%               G      E      NN  N  E      R   R    I    C                   %
%               G  GG  EEE    N N N  EEE    RRRR     I    C                   %
%               G   G  E      N  NN  E      R R      I    C                   %
%                GGG   EEEEE  N   N  EEEEE  R  R   IIIII   CCCC               %
%                                                                             %
%                             RRRR    GGGG  BBBB                              %
%                             R   R  G      B   B                             %
%                             RRRR   G  GG  BBBB                              %
%                             R R    G   G  B   B                             %
%                             R  R    GGG   BBBB                              %
%                                                                             %
%                                                                             %
%               MagickCore Generic to RGB Colorspace Conversion               %
%                                                                             %
%                              Software Design                                %
%                                   Cristy                                    %
%                                 July 1992                                   %
%                                                                             %
%                                                                             %
%  Copyright @ 1999 ImageMagick Studio LLC, a non-profit organization         %
%  dedicated to making software imaging solutions freely available.           %
%                                                                             %
%  You may not use this file except in compliance with the License.  You may  %
%  obtain a copy of the License at                                            %
%                                                                             %
%    https://imagemagick.org/license/                                         %
%                                                                             %
%  Unless required by applicable law or agreed to in writing, software        %
%  distributed under the License is distributed on an "AS IS" BASIS,          %
%  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.   %
%  See the License for the specific language governing permissions and        %
%  limitations under the License.                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%
*/

/*
  Include declarations.
*/
#include "MagickCore/studio.h"
#include "MagickCore/artifact.h"
#include "MagickCore/attribute.h"
#include "MagickCore/property.h"
#include "MagickCore/cache.h"
#include "MagickCore/cache-private.h"
#include "MagickCore/cache-view.h"
#include "MagickCore/color.h"
#include "MagickCore/color-private.h"
#include "MagickCore/colorspace.h"
#include "MagickCore/colorspace-private.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/enhance.h"
#include "MagickCore/image.h"
#include "MagickCore/image-private.h"
#include "MagickCore/gem.h"
#include "MagickCore/gem-private.h"
#include "MagickCore/memory_.h"
#include "MagickCore/monitor.h"
#include "MagickCore/monitor-private.h"
#include "MagickCore/option.h"
#include "MagickCore/pixel-accessor.h"
#include "MagickCore/quantize.h"
#include "MagickCore/quantum.h"
#include "MagickCore/quantum-private.h"
#include "MagickCore/resource_.h"
#include "MagickCore/string_.h"
#include "MagickCore/string-private.h"
#include "MagickCore/utility.h"

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   C o n v e r t G e n e r i c T o R G B                                     %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  ConvertGenericToRGB() transforms a generic pixel (X, Y, Z) to a (red,
%  green, blue) triple.
%
%  The format of the ConvertGenericToRGBImage method is:
%
%      void ConvertHSLToRGB(const double hue,const double saturation,
%        const double lightness,const double white_luminance,
%        const double illuminant,double *red,double *green,double *blue)
%
%  A description of each parameter follows:
%
%    o X, Y, Z: A double value representing a component of a generic color
%      space.
%
%    o white_luminance: white luminance.
%
%    o illuminant: illuminant, typically D65.
%
%    o red, green, blue: A pointer to a pixel component of type Quantum.
%
*/
typedef struct _GenericToRGBInput
{
  ColorspaceType
    colorspace;

  double
    X,
    Y,
    Z,
    white_luminance;

  IlluminantType
    illuminant;

  double
    *R,
    *G,
    *B;
} GenericToRGBInput;

static void ConvertYDbDrThroughYUVToRGB(const GenericToRGBInput *input)
{
  const ColorspaceType
    colorspace = input->colorspace;

  const double
    X = input->X,
    Y = input->Y,
    Z = input->Z;

  double
    *const R = input->R,
    *const G = input->G,
    *const B = input->B;

  const ConversionsRGBTarget
    target = { R, G, B };

  switch (colorspace)
  {
    case YDbDrColorspace:
    {
      ConvertYDbDrToRGB(X,Y,Z,&target);
      break;
    }
    case YIQColorspace:
    {
      ConvertYIQToRGB(X,Y,Z,&target);
      break;
    }
    case YPbPrColorspace:
    {
      ConvertYPbPrToRGB(X,Y,Z,&target);
      break;
    }
    case YUVColorspace:
    {
      ConvertYUVToRGB(X,Y,Z,&target);
      break;
    }
    default:
    {
      *R=(double) QuantumRange*X;
      *G=(double) QuantumRange*Y;
      *B=(double) QuantumRange*Z;
      break;
    }
  }
}

static void ConvertOklabThroughYCbCrToRGB(const GenericToRGBInput *input)
{
  const ColorspaceType
    colorspace = input->colorspace;

  const double
    X = input->X,
    Y = input->Y,
    Z = input->Z;

  double
    *const R = input->R,
    *const G = input->G,
    *const B = input->B;

  const ConversionsRGBTarget
    target = { R, G, B };

  switch (colorspace)
  {
    case OklabColorspace:
    {
      const OklabRGBTarget
        rgb = { R, G, B };

      ConvertOklabToRGB(X,Y,Z,&rgb);
      break;
    }
    case OklchColorspace:
    {
      const OklabRGBTarget
        rgb = { R, G, B };

      ConvertOklchToRGB(X,Y,Z,&rgb);
      break;
    }
    case ProPhotoColorspace:
    {
      const CIEToRGBTarget
        rgb = { R, G, B };

      ConvertProPhotoToRGB(X,Y,Z,&rgb);
      break;
    }
    case xyYColorspace:
    {
      ConvertxyYToRGB(X,Y,Z,&target);
      break;
    }
    case XYZColorspace:
    {
      const IlluminantRGBTarget
        rgb = { R, G, B };

      ConvertXYZToRGB(X,Y,Z,&rgb);
      break;
    }
    case YCbCrColorspace:
    {
      ConvertYCbCrToRGB(X,Y,Z,&target);
      break;
    }
    default:
    {
      ConvertYDbDrThroughYUVToRGB(input);
      break;
    }
  }
}

static void ConvertLabThroughLuvToRGB(const GenericToRGBInput *input)
{
  const ColorspaceType
    colorspace = input->colorspace;

  const double
    X = input->X,
    Y = input->Y,
    Z = input->Z;

  const IlluminantType
    illuminant = input->illuminant;

  double
    *const R = input->R,
    *const G = input->G,
    *const B = input->B;

  switch (colorspace)
  {
    case LabColorspace:
    {
      const LabRGBTarget
        target = { illuminant, R, G, B };

      ConvertLabToRGB(X,Y,Z,&target);
      break;
    }
    case LCHColorspace:
    case LCHabColorspace:
    {
      const LabRGBTarget
        target = { illuminant, R, G, B };

      ConvertLCHabToRGB(X,Y,Z,&target);
      break;
    }
    case LCHuvColorspace:
    {
      const LabRGBTarget
        target = { illuminant, R, G, B };

      ConvertLCHuvToRGB(X,Y,Z,&target);
      break;
    }
    case LMSColorspace:
    {
      const IlluminantRGBTarget
        rgb = { R, G, B };

      ConvertLMSToRGB(X,Y,Z,&rgb);
      break;
    }
    case LuvColorspace:
    {
      const CIELuvInput
        luv = { X, Y, Z };

      const CIEToRGBTarget
        rgb = { R, G, B };

      ConvertLuvToRGB(&luv,illuminant,&rgb);
      break;
    }
    default:
    {
      ConvertOklabThroughYCbCrToRGB(input);
      break;
    }
  }
}

static void ConvertHSBThroughJzazbzToRGB(const GenericToRGBInput *input)
{
  const ColorspaceType
    colorspace = input->colorspace;

  const double
    X = input->X,
    Y = input->Y,
    Z = input->Z,
    white_luminance = input->white_luminance;

  double
    *const R = input->R,
    *const G = input->G,
    *const B = input->B;

  const XYZToRGBTarget
    rgb_target = { R, G, B };

  switch (colorspace)
  {
    case HSBColorspace:
    {
      ConvertHSBToRGB(X,Y,Z,&rgb_target);
      break;
    }
    case HSIColorspace:
    {
      ConvertHSIToRGB(X,Y,Z,&rgb_target);
      break;
    }
    case HSLColorspace:
    {
      ConvertHSLToRGB(X,Y,Z,R,G,B);
      break;
    }
    case HSVColorspace:
    {
      ConvertHSVToRGB(X,Y,Z,&rgb_target);
      break;
    }
    case HWBColorspace:
    {
      ConvertHWBToRGB(X,Y,Z,&rgb_target);
      break;
    }
    case JzazbzColorspace:
    {
      const JzazbzToRGBInput
        jzazbz = { X, Y, Z, white_luminance, R, G, B };

      ConvertJzazbzToRGB(&jzazbz);
      break;
    }
    default:
    {
      ConvertLabThroughLuvToRGB(input);
      break;
    }
  }
}

MagickPrivate void ConvertGenericToRGB(const GenericToRGBContext *context,
  const double X,const double Y,const double Z)
{
  const ColorspaceType
    colorspace = context->colorspace;

  const double
    white_luminance = context->white_luminance;

  const IlluminantType
    illuminant = context->illuminant;

  double
    *const R = context->R,
    *const G = context->G,
    *const B = context->B;

  const GenericToRGBInput
    input = { colorspace, X, Y, Z, white_luminance, illuminant, R, G, B };

  const XYZToRGBTarget
    rgb_target = { R, G, B };

  switch (colorspace)
  {
    case Adobe98Colorspace:
    {
      const XYZToRGBTarget
        target = { R, G, B };

      ConvertAdobe98ToRGB(X,Y,Z,&target);
      break;
    }
    case CAT02LMSColorspace:
    {
      double
        L,
        M,
        S;

      const CAT02LMSRGBTarget
        target = { R, G, B };

      const CAT02LMSTarget
        lms = { (&L), (&M), (&S) };

      ConvertXYZToCAT02LMS(X,Y,Z,&lms);
      ConvertCAT02LMSToRGB(L,M,S,&target);
      break;
    }
    case CMYColorspace:
    {
      const XYZToRGBTarget
        target = { R, G, B };

      ConvertCMYToRGB(X,Y,Z,&target);
      break;
    }
    case DisplayP3Colorspace:
    {
      const CIEToRGBTarget
        rgb = { R, G, B };

      ConvertDisplayP3ToRGB(X,Y,Z,&rgb);
      break;
    }
    case HCLColorspace:
      ConvertHCLToRGB(X,Y,Z,&rgb_target);
      break;
    case HCLpColorspace:
    {
      ConvertHCLpToRGB(X,Y,Z,&rgb_target);
      break;
    }
    default:
    {
      ConvertHSBThroughJzazbzToRGB(&input);
      break;
    }
  }
}
