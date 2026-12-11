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

  MagickCore private run-time execution of the f/x run-time controls (the
  ControlE opcodes rGoto to rNull: the jumps of loops and conditionals, the
  user-symbol copies and the stack reset), one opcode of the translated
  program per call, and the default for an unknown opcode; included by
  fx-execute-private.h only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_CONTROL_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_CONTROL_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static magick_attribute((__always_inline__)) inline void ExecuteRpnJump (
  const RpnElementInputs * in, int * i)
{
  FxInfo
    *const pfx = in->pfx;

  ElementT
    *const pel = in->pel;

  Image
    *const img = in->img;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case rGoto:
          assert (pel->element_index >= 0);
          (*i) = pel->element_index-1; /* -1 because 'for' loop will increment. */
          break;
        case rGotoChk:
          assert (pel->element_index >= 0);
          (*i) = pel->element_index-1; /* -1 because 'for' loop will increment. */
          if (IsImageTTLExpired(img) != MagickFalse) {
            (*i) = pfx->usedElements-1; /* Do no more opcodes. */
            (void) ThrowMagickException (pfx->exception, GetMagickModule(),
              ResourceLimitFatalError, "TimeLimitExceeded", "`%s'", img->filename);
          }
          break;
        case rIfZeroGoto:
          assert (pel->element_index >= 0);
          if (fabs((double) (*regA)) < MagickEpsilon) (*i) = pel->element_index-1;
          break;
        case rIfNotZeroGoto:
          assert (pel->element_index >= 0);
          if (fabs((double) (*regA)) > MagickEpsilon) (*i) = pel->element_index-1;
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnControl (
  const RpnElementInputs * in, int * i)
{
  FxInfo
    *const pfx = in->pfx;

  fxRtT
    *const pfxrt = in->pfxrt;

  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA;

  if (pel->operator_index < rCopyFrom)
    {
      ExecuteRpnJump (in, i);
      return;
    }

      switch (pel->operator_index) {
        case rCopyFrom:
          assert (pel->element_index >= 0);
          (*regA) = pfxrt->UserSymVals[pel->element_index];
          break;
        case rCopyTo:
          assert (pel->element_index >= 0);
          pfxrt->UserSymVals[pel->element_index] = (*regA);
          break;
        case rZerStk:
          pfxrt->usedValStack = 0;
          break;
        case rNull:
          break;

        default:
          ThrowRpnNotImplemented (pfx, pel);
          break;
    }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
