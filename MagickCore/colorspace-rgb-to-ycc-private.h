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

  MagickCore private colorspace conversions from RGB to the luma-chroma
  colourspaces YDbDr, YIQ, YPbPr, YCbCr and YUV; included by
  colorspace-private.h only.
*/
#ifndef MAGICKCORE_COLORSPACE_RGB_TO_YCC_PRIVATE_H
#define MAGICKCORE_COLORSPACE_RGB_TO_YCC_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline void ConvertRGBToYDbDr(const double red,const double green,
  const double blue,const RGBToGenericTarget *target)
{
  double
    *const Y = target->X,
    *const Db = target->Y,
    *const Dr = target->Z;

  *Y=QuantumScale*(0.298839*red+0.586811*green+0.114350*blue);
  *Db=QuantumScale*(-0.450*red-0.883*green+1.333*blue)+0.5;
  *Dr=QuantumScale*(-1.333*red+1.116*green+0.217*blue)+0.5;
}

static inline void ConvertRGBToYIQ(const double red,const double green,
  const double blue,const RGBToGenericTarget *target)
{
  double
    *const Y = target->X,
    *const I = target->Y,
    *const Q = target->Z;

  *Y=QuantumScale*(0.298839*red+0.586811*green+0.114350*blue);
  *I=QuantumScale*(0.595716*red-0.274453*green-0.321263*blue)+0.5;
  *Q=QuantumScale*(0.211456*red-0.522591*green+0.311135*blue)+0.5;
}

static inline void ConvertRGBToYPbPr(const double red,const double green,
  const double blue,const RGBToGenericTarget *target)
{
  double
    *const Y = target->X,
    *const Pb = target->Y,
    *const Pr = target->Z;

  *Y=QuantumScale*(0.298839*red+0.586811*green+0.114350*blue);
  *Pb=QuantumScale*((-0.1687367)*red-0.331264*green+0.5*blue)+0.5;
  *Pr=QuantumScale*(0.5*red-0.418688*green-0.081312*blue)+0.5;
}

static inline void ConvertRGBToYCbCr(const double red,const double green,
  const double blue,const RGBToGenericTarget *target)
{
  ConvertRGBToYPbPr(red,green,blue,target);
}

static inline void ConvertRGBToYUV(const double red,const double green,
  const double blue,const RGBToGenericTarget *target)
{
  double
    *const Y = target->X,
    *const U = target->Y,
    *const V = target->Z;

  *Y=QuantumScale*(0.298839*red+0.586811*green+0.114350*blue);
  *U=QuantumScale*((-0.147)*red-0.289*green+0.436*blue)+0.5;
  *V=QuantumScale*(0.615*red-0.515*green-0.100*blue)+0.5;
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
