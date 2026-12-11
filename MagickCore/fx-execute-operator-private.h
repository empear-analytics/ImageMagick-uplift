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

  MagickCore private run-time execution of the f/x operators (the OperatorE
  opcodes oAddEq to oNull), one opcode of the translated program per call;
  included by fx-execute-private.h only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_OPERATOR_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_OPERATOR_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

#include "MagickCore/fx-execute-operator-arithmetic-private.h"

static magick_attribute((__always_inline__)) inline void ExecuteRpnOperatorLtToLogAnd (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

      switch (pel->operator_index) {
        case oLt:
          (*regA) = ((*regA) < (*regB)) ? 1.0 : 0.0;
          break;
        case oGt:
          (*regA) = ((*regA) > (*regB)) ? 1.0 : 0.0;
          break;
        case oLogAnd:
          (*regA) = ((*regA)<=0) ? 0.0 : ((*regB) > 0) ? 1.0 : 0.0;
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnOperatorLogOrToBitOr (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

      switch (pel->operator_index) {
        case oLogOr:
          (*regA) = ((*regA)>0) ? 1.0 : ((*regB) > 0.0) ? 1.0 : 0.0;
          break;
        case oLogNot:
          (*regA) = ((*regA)==0) ? 1.0 : 0.0;
          break;
        case oBitAnd:
          (*regA) = (fxFltType) (CastDoubleToSizeT((double) (*regA)+0.5) & CastDoubleToSizeT((double) (*regB)+0.5));
          break;
        case oBitOr:
          (*regA) = (fxFltType) (CastDoubleToSizeT((double) (*regA)+0.5) | CastDoubleToSizeT((double) (*regB)+0.5));
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnOperatorBitNotToColon (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

      switch (pel->operator_index) {
        case oBitNot:
          {
            size_t
              new_value;

            /* Old fx doesn't add 0.5. */
            new_value=~CastDoubleToSizeT((double) (*regA)+0.5);
            (*regA)=(fxFltType) new_value;
            break;
          }
        case oPow:
          (*regA) = pow ((double) (*regA), (double) (*regB));
          break;
        case oQuery:
        case oColon:
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnOperatorBrackets (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

      switch (pel->operator_index) {
        case oOpenParen:
        case oCloseParen:
        case oOpenBracket:
        case oCloseBracket:
        case oOpenBrace:
        case oCloseBrace:
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnOperatorAssignToNull (
  const RpnElementInputs * in)
{
  FxInfo
    *const pfx = in->pfx;

  ElementT
    *const pel = in->pel;

  const PixelChannel
    channel = in->channel;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case oAssign:
          pel->val = (*regA);
          break;
        case oNull: {
          (*regA) = GetElementValue (pel, channel);
          break;
        }
        default:
          ThrowRpnNotImplemented (pfx, pel);
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnOperator (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  if (pel->operator_index < oLshift)
    {
      ExecuteRpnOperatorAddEqToUnaryMinus (in);
      return;
    }

  if (pel->operator_index < oNotEq)
    {
      ExecuteRpnOperatorLshiftToEq (in);
      return;
    }

  if (pel->operator_index < oLt)
    {
      ExecuteRpnOperatorNotEqToGtEq (in);
      return;
    }

  if (pel->operator_index < oLogOr)
    {
      ExecuteRpnOperatorLtToLogAnd (in);
      return;
    }

  if (pel->operator_index < oBitNot)
    {
      ExecuteRpnOperatorLogOrToBitOr (in);
      return;
    }

  if (pel->operator_index < oOpenParen)
    {
      ExecuteRpnOperatorBitNotToColon (in);
      return;
    }

  if (pel->operator_index < oAssign)
    {
      ExecuteRpnOperatorBrackets (in);
      return;
    }

  ExecuteRpnOperatorAssignToNull (in);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
