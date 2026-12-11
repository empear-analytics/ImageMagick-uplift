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

  MagickCore private run-time execution of the f/x arithmetic, shift and
  equality operators (the OperatorE opcodes oAddEq to oGtEq: the compound
  assignments, increments, the arithmetic operators and unary signs, the
  shifts, oEq, oNotEq, oLtEq and oGtEq), one opcode of the translated program
  per call; included by fx-execute-operator-private.h only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_OPERATOR_ARITHMETIC_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_OPERATOR_ARITHMETIC_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static magick_attribute((__always_inline__)) inline void ExecuteRpnOperatorAddEqToAdd (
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
        case oAddEq:
          (*regA) = (pfxrt->UserSymVals[pel->element_index] += (*regA));
          break;
        case oSubtractEq:
          (*regA) = (pfxrt->UserSymVals[pel->element_index] -= (*regA));
          break;
        case oMultiplyEq:
          (*regA) = (pfxrt->UserSymVals[pel->element_index] *= (*regA));
          break;
        case oDivideEq:
          (*regA) = (pfxrt->UserSymVals[pel->element_index] /= (*regA));
          break;
        case oPlusPlus:
          (*regA) = pfxrt->UserSymVals[pel->element_index]++;
          break;
        case oSubSub:
          (*regA) = pfxrt->UserSymVals[pel->element_index]--;
          break;
        case oAdd:
          (*regA) += (*regB);
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnOperatorSubtractToUnaryMinus (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

      switch (pel->operator_index) {
        case oSubtract:
          (*regA) -= (*regB);
          break;
        case oMultiply:
          (*regA) *= (*regB);
          break;
        case oDivide:
          (*regA) /= (*regB);
          break;
        case oModulus:
          (*regA) = fmod ((double) (*regA), fabs(floor((double) (*regB)+0.5)));
          break;
        case oUnaryPlus:
          /* Do nothing. */
          break;
        case oUnaryMinus:
          (*regA) = -(*regA);
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnOperatorAddEqToUnaryMinus (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  if (pel->operator_index < oSubtract)
    {
      ExecuteRpnOperatorAddEqToAdd (in);
      return;
    }

  ExecuteRpnOperatorSubtractToUnaryMinus (in);
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnOperatorLshiftToEq (
  const RpnElementInputs * in)
{
  FxInfo
    *const pfx = in->pfx;

  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

      switch (pel->operator_index) {
        case oLshift:
          if (CastDoubleToSizeT((double) (*regB)+0.5) >= (8*sizeof(size_t)))
            {
              (void) ThrowMagickException ( pfx->exception, GetMagickModule(),
                OptionError, "undefined shift", "%g", (double) (*regB));
              (*regA) = (fxFltType) 0.0;
              break;
            }
          (*regA) = (fxFltType) (CastDoubleToSizeT((double) (*regA)+0.5) << CastDoubleToSizeT((double) (*regB)+0.5));
          break;
        case oRshift:
          if (CastDoubleToSizeT((double) (*regB)+0.5) >= (8*sizeof(size_t)))
            {
              (void) ThrowMagickException ( pfx->exception, GetMagickModule(),
                OptionError, "undefined shift", "%g", (double) (*regB));
              (*regA) = (fxFltType) 0.0;
              break;
            }
          (*regA) = (fxFltType) (CastDoubleToSizeT((double) (*regA)+0.5) >> CastDoubleToSizeT((double) (*regB)+0.5));
          break;
        case oEq:
          (*regA) = fabs((double) ((*regA)-(*regB))) < MagickEpsilon ? 1.0 : 0.0;
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnOperatorNotEqToGtEq (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

      switch (pel->operator_index) {
        case oNotEq:
          (*regA) = fabs((double) ((*regA)-(*regB))) >= MagickEpsilon ? 1.0 : 0.0;
          break;
        case oLtEq:
          (*regA) = ((*regA) <= (*regB)) ? 1.0 : 0.0;
          break;
        case oGtEq:
          (*regA) = ((*regA) >= (*regB)) ? 1.0 : 0.0;
          break;
    }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
