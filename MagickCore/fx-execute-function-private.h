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

#include "MagickCore/fx-execute-function-abs-to-ceil-private.h"

#include "MagickCore/fx-execute-function-channel-to-int-private.h"

#include "MagickCore/fx-execute-function-isnan-to-trunc-private.h"

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionDoToU (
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

  const fxImgXYT
    xy = in->xy;

  const Quantum
    *const p = in->p;

  fxFltType
    *const regA = in->regA;

  RpnPixelInputs
    rpn_in;

      switch (pel->operator_index) {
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
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionU0 (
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

  const fxImgXYT
    xy = in->xy;

  const Quantum
    *const p = in->p;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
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
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionUPToV (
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

  const fxImgXYT
    xy = in->xy;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB,
    *const regC = in->regC;

  RpnPixelInputs
    rpn_in;

      switch (pel->operator_index) {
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
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunctionPToNull (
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

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

  RpnPixelInputs
    rpn_in;

      switch (pel->operator_index) {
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

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunction (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  if (pel->operator_index < fChannel)
    {
      ExecuteRpnFunctionAbsToCeil (in);
      return;
    }

  if (pel->operator_index < fIsnan)
    {
      ExecuteRpnFunctionChannelToInt (in);
      return;
    }

  if (pel->operator_index < fDo)
    {
      ExecuteRpnFunctionIsnanToTrunc (in);
      return;
    }

  if (pel->operator_index < fU0)
    {
      ExecuteRpnFunctionDoToU (in);
      return;
    }

  if (pel->operator_index < fUP)
    {
      ExecuteRpnFunctionU0 (in);
      return;
    }

  if (pel->operator_index < fP)
    {
      ExecuteRpnFunctionUPToV (in);
      return;
    }

  ExecuteRpnFunctionPToNull (in);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
