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

  MagickCore private colorspace conversion from HCL to RGB; included by
  colorspace-private.h only.
*/
#ifndef MAGICKCORE_COLORSPACE_HCL_PLAIN_TO_RGB_PRIVATE_H
#define MAGICKCORE_COLORSPACE_HCL_PLAIN_TO_RGB_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline MagickBooleanType IsHueBand(const double h,const double low,
  const double high)
{
  return(((low <= h) && (h < high)) ? MagickTrue : MagickFalse);
}

static inline void ConvertHCLToRGB(const double hue,const double chroma,
  const double luma,const XYZToRGBTarget *target)
{
  double
    b,
    c,
    g,
    h,
    m,
    r,
    x;

  double
    *const red = target->red,
    *const green = target->green,
    *const blue = target->blue;

  /*
    Convert HCL to RGB colorspace.
  */
  assert(red != (double *) NULL);
  assert(green != (double *) NULL);
  assert(blue != (double *) NULL);
  h=6.0*hue;
  c=chroma;
  x=c*(1.0-fabs(fmod(h,2.0)-1.0));
  r=0.0;
  g=0.0;
  b=0.0;
  if (IsHueBand(h,0.0,1.0) != MagickFalse)
    {
      r=c;
      g=x;
    }
  else
    if (IsHueBand(h,1.0,2.0) != MagickFalse)
      {
        r=x;
        g=c;
      }
    else
      if (IsHueBand(h,2.0,3.0) != MagickFalse)
        {
          g=c;
          b=x;
        }
      else
        if (IsHueBand(h,3.0,4.0) != MagickFalse)
          {
            g=x;
            b=c;
          }
        else
          if (IsHueBand(h,4.0,5.0) != MagickFalse)
            {
              r=x;
              b=c;
            }
          else
            if (IsHueBand(h,5.0,6.0) != MagickFalse)
              {
                r=c;
                b=x;
              }
  m=luma-(0.298839*r+0.586811*g+0.114350*b);
  *red=(double) QuantumRange*(r+m);
  *green=(double) QuantumRange*(g+m);
  *blue=(double) QuantumRange*(b+m);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
