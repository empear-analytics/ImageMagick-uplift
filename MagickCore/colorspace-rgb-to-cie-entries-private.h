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

  MagickCore private colorspace conversions from RGB to ProPhoto, LMS, Luv and
  xyY; included by colorspace-private.h only.
*/
#ifndef MAGICKCORE_COLORSPACE_RGB_TO_CIE_ENTRIES_PRIVATE_H
#define MAGICKCORE_COLORSPACE_RGB_TO_CIE_ENTRIES_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline void ConvertRGBToProPhoto(const double red,const double green,
  const double blue,const RGBToGenericTarget *target)
{
  double
    *const r = target->X,
    *const g = target->Y,
    *const b = target->Z;

  double
    X,
    Y,
    Z;

  const RGBToGenericTarget
    xyz_target = { (&X), (&Y), (&Z) };

  ConvertRGBToXYZ(red,green,blue,&xyz_target);
  {
    const ConvertXYZInput
      xyz = { X, Y, Z };

    ConvertXYZToProPhoto(&xyz,r,g,b);
  }
}

typedef struct _XYZToLMSTarget
{
  double
    *L,
    *M,
    *S;
} XYZToLMSTarget;

static inline void ConvertXYZToLMS(const double x,const double y,
  const double z,const XYZToLMSTarget *target)
{
  double
    *const L = target->L,
    *const M = target->M,
    *const S = target->S;

  *L=0.7328*x+0.4296*y-0.1624*z;
  *M=(-0.7036*x+1.6975*y+0.0061*z);
  *S=0.0030*x+0.0136*y+0.9834*z;
}

static inline void ConvertRGBToLMS(const double red,const double green,
  const double blue,const RGBToGenericTarget *output)
{
  double
    *const L = output->X,
    *const M = output->Y,
    *const S = output->Z;

  double
    X,
    Y,
    Z;

  const RGBToGenericTarget
    xyz_target = { (&X), (&Y), (&Z) };

  const XYZToLMSTarget
    target = { L, M, S };

  ConvertRGBToXYZ(red,green,blue,&xyz_target);
  ConvertXYZToLMS(X,Y,Z,&target);
}

static inline void ConvertRGBToLuv(const double red,const double green,
  const double blue,const RGBToIlluminantTarget *output)
{
  const IlluminantType
    illuminant = output->illuminant;

  double
    *const L = output->X,
    *const u = output->Y,
    *const v = output->Z;

  double
    X,
    Y,
    Z;

  const RGBToGenericTarget
    xyz_target = { (&X), (&Y), (&Z) };

  const XYZToLuvTarget
    target = { illuminant, L, u, v };

  ConvertRGBToXYZ(red,green,blue,&xyz_target);
  ConvertXYZToLuv(X,Y,Z,&target);
}

static inline void ConvertRGBToxyY(const double red,const double green,
  const double blue,const RGBToGenericTarget *target)
{
  double
    *const low_x = target->X,
    *const low_y = target->Y,
    *const cap_Y = target->Z;

  double
    gamma,
    X,
    Y,
    Z;

  const RGBToGenericTarget
    xyz_target = { (&X), (&Y), (&Z) };

  ConvertRGBToXYZ(red,green,blue,&xyz_target);
  gamma=MagickSafeReciprocal(X+Y+Z);
  *low_x=gamma*X;
  *low_y=gamma*Y;
  *cap_Y=Y;
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
