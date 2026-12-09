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

  MagickCore private run-time execution of the f/x functions (the FunctionE
  opcodes fAbs to fNull: the math functions, the loop markers and the pixel
  accessors u, u0, up, s, v, p, sp and vp), one opcode of the translated
  program per call; included by fx-execute-private.h only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_FUNCTION_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_FUNCTION_PRIVATE_H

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

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunction (
  const RpnElementInputs * in)
{
  FxInfo
    *const pfx = in->pfx;

  fxRtT
    *const pfxrt = in->pfxrt;

  ElementT
    *const pel = in->pel;

  const PixelChannel
    channel = in->channel;

  const ssize_t
    imgx = in->imgx,
    imgy = in->imgy;

  const fxImgXYT
    xy = in->xy;

  const Quantum
    *const p = in->p;

  Image
    *const img = in->img;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB,
    *const regC = in->regC,
    *const regD = in->regD,
    *const regE = in->regE;

  RpnPixelInputs
    rpn_in;

  if (pel->operator_index < fChannel)
    {
      ExecuteRpnFunctionAbsToCeil (in);
      return;
    }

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

        case fDo:
        case fFor:
        case fIf:
        case fWhile:
          break;
        case fU: {
          /* Note: 1 value is available, index into image list.
             May have ImgAttr qualifier or channel qualifier or both.
          */
          ssize_t ImgNum = ChkImgNum (pfx, (*regA));
          if (ImgNum < 0) break;
          (*regA) = (fxFltType) 0;
          if (ImgNum == 0) {
            Image * pimg = pfx->Images[0];

            RpnFirstImageInputs
              zero_in;

            zero_in.pfx=pfx;
            zero_in.pel=pel;
            zero_in.p=p;
            zero_in.pimg=pimg;
            zero_in.channel=channel;
            zero_in.imgx=imgx;
            zero_in.imgy=imgy;
            (*regA) = GetImageZeroValueU (&zero_in, xy, ImgNum, (*regA));
          } else {
            rpn_in.pfx=pfx;
            rpn_in.pel=pel;
            rpn_in.channel=channel;
            rpn_in.imgx=imgx;
            rpn_in.imgy=imgy;
            (*regA) = GetOtherImageValueU (&rpn_in, xy, ImgNum, (*regA));
          }
          break;
        }
        case fU0: {
          /* No args. No image attribute. We may have a ChannelQual.
             If called from %[fx:...], ChannelQual will be CompositePixelChannel.
          */
          Image * pimg = pfx->Images[0];
          if ((int) pel->channel_qual < 0) {
            RpnFirstImageInputs
              zero_in;

            zero_in.pfx=pfx;
            zero_in.pel=pel;
            zero_in.p=p;
            zero_in.pimg=pimg;
            zero_in.channel=channel;
            zero_in.imgx=imgx;
            zero_in.imgy=imgy;
            (*regA) = GetQualifiedValueU0 (&zero_in, xy, (*regA));
          } else {
            RpnFirstImageInputs
              first_in;

            first_in.pfx=pfx;
            first_in.pel=pel;
            first_in.p=p;
            first_in.pimg=pimg;
            first_in.channel=channel;
            first_in.imgx=imgx;
            first_in.imgy=imgy;
            (*regA) = GetImageZeroValueU0 (&first_in, (*regA));
          }
          break;
        }
        case fUP: {
          /* 3 args are: ImgNum, x, y */
          ssize_t ImgNum = ChkImgNum (pfx, (*regA));
          fxFltType fx, fy;
          RpnInterpInputs
            up_in;

          if (ImgNum < 0) break;

          if (pel->is_relative) {
            fx = imgx + (*regB);
            fy = imgy + (*regC);
          } else {
            fx = (*regB);
            fy = (*regC);
          }

          up_in.pfx=pfx;
          up_in.pel=pel;
          up_in.channel=channel;
          up_in.ImgNum=ImgNum;
          up_in.fx=fx;
          up_in.fy=fy;
          (*regA) = GetInterpolatedValueUP (&up_in, (*regA));

          break;
        }
        case fS:
        case fV: {
          /* No args. */
          ssize_t ImgNum = 1;
          if (pel->operator_index == fS) ImgNum = pfx->ImgNum;

          if (pel->img_attr_qual == aNull) {
            rpn_in.pfx=pfx;
            rpn_in.pel=pel;
            rpn_in.channel=channel;
            rpn_in.imgx=imgx;
            rpn_in.imgy=imgy;
            (*regA) = GetPixelValueSV (&rpn_in, xy, ImgNum, (*regA));
          } else {
            (*regA) = ImageStat (pfx, ImgNum, WHICH_ATTR_CHAN, pel->img_attr_qual);
          }

          break;
        }
        case fP:
        case fSP:
        case fVP: {
          rpn_in.pfx=pfx;
          rpn_in.pel=pel;
          rpn_in.channel=channel;
          rpn_in.imgx=imgx;
          rpn_in.imgy=imgy;
          (*regA) = ExecuteFuncP (&rpn_in, (*regA), (*regB));
          break;
        }
        case fNull:
          break;
    }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
