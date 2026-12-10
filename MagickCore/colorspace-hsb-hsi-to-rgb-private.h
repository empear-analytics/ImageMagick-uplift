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

  MagickCore private colorspace conversions to RGB from HSB and HSI;
  included by colorspace-private.h only.
*/
#ifndef MAGICKCORE_COLORSPACE_HSB_HSI_TO_RGB_PRIVATE_H
#define MAGICKCORE_COLORSPACE_HSB_HSI_TO_RGB_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static magick_attribute((__always_inline__)) inline void ConvertHSBToRGB(
  const double hue,const double saturation,const double brightness,
  const XYZToRGBTarget *target)
{
  double
    f,
    h,
    p,
    q,
    t;

  /*
    Convert HSB to RGB colorspace.
  */
  assert(target->red != (double *) NULL);
  assert(target->green != (double *) NULL);
  assert(target->blue != (double *) NULL);
  if (fabs(saturation) < MagickEpsilon)
    {
      *target->red=(double) QuantumRange*brightness;
      *target->green=(*target->red);
      *target->blue=(*target->red);
      return;
    }
  h=6.0*(hue-floor(hue));
  f=h-floor((double) h);
  p=brightness*(1.0-saturation);
  q=brightness*(1.0-saturation*f);
  t=brightness*(1.0-(saturation*(1.0-f)));
  switch ((int) h)
  {
    default:
    {
      *target->red=(double) QuantumRange*brightness;
      *target->green=(double) QuantumRange*t;
      *target->blue=(double) QuantumRange*p;
      break;
    }
    case 1:
      *target->red=(double) QuantumRange*q;
      *target->green=(double) QuantumRange*brightness;
      *target->blue=(double) QuantumRange*p;
      break;
    case 2:
    {
      *target->red=(double) QuantumRange*p;
      *target->green=(double) QuantumRange*brightness;
      *target->blue=(double) QuantumRange*t;
      break;
    }
    case 3:
    {
      *target->red=(double) QuantumRange*p;
      *target->green=(double) QuantumRange*q;
      *target->blue=(double) QuantumRange*brightness;
      break;
    }
    case 4:
    {
      *target->red=(double) QuantumRange*t;
      *target->green=(double) QuantumRange*p;
      *target->blue=(double) QuantumRange*brightness;
      break;
    }
    case 5:
    {
      *target->red=(double) QuantumRange*brightness;
      *target->green=(double) QuantumRange*p;
      *target->blue=(double) QuantumRange*q;
      break;
    }
  }
}

static inline void ConvertHSIToRGB(const double hue,const double saturation,
  const double intensity,const XYZToRGBTarget *target)
{
  double
    b,
    g,
    h,
    r;

  double
    *const red = target->red,
    *const green = target->green,
    *const blue = target->blue;

  /*
    Convert HSI to RGB colorspace.
  */
  assert(red != (double *) NULL);
  assert(green != (double *) NULL);
  assert(blue != (double *) NULL);
  h=360.0*hue;
  h-=360.0*floor(h/360.0);
  if (h < 120.0)
    {
      b=intensity*(1.0-saturation);
      r=intensity*(1.0+saturation*cos(h*(MagickPI/180.0))/cos((60.0-h)*
        (MagickPI/180.0)));
      g=3.0*intensity-r-b;
    }
  else
    if (h < 240.0)
      {
        h-=120.0;
        r=intensity*(1.0-saturation);
        g=intensity*(1.0+saturation*cos(h*(MagickPI/180.0))/cos((60.0-h)*
          (MagickPI/180.0)));
        b=3.0*intensity-r-g;
      }
    else
      {
        h-=240.0;
        g=intensity*(1.0-saturation);
        b=intensity*(1.0+saturation*cos(h*(MagickPI/180.0))/cos((60.0-h)*
          (MagickPI/180.0)));
        r=3.0*intensity-g-b;
      }
  *red=(double) QuantumRange*r;
  *green=(double) QuantumRange*g;
  *blue=(double) QuantumRange*b;
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
