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

  MagickCore quantum half-float methods, NormalizeHalfSubnormal to
  HalfToSinglePrecision. Only quantum-private.h includes it.
*/
#ifndef MAGICKCORE_QUANTUM_HALF_PRIVATE_H
#define MAGICKCORE_QUANTUM_HALF_PRIVATE_H

static inline unsigned int NormalizeHalfSubnormal(const unsigned int sign_bit,
  unsigned int exponent,unsigned int significand)
{
  while ((significand & SignificandMask) == 0)
  {
    significand<<=1;
    exponent--;
  }
  exponent++;
  significand&=(~SignificandMask);
  exponent+=ExponentBias;
  return((sign_bit << SignBitShift) | (exponent << ExponentShift) |
    (significand << SignificandShift));
}

static inline unsigned int HalfInfinityOrNaN(const unsigned int sign_bit,
  const unsigned int significand)
{
  unsigned int
    value;

  value=(sign_bit << SignBitShift) | 0x7f800000;
  if (significand != 0)
    value|=(significand << SignificandShift);
  return(value);
}

static inline float HalfToSinglePrecision(const unsigned short half)
{
  typedef union _SinglePrecision
  {
    unsigned int
      fixed_point;

    float
      single_precision;
  } SinglePrecision;

  SinglePrecision
    map;

  unsigned int
    exponent,
    significand,
    sign_bit,
    value;

  /*
    The IEEE 754 standard specifies half precision as having:

      Sign bit: 1 bit
      Exponent width: 5 bits
      Significand precision: 11 (10 explicitly stored)
  */
  sign_bit=(unsigned int) ((half >> 15) & 0x00000001);
  exponent=(unsigned int) ((half >> 10) & 0x0000001f);
  significand=(unsigned int) (half & 0x000003ff);
  if (exponent == 0)
    {
      if (significand == 0)
        value=sign_bit << SignBitShift;
      else
        value=NormalizeHalfSubnormal(sign_bit,exponent,significand);
    }
  else
    if (exponent == SignBitShift)
      value=HalfInfinityOrNaN(sign_bit,significand);
    else
      {
        exponent+=ExponentBias;
        significand<<=SignificandShift;
        value=(sign_bit << SignBitShift) | (exponent << ExponentShift) |
          significand;
      }
  map.fixed_point=value;
  return(map.single_precision);
}

#endif
