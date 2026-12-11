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

  MagickCore private run-time execution of the f/x functions channel to int
  (the FunctionE opcodes fChannel to fInt: channel, clamp, cosh, cos, debug,
  drc, erf, epoch, exp, floor, gauss, gcd, hypot and int), one opcode of the
  translated program per call; included by fx-execute-function-private.h
  only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_FUNCTION_CHANNEL_TO_INT_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_FUNCTION_CHANNEL_TO_INT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionChannel (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  const PixelChannel
    channel = in->channel;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB,
    *const regC = in->regC,
    *const regD = in->regD,
    *const regE = in->regE;

      switch (pel->operator_index) {
        case fChannel:
          switch (channel) {
            case (PixelChannel) 0: break;
            case (PixelChannel) 1: (*regA) = (*regB); break;
            case (PixelChannel) 2: (*regA) = (*regC); break;
            case (PixelChannel) 3: (*regA) = (*regD); break;
            case (PixelChannel) 4: (*regA) = (*regE); break;
            default: (*regA) = 0.0;
          }
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionClampToEpoch (
  const RpnElementInputs * in)
{
  FxInfo
    *const pfx = in->pfx;

  ElementT
    *const pel = in->pel;

  const PixelChannel
    channel = in->channel;

  const ssize_t
    imgx = in->imgx,
    imgy = in->imgy;

  Image
    *const img = in->img;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

      switch (pel->operator_index) {
        case fClamp:
          (*regA) = GetFxClampValue ((*regA));
          break;
        case fCosh:
          (*regA) = cosh ((double) (*regA));
          break;
        case fCos:
          (*regA) = cos ((double) (*regA));
          break;
        case fDebug:
          /* FIXME: debug() should give channel name. */

          (void) fprintf (stderr, "%s[%g,%g].[%i]: %s=%.*g\n",
                   img->filename, (double) imgx, (double) imgy,
                   channel, SetPtrShortExp (pfx, pel->exp_start, (size_t) (pel->exp_len+1)),
                   pfx->precision, (double) (*regA));
          break;
        case fDrc:
          (*regA) = (*regA) / ((*regB)*((*regA)-1.0) + 1.0);
          break;
#if defined(MAGICKCORE_HAVE_ERF)
        case fErf:
          (*regA) = erf ((double) (*regA));
          break;
#endif
        case fEpoch:
          /* Do nothing. */
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionExpToInt (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

      switch (pel->operator_index) {
        case fExp:
          (*regA) = exp ((double) (*regA));
          break;
        case fFloor:
          (*regA) = floor ((double) (*regA));
          break;
        case fGauss:
          (*regA) = exp((double) (-(*regA)*(*regA)/2.0))/sqrt(2.0*MagickPI);
          break;
        case fGcd:
          if (!IsNaN((double) (*regA)))
            (*regA) = FxGcd ((*regA), (*regB), 0);
          break;
        case fHypot:
          (*regA) = hypot ((double) (*regA), (double) (*regB));
          break;
        case fInt:
          (*regA) = floor ((double) (*regA));
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionChannelToInt (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  if (pel->operator_index < fClamp)
    {
      ExecuteRpnFunctionChannel (in);
      return;
    }

  if (pel->operator_index < fExp)
    {
      ExecuteRpnFunctionClampToEpoch (in);
      return;
    }

  ExecuteRpnFunctionExpToInt (in);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
