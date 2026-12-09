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

  MagickCore private run-time execution of the f/x functions abs to ceil
  (the FunctionE opcodes fAbs to fCeil: abs, the inverse trigonometric and
  hyperbolic functions, airy, alt, atan2 and ceil), one opcode of the
  translated program per call; included by fx-execute-function-private.h
  only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_FUNCTION_ABS_TO_CEIL_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_FUNCTION_ABS_TO_CEIL_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionAbsToAiry (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case fAbs:
          (*regA) = fabs ((double) (*regA));
          break;
#if defined(MAGICKCORE_HAVE_ACOSH)
        case fAcosh:
          (*regA) = acosh ((double) (*regA));
          break;
#endif
        case fAcos:
          (*regA) = acos ((double) (*regA));
          break;
#if defined(MAGICKCORE_HAVE_J1)
        case fAiry:
          if ((*regA)==0) (*regA) = 1.0;
          else {
            fxFltType gamma = 2.0 * __j1((double) (MagickPI*(*regA))) / (MagickPI*(*regA));
            (*regA) = gamma * gamma;
          }
          break;
#endif
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionAltToAtan2 (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

      switch (pel->operator_index) {
        case fAlt:
          (*regA) = (fxFltType) (((ssize_t) (*regA)) & 0x01 ? -1.0 : 1.0);
          break;
#if defined(MAGICKCORE_HAVE_ASINH)
        case fAsinh:
          (*regA) = asinh ((double) (*regA));
          break;
#endif
        case fAsin:
          (*regA) = asin ((double) (*regA));
          break;
#if defined(MAGICKCORE_HAVE_ATANH)
        case fAtanh:
          (*regA) = atanh ((double) (*regA));
          break;
#endif
        case fAtan2:
          (*regA) = atan2 ((double) (*regA), (double) (*regB));
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionAtanToCeil (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case fAtan:
          (*regA) = atan ((double) (*regA));
          break;
        case fCeil:
          (*regA) = ceil ((double) (*regA));
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionAbsToCeil (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  if (pel->operator_index < fAlt)
    {
      ExecuteRpnFunctionAbsToAiry (in);
      return;
    }

  if (pel->operator_index < fAtan)
    {
      ExecuteRpnFunctionAltToAtan2 (in);
      return;
    }

  ExecuteRpnFunctionAtanToCeil (in);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
