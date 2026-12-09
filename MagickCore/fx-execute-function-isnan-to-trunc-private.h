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

  MagickCore private run-time execution of the f/x functions isnan to trunc
  (the FunctionE opcodes fIsnan to fTrunc: isnan, the Bessel functions, the
  logarithms, magicktime, max, min, mod, not, pow, rand, round, sign, sinc,
  the sines, sqrt, squish, the tangents and trunc), one opcode of the
  translated program per call; included by fx-execute-function-private.h
  only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_FUNCTION_ISNAN_TO_TRUNC_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_FUNCTION_ISNAN_TO_TRUNC_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionIsnanToLogtwo (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case fIsnan:
          (*regA) = (fxFltType) (!!IsNaN ((double) (*regA)));
          break;
#if defined(MAGICKCORE_HAVE_J0)
        case fJ0:
          (*regA) = __j0((double) (*regA));
          break;
#endif
#if defined(MAGICKCORE_HAVE_J1)
        case fJ1:
          (*regA) = __j1((double) (*regA));
          break;
#endif
#if defined(MAGICKCORE_HAVE_J1)
        case fJinc:
          if ((*regA)==0) (*regA) = 1.0;
          else (*regA) = 2.0 * __j1((double) (MagickPI*(*regA)))/(MagickPI*(*regA));
          break;
#endif
        case fLn:
          (*regA) = log ((double) (*regA));
          break;
        case fLogtwo:
          (*regA) = log10((double) (*regA)) / log10(2.0);
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionLogToMod (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

      switch (pel->operator_index) {
        case fLog:
          (*regA) = log10 ((double) (*regA));
          break;
        case fMagickTime:
          (*regA) = (fxFltType) GetMagickTime();
          break;
        case fMax:
          (*regA) = ((*regA) > (*regB)) ? (*regA) : (*regB);
          break;
        case fMin:
          (*regA) = ((*regA) < (*regB)) ? (*regA) : (*regB);
          break;
        case fMod:
          (*regA) = GetFxModValue ((*regA), (*regB));
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionNotToSinc (
  const RpnElementInputs * in)
{
  fxRtT
    *const pfxrt = in->pfxrt;

  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

      switch (pel->operator_index) {
        case fNot:
          (*regA) = (fxFltType) ((*regA) < MagickEpsilon);
          break;
        case fPow:
          (*regA) = pow ((double) (*regA), (double) (*regB));
          break;
        case fRand: {
#if defined(MAGICKCORE_OPENMP_SUPPORT)
          #pragma omp critical (MagickCore_ExecuteRPN)
#endif
          (*regA) = GetPseudoRandomValue (pfxrt->random_info);
          break;
        }
        case fRound:
          (*regA) = floor ((double) (*regA) + 0.5);
          break;
        case fSign:
          (*regA) = ((*regA) < 0) ? -1.0 : 1.0;
          break;
        case fSinc:
          (*regA) = sin ((double) (MagickPI*(*regA))) / (MagickPI*(*regA));
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionSinhToTrunc (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case fSinh:
          (*regA) = sinh ((double) (*regA));
          break;
        case fSin:
          (*regA) = sin ((double) (*regA));
          break;
        case fSqrt:
          (*regA) = sqrt ((double) (*regA));
          break;
        case fSquish:
          (*regA) = 1.0 / (1.0 + exp ((double) -(*regA)));
          break;
        case fTanh:
          (*regA) = tanh ((double) (*regA));
          break;
        case fTan:
          (*regA) = tan ((double) (*regA));
          break;
        case fTrunc:
          (*regA) = GetFxTruncValue ((*regA));
          break;

    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionIsnanToTrunc (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  if (pel->operator_index < fLog)
    {
      ExecuteRpnFunctionIsnanToLogtwo (in);
      return;
    }

  if (pel->operator_index < fNot)
    {
      ExecuteRpnFunctionLogToMod (in);
      return;
    }

  if (pel->operator_index < fSinh)
    {
      ExecuteRpnFunctionNotToSinc (in);
      return;
    }

  ExecuteRpnFunctionSinhToTrunc (in);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
