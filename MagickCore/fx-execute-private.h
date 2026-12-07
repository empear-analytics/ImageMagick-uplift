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

  MagickCore private methods shared by the f/x expression methods: the
  run-time execution of the translated program (ExecuteRPN), used by
  FxImage and by FxEvaluateChannelExpression. The program types, tables
  and ExecuteRPN's helpers are in the headers named in its include block.
*/
#ifndef MAGICKCORE_FX_EXECUTE_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_PRIVATE_H

#include "MagickCore/attribute.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/fx-private.h"
#include "MagickCore/memory_.h"
#include "MagickCore/statistic.h"
#include "MagickCore/thread-private.h"
#include "MagickCore/timer-private.h"
#include "MagickCore/fx-execute-tables-private.h"
#include "MagickCore/fx-execute-stat-attr-private.h"
#include "MagickCore/fx-execute-stat-private.h"
#include "MagickCore/fx-execute-element-private.h"
#include "MagickCore/fx-execute-value-private.h"
#include "MagickCore/fx-execute-helpers-private.h"

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif


static inline MagickBooleanType ExecuteRPN (FxInfo * pfx, fxRtT * pfxrt, fxFltType *result,
  const fxPixelPosT * pos)
{
  const PixelChannel channel = pos->channel;
  const ssize_t imgx = pos->imgx;
  const ssize_t imgy = pos->imgy;
  const fxImgXYT xy = { imgx, imgy };
  const Quantum * p = pfxrt->thisPixel;
  fxFltType regA=0, regB=0, regC=0, regD=0, regE=0;
  Image * img = pfx->image;
  ChannelStatistics * cs = NULL;
  MagickBooleanType NeedRelinq = MagickFalse;
  double hue=0, saturation=0, lightness=0;
  int i;
  const PopTargets targets = { &regA, &regB, &regC, &regD, &regE };

  /* For -fx, this sets p to ImgNum 0.
     for %[fx:...], this sets p to the current image.
     Similarly img.
  */
  if (!p) p = GetCacheViewVirtualPixels (
    pfx->Imgs[pfx->ImgNum].View, imgx, imgy, 1, 1, pfx->exception);

  if (p == (const Quantum *) NULL)
    {
      (void) ThrowMagickException (pfx->exception,GetMagickModule(),
        OptionError,"Can't get virtual pixels","%lu %li,%li",(unsigned long)
        pfx->ImgNum,(long) imgx,(long) imgy);
      return(MagickFalse);
    }

  if (pfx->GotStats) {
    cs = pfx->statistics[pfx->ImgNum];
  } else if (pfx->NeedStats) {
    cs = CollectOneImgStats (pfx, pfx->Images[pfx->ImgNum]);
    NeedRelinq = MagickTrue;
  }

  /*  Following is only for expressions like "saturation", with no image specifier.
  */
  if (pfx->NeedHsl) {
    ConvertRGBToHSL (
      GetPixelRed (img, p), GetPixelGreen (img, p), GetPixelBlue (img, p),
      &hue, &saturation, &lightness);
  }

  for (i=0; i < pfx->usedElements; i++) {
    ElementT
      *pel;

    PopInputs
      pop_in;

    RpnPixelInputs
      rpn_in;

    CheckRunTimeAddress (pfx, i);
    pel=&pfx->Elements[i];
    pop_in.pfx=pfx;
    pop_in.pfxrt=pfxrt;
    pop_in.pel=pel;
    pop_in.i=i;
    PopArguments (&pop_in, &targets);

      switch (pel->operator_index) {
        case oAddEq:
          regA = (pfxrt->UserSymVals[pel->element_index] += regA);
          break;
        case oSubtractEq:
          regA = (pfxrt->UserSymVals[pel->element_index] -= regA);
          break;
        case oMultiplyEq:
          regA = (pfxrt->UserSymVals[pel->element_index] *= regA);
          break;
        case oDivideEq:
          regA = (pfxrt->UserSymVals[pel->element_index] /= regA);
          break;
        case oPlusPlus:
          regA = pfxrt->UserSymVals[pel->element_index]++;
          break;
        case oSubSub:
          regA = pfxrt->UserSymVals[pel->element_index]--;
          break;
        case oAdd:
          regA += regB;
          break;
        case oSubtract:
          regA -= regB;
          break;
        case oMultiply:
          regA *= regB;
          break;
        case oDivide:
          regA /= regB;
          break;
        case oModulus:
          regA = fmod ((double) regA, fabs(floor((double) regB+0.5)));
          break;
        case oUnaryPlus:
          /* Do nothing. */
          break;
        case oUnaryMinus:
          regA = -regA;
          break;
        case oLshift:
          if (CastDoubleToSizeT((double) regB+0.5) >= (8*sizeof(size_t)))
            {
              (void) ThrowMagickException ( pfx->exception, GetMagickModule(),
                OptionError, "undefined shift", "%g", (double) regB);
              regA = (fxFltType) 0.0;
              break;
            }
          regA = (fxFltType) (CastDoubleToSizeT((double) regA+0.5) << CastDoubleToSizeT((double) regB+0.5));
          break;
        case oRshift:
          if (CastDoubleToSizeT((double) regB+0.5) >= (8*sizeof(size_t)))
            {
              (void) ThrowMagickException ( pfx->exception, GetMagickModule(),
                OptionError, "undefined shift", "%g", (double) regB);
              regA = (fxFltType) 0.0;
              break;
            }
          regA = (fxFltType) (CastDoubleToSizeT((double) regA+0.5) >> CastDoubleToSizeT((double) regB+0.5));
          break;
        case oEq:
          regA = fabs((double) (regA-regB)) < MagickEpsilon ? 1.0 : 0.0;
          break;
        case oNotEq:
          regA = fabs((double) (regA-regB)) >= MagickEpsilon ? 1.0 : 0.0;
          break;
        case oLtEq:
          regA = (regA <= regB) ? 1.0 : 0.0;
          break;
        case oGtEq:
          regA = (regA >= regB) ? 1.0 : 0.0;
          break;
        case oLt:
          regA = (regA < regB) ? 1.0 : 0.0;
          break;
        case oGt:
          regA = (regA > regB) ? 1.0 : 0.0;
          break;
        case oLogAnd:
          regA = (regA<=0) ? 0.0 : (regB > 0) ? 1.0 : 0.0;
          break;
        case oLogOr:
          regA = (regA>0) ? 1.0 : (regB > 0.0) ? 1.0 : 0.0;
          break;
        case oLogNot:
          regA = (regA==0) ? 1.0 : 0.0;
          break;
        case oBitAnd:
          regA = (fxFltType) (CastDoubleToSizeT((double) regA+0.5) & CastDoubleToSizeT((double) regB+0.5));
          break;
        case oBitOr:
          regA = (fxFltType) (CastDoubleToSizeT((double) regA+0.5) | CastDoubleToSizeT((double) regB+0.5));
          break;
        case oBitNot:
          {
            size_t
              new_value;

            /* Old fx doesn't add 0.5. */
            new_value=~CastDoubleToSizeT((double) regA+0.5);
            regA=(fxFltType) new_value;
            break;
          }
        case oPow:
          regA = pow ((double) regA, (double) regB);
          break;
        case oQuery:
        case oColon:
          break;
        case oOpenParen:
        case oCloseParen:
        case oOpenBracket:
        case oCloseBracket:
        case oOpenBrace:
        case oCloseBrace:
          break;
        case oAssign:
          pel->val = regA;
          break;
        case oNull: {
          regA = GetElementValue (pel, channel);
          break;
        }
        case fAbs:
          regA = fabs ((double) regA);
          break;
#if defined(MAGICKCORE_HAVE_ACOSH)
        case fAcosh:
          regA = acosh ((double) regA);
          break;
#endif
        case fAcos:
          regA = acos ((double) regA);
          break;
#if defined(MAGICKCORE_HAVE_J1)
        case fAiry:
          if (regA==0) regA = 1.0;
          else {
            fxFltType gamma = 2.0 * __j1((double) (MagickPI*regA)) / (MagickPI*regA);
            regA = gamma * gamma;
          }
          break;
#endif
        case fAlt:
          regA = (fxFltType) (((ssize_t) regA) & 0x01 ? -1.0 : 1.0);
          break;
#if defined(MAGICKCORE_HAVE_ASINH)
        case fAsinh:
          regA = asinh ((double) regA);
          break;
#endif
        case fAsin:
          regA = asin ((double) regA);
          break;
#if defined(MAGICKCORE_HAVE_ATANH)
        case fAtanh:
          regA = atanh ((double) regA);
          break;
#endif
        case fAtan2:
          regA = atan2 ((double) regA, (double) regB);
          break;
        case fAtan:
          regA = atan ((double) regA);
          break;
        case fCeil:
          regA = ceil ((double) regA);
          break;
        case fChannel:
          switch (channel) {
            case (PixelChannel) 0: break;
            case (PixelChannel) 1: regA = regB; break;
            case (PixelChannel) 2: regA = regC; break;
            case (PixelChannel) 3: regA = regD; break;
            case (PixelChannel) 4: regA = regE; break;
            default: regA = 0.0;
          }
          break;
        case fClamp:
          regA = GetFxClampValue (regA);
          break;
        case fCosh:
          regA = cosh ((double) regA);
          break;
        case fCos:
          regA = cos ((double) regA);
          break;
        case fDebug:
          /* FIXME: debug() should give channel name. */

          (void) fprintf (stderr, "%s[%g,%g].[%i]: %s=%.*g\n",
                   img->filename, (double) imgx, (double) imgy,
                   channel, SetPtrShortExp (pfx, pel->exp_start, (size_t) (pel->exp_len+1)),
                   pfx->precision, (double) regA);
          break;
        case fDrc:
          regA = regA / (regB*(regA-1.0) + 1.0);
          break;
#if defined(MAGICKCORE_HAVE_ERF)
        case fErf:
          regA = erf ((double) regA);
          break;
#endif
        case fEpoch:
          /* Do nothing. */
          break;
        case fExp:
          regA = exp ((double) regA);
          break;
        case fFloor:
          regA = floor ((double) regA);
          break;
        case fGauss:
          regA = exp((double) (-regA*regA/2.0))/sqrt(2.0*MagickPI);
          break;
        case fGcd:
          if (!IsNaN((double) regA))
            regA = FxGcd (regA, regB, 0);
          break;
        case fHypot:
          regA = hypot ((double) regA, (double) regB);
          break;
        case fInt:
          regA = floor ((double) regA);
          break;
        case fIsnan:
          regA = (fxFltType) (!!IsNaN ((double) regA));
          break;
#if defined(MAGICKCORE_HAVE_J0)
        case fJ0:
          regA = __j0((double) regA);
          break;
#endif
#if defined(MAGICKCORE_HAVE_J1)
        case fJ1:
          regA = __j1((double) regA);
          break;
#endif
#if defined(MAGICKCORE_HAVE_J1)
        case fJinc:
          if (regA==0) regA = 1.0;
          else regA = 2.0 * __j1((double) (MagickPI*regA))/(MagickPI*regA);
          break;
#endif
        case fLn:
          regA = log ((double) regA);
          break;
        case fLogtwo:
          regA = log10((double) regA) / log10(2.0);
          break;
        case fLog:
          regA = log10 ((double) regA);
          break;
        case fMagickTime:
          regA = (fxFltType) GetMagickTime();
          break;
        case fMax:
          regA = (regA > regB) ? regA : regB;
          break;
        case fMin:
          regA = (regA < regB) ? regA : regB;
          break;
        case fMod:
          regA = GetFxModValue (regA, regB);
          break;
        case fNot:
          regA = (fxFltType) (regA < MagickEpsilon);
          break;
        case fPow:
          regA = pow ((double) regA, (double) regB);
          break;
        case fRand: {
#if defined(MAGICKCORE_OPENMP_SUPPORT)
          #pragma omp critical (MagickCore_ExecuteRPN)
#endif
          regA = GetPseudoRandomValue (pfxrt->random_info);
          break;
        }
        case fRound:
          regA = floor ((double) regA + 0.5);
          break;
        case fSign:
          regA = (regA < 0) ? -1.0 : 1.0;
          break;
        case fSinc:
          regA = sin ((double) (MagickPI*regA)) / (MagickPI*regA);
          break;
        case fSinh:
          regA = sinh ((double) regA);
          break;
        case fSin:
          regA = sin ((double) regA);
          break;
        case fSqrt:
          regA = sqrt ((double) regA);
          break;
        case fSquish:
          regA = 1.0 / (1.0 + exp ((double) -regA));
          break;
        case fTanh:
          regA = tanh ((double) regA);
          break;
        case fTan:
          regA = tan ((double) regA);
          break;
        case fTrunc:
          regA = GetFxTruncValue (regA);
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
          ssize_t ImgNum = ChkImgNum (pfx, regA);
          if (ImgNum < 0) break;
          regA = (fxFltType) 0;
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
            regA = GetImageZeroValueU (&zero_in, xy, ImgNum, regA);
          } else {
            rpn_in.pfx=pfx;
            rpn_in.pel=pel;
            rpn_in.channel=channel;
            rpn_in.imgx=imgx;
            rpn_in.imgy=imgy;
            regA = GetOtherImageValueU (&rpn_in, xy, ImgNum, regA);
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
            regA = GetQualifiedValueU0 (&zero_in, xy, regA);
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
            regA = GetImageZeroValueU0 (&first_in, regA);
          }
          break;
        }
        case fUP: {
          /* 3 args are: ImgNum, x, y */
          ssize_t ImgNum = ChkImgNum (pfx, regA);
          fxFltType fx, fy;
          RpnInterpInputs
            up_in;

          if (ImgNum < 0) break;

          if (pel->is_relative) {
            fx = imgx + regB;
            fy = imgy + regC;
          } else {
            fx = regB;
            fy = regC;
          }

          up_in.pfx=pfx;
          up_in.pel=pel;
          up_in.channel=channel;
          up_in.ImgNum=ImgNum;
          up_in.fx=fx;
          up_in.fy=fy;
          regA = GetInterpolatedValueUP (&up_in, regA);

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
            regA = GetPixelValueSV (&rpn_in, xy, ImgNum, regA);
          } else {
            regA = ImageStat (pfx, ImgNum, WHICH_ATTR_CHAN, pel->img_attr_qual);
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
          regA = ExecuteFuncP (&rpn_in, regA, regB);
          break;
        }
        case fNull:
          break;
        case aDepth:
          regA = (fxFltType) GetImageDepth (img, pfx->exception);
          break;
        case aExtent:
          regA = (fxFltType) img->extent;
          break;
        case aKurtosis:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            regA = cs[WHICH_ATTR_CHAN].kurtosis;
          break;
        case aMaxima:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            regA = cs[WHICH_ATTR_CHAN].maxima;
          break;
        case aMean:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            regA = cs[WHICH_ATTR_CHAN].mean;
          break;
        case aMedian:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            regA = cs[WHICH_ATTR_CHAN].median;
          break;
        case aMinima:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            regA = cs[WHICH_ATTR_CHAN].minima;
          break;
        case aPage:
          break;
        case aPageX:
          regA = (fxFltType) img->page.x;
          break;
        case aPageY:
          regA = (fxFltType) img->page.y;
          break;
        case aPageWid:
          regA = (fxFltType) img->page.width;
          break;
        case aPageHt:
          regA = (fxFltType) img->page.height;
          break;
        case aPrintsize:
          break;
        case aPrintsizeX:
          regA = (fxFltType) MagickSafeReciprocal (img->resolution.x) * img->columns;
          break;
        case aPrintsizeY:
          regA = (fxFltType) MagickSafeReciprocal (img->resolution.y) * img->rows;
          break;
        case aQuality:
          regA = (fxFltType) img->quality;
          break;
        case aRes:
          break;
        case aResX:
          regA = (fxFltType) img->resolution.x;
          break;
        case aResY:
          regA = (fxFltType) img->resolution.y;
          break;
        case aSkewness:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            regA = cs[WHICH_ATTR_CHAN].skewness;
          break;
        case aStdDev:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            regA = cs[WHICH_ATTR_CHAN].standard_deviation;
          break;
        case aH: /* image->rows */
          regA = (fxFltType) img->rows;
          break;
        case aN: /* image list length */
          regA = (fxFltType) pfx->ImgListLen;
          break;
        case aT: /* image index in list */
          regA = (fxFltType) pfx->ImgNum;
          break;
        case aW: /* image->columns */
          regA = (fxFltType) img->columns;
          break;
        case aZ: /* image depth */
          regA = (fxFltType) GetImageDepth (img, pfx->exception);
          break;
        case aNull:
          break;
        case sHue: /* of conversion to HSL */
          regA = hue;
          break;
        case sIntensity:
          regA = GetIntensity (pfx, pfx->ImgNum, (double) imgx, (double) imgy);
          break;
        case sLightness: /* of conversion to HSL */
          regA = lightness;
          break;
        case sLuma: /* calculation */
        case sLuminance: /* as Luma */
          regA = QuantumScale * (0.212656 * (double) GetPixelRed (img,p) +
                                 0.715158 * (double) GetPixelGreen (img,p) +
                                 0.072186 * (double) GetPixelBlue (img,p));
          break;
        case sSaturation: /* from conversion to HSL */
          regA = saturation;
          break;
        case sA: /* alpha */
          regA = QuantumScale * (double) GetPixelAlpha (img, p);
          break;
        case sB: /* blue */
          regA = QuantumScale * (double) GetPixelBlue (img, p);
          break;
        case sC: /* red (ie cyan) */
          regA = QuantumScale * (double) GetPixelCyan (img, p);
          break;
        case sG: /* green */
          regA = QuantumScale * (double) GetPixelGreen (img, p);
          break;
        case sI: /* current x-coordinate */
          regA = (fxFltType) imgx;
          break;
        case sJ: /* current y-coordinate */
          regA = (fxFltType) imgy;
          break;
        case sK: /* black of CMYK */
          regA = QuantumScale * (double) GetPixelBlack (img, p);
          break;
        case sM: /* green (ie magenta) */
          regA = QuantumScale * (double) GetPixelGreen (img, p);
          break;
        case sO: /* alpha */
          regA = QuantumScale * (double) GetPixelAlpha (img, p);
          break;
        case sR:
          regA = QuantumScale * (double) GetPixelRed (img, p);
          break;
        case sY:
          regA = QuantumScale * (double) GetPixelYellow (img, p);
          break;
        case sNull:
          break;

        case rGoto:
          assert (pel->element_index >= 0);
          i = pel->element_index-1; /* -1 because 'for' loop will increment. */
          break;
        case rGotoChk:
          assert (pel->element_index >= 0);
          i = pel->element_index-1; /* -1 because 'for' loop will increment. */
          if (IsImageTTLExpired(img) != MagickFalse) {
            i = pfx->usedElements-1; /* Do no more opcodes. */
            (void) ThrowMagickException (pfx->exception, GetMagickModule(),
              ResourceLimitFatalError, "TimeLimitExceeded", "`%s'", img->filename);
          }
          break;
        case rIfZeroGoto:
          assert (pel->element_index >= 0);
          if (fabs((double) regA) < MagickEpsilon) i = pel->element_index-1;
          break;
        case rIfNotZeroGoto:
          assert (pel->element_index >= 0);
          if (fabs((double) regA) > MagickEpsilon) i = pel->element_index-1;
          break;
        case rCopyFrom:
          assert (pel->element_index >= 0);
          regA = pfxrt->UserSymVals[pel->element_index];
          break;
        case rCopyTo:
          assert (pel->element_index >= 0);
          pfxrt->UserSymVals[pel->element_index] = regA;
          break;
        case rZerStk:
          pfxrt->usedValStack = 0;
          break;
        case rNull:
          break;

        default:
          (void) ThrowMagickException (
            pfx->exception, GetMagickModule(), OptionError,
            "pel->oprNum", "%i '%s' not yet implemented",
            (int)pel->operator_index, OprStr(pel->operator_index));
          break;
    }
    if ((pel->do_push) && (!PushVal (pfx, pfxrt, regA, i)))
      break;
  }

  if (pfxrt->usedValStack > 0) regA = PopVal (pfx, pfxrt, 9999);

  *result = regA;

  if (NeedRelinq) cs = (ChannelStatistics *)RelinquishMagickMemory (cs);

  if (pfx->exception->severity >= ErrorException)
    return MagickFalse;

  if (pfxrt->usedValStack != 0) {
      (void) ThrowMagickException (
        pfx->exception, GetMagickModule(), OptionError,
        "ValStack not empty", "(%i)", pfxrt->usedValStack);
    return MagickFalse;
  }

  return MagickTrue;
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
