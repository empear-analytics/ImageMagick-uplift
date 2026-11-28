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

  MagickCore quantum half-float methods, HalfFromSubnormalSingle to
  SinglePrecisionToHalf. Only quantum-private.h includes it.
*/
#ifndef MAGICKCORE_QUANTUM_HALF_PACK_PRIVATE_H
#define MAGICKCORE_QUANTUM_HALF_PACK_PRIVATE_H

static inline unsigned short HalfFromSubnormalSingle(
  const unsigned int sign_bit,const int exponent,unsigned int significand)
{
  int
    shift;

  if (exponent < -10)
    return((unsigned short) sign_bit);
  significand=significand | 0x00800000;
  shift=(int) (14-exponent);
  significand=(unsigned int) ((significand+((1U << (shift-1))-1)+
    ((significand >> shift) & 0x01)) >> shift);
  return((unsigned short) (sign_bit | significand));
}

static inline unsigned short HalfFromInfinityOrNaNSingle(
  const unsigned int sign_bit,unsigned int significand)
{
  unsigned short
    half;

  if (significand == 0)
    return((unsigned short) (sign_bit | ExponentMask));
  else
    {
      significand>>=SignificandShift;
      half=(unsigned short) (sign_bit | significand |
        (significand == 0) | ExponentMask);
      return(half);
    }
}

static inline unsigned short SinglePrecisionToHalf(const double value)
{
  typedef union _SinglePrecision
  {
    unsigned int
      fixed_point;

    float
      single_precision;
  } SinglePrecision;

  int
    exponent;

  SinglePrecision
    map;

  unsigned int
    significand,
    sign_bit;

  unsigned short
    half;

  /*
    The IEEE 754 standard specifies half precision as having:

      Sign bit: 1 bit
      Exponent width: 5 bits
      Significand precision: 11 (10 explicitly stored)
  */
  map.single_precision=(float) value;
  sign_bit=(map.fixed_point >> 16) & 0x00008000;
  exponent=(int) ((map.fixed_point >> ExponentShift) & 0x000000ff)-ExponentBias;
  significand=map.fixed_point & 0x007fffff;
  if (exponent <= 0)
    return(HalfFromSubnormalSingle(sign_bit,exponent,significand));
  else
    if (exponent == (0xff-ExponentBias))
      return(HalfFromInfinityOrNaNSingle(sign_bit,significand));
  significand=significand+((significand >> SignificandShift) & 0x01)+0x00000fff;
  if ((significand & 0x00800000) != 0)
    {
      significand=0;
      exponent++;
    }
  if (exponent > 30)
    {
      float
        alpha;

      int
        i;

      /*
        Float overflow.
      */
      alpha=1.0e10;
      for (i=0; i < 10; i++)
        alpha*=alpha;
      return((unsigned short) (sign_bit | ExponentMask));
    }
  half=(unsigned short) (sign_bit | ((unsigned int) exponent << 10) |
    (significand >> SignificandShift));
  return(half);
}

#endif
