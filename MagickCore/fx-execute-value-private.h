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

  MagickCore private f/x image value lookups, RpnPixelInputs to
  GetImageZeroValueU; included by fx-execute-private.h only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_VALUE_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_VALUE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

typedef struct _RpnPixelInputs
{
  FxInfo
    *pfx;

  ElementT
    *pel;

  PixelChannel
    channel;

  ssize_t
    imgx,
    imgy;
} RpnPixelInputs;

static inline fxFltType ExecuteFuncP (const RpnPixelInputs * in, fxFltType regA,
  const fxFltType regB)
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

  /* 2 args are: x, y */
  fxFltType fx, fy;
  ssize_t ImgNum = pfx->ImgNum;
  if (pel->operator_index == fVP) ImgNum = 1;
  if (pel->is_relative) {
    fx = imgx + regA;
    fy = imgy + regB;
  } else {
    fx = regA;
    fy = regB;
  }
  if ((int) pel->channel_qual < 0) {
    if (IsHslChannelQualifier(pel->channel_qual) != MagickFalse) {
      const fxFltXYT fxy = { fx, fy };
      regA = GetHslFlt (pfx, ImgNum, &fxy, pel->channel_qual);
      return(regA);
    } else if (pel->channel_qual == INTENSITY_CHANNEL) {
      regA = GetIntensity (pfx, ImgNum, fx, fy);
      return(regA);
    }
  }

  {
    double v;

    if (! InterpolatePixelChannel (pfx->Images[ImgNum], pfx->Imgs[ImgNum].View,
                                   WHICH_NON_ATTR_CHAN, pfx->Images[ImgNum]->interpolate,
                                   (double) fx, (double) fy, &v, pfx->exception)
                                  )
    {
      (void) ThrowMagickException (
        pfx->exception, GetMagickModule(), OptionError,
        "fSP or fVP can't get interp", "%lu", (unsigned long) ImgNum);
      return(regA);
    }
    regA = v * (fxFltType)QuantumScale;
  }

  return(regA);
}

static inline fxFltType GetOtherImageValueU (const RpnPixelInputs * in,
  const fxImgXYT xy, const ssize_t ImgNum, fxFltType regA)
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

  /* We have non-zero ImgNum. */
  if (pel->img_attr_qual == aNull) {
    const Quantum * pv;
    if ((int) pel->channel_qual < 0) {
      if (IsHslChannelQualifier(pel->channel_qual) != MagickFalse)
      {
        regA = GetHslInt (pfx, ImgNum, &xy, pel->channel_qual);
        return(regA);
      } else if (pel->channel_qual == INTENSITY_CHANNEL)
      {
        regA = GetIntensity (pfx, ImgNum, (fxFltType) imgx, (fxFltType) imgy);
        return(regA);
      }
    }

    pv = GetCacheViewVirtualPixels (
           pfx->Imgs[ImgNum].View, imgx, imgy, 1,1, pfx->exception);
    if (!pv) {
      (void) ThrowMagickException (
        pfx->exception, GetMagickModule(), OptionError,
        "fU can't get cache", "%lu", (unsigned long) ImgNum);
      return(regA);
    }
    regA = QuantumScale * (double)
      pv[pfx->Images[ImgNum]->channel_map[WHICH_NON_ATTR_CHAN].offset];
  } else {
    regA = ImageStat (pfx, ImgNum, WHICH_ATTR_CHAN, pel->img_attr_qual);
  }
  return(regA);
}

typedef struct _RpnFirstImageInputs
{
  FxInfo
    *pfx;

  ElementT
    *pel;

  const Quantum
    *p;

  Image
    *pimg;

  PixelChannel
    channel;

  ssize_t
    imgx,
    imgy;
} RpnFirstImageInputs;

static inline fxFltType GetFirstImageValueU (const RpnFirstImageInputs * in,
  const ssize_t ImgNum, fxFltType regA)
{
  FxInfo
    *const pfx = in->pfx;

  ElementT
    *const pel = in->pel;

  const Quantum
    *const p = in->p;

  Image
    *const pimg = in->pimg;

  const PixelChannel
    channel = in->channel;

  const ssize_t
    imgx = in->imgx,
    imgy = in->imgy;

  if (pfx->ImgNum==0) {
    regA = QuantumScale * (double) p[pimg->channel_map[WHICH_NON_ATTR_CHAN].offset];
  } else {
    const Quantum * pv = GetCacheViewVirtualPixels (
                   pfx->Imgs[0].View, imgx, imgy, 1,1, pfx->exception);
    if (!pv) {
      (void) ThrowMagickException (
        pfx->exception, GetMagickModule(), OptionError,
        "fU can't get cache", "%lu", (unsigned long) ImgNum);
      return(regA);
    }
    regA = QuantumScale * (double) pv[pimg->channel_map[WHICH_NON_ATTR_CHAN].offset];
  }
  return(regA);
}

static inline fxFltType GetImageZeroValueU (const RpnFirstImageInputs * in,
  const fxImgXYT xy, const ssize_t ImgNum, fxFltType regA)
{
  FxInfo
    *const pfx = in->pfx;

  ElementT
    *const pel = in->pel;

  const Quantum
    *const p = in->p;

  Image
    *const pimg = in->pimg;

  const PixelChannel
    channel = in->channel;

  const ssize_t
    imgx = in->imgx,
    imgy = in->imgy;

  if (pel->img_attr_qual == aNull) {
    if ((int) pel->channel_qual < 0) {
      if (pel->channel_qual == NO_CHAN_QUAL || pel->channel_qual == THIS_CHANNEL) {
        RpnFirstImageInputs
          first_in;

        first_in.pfx=pfx;
        first_in.pel=pel;
        first_in.p=p;
        first_in.pimg=pimg;
        first_in.channel=channel;
        first_in.imgx=imgx;
        first_in.imgy=imgy;
        regA = GetFirstImageValueU (&first_in, ImgNum, regA);
      } else if (IsHslChannelQualifier(pel->channel_qual) != MagickFalse) {
        regA = GetHslInt (pfx, ImgNum, &xy, pel->channel_qual);
        return(regA);
      } else if (pel->channel_qual == INTENSITY_CHANNEL) {
        regA = GetIntensity (pfx, 0, (double) imgx, (double) imgy);
        return(regA);
      }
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
      regA = GetFirstImageValueU (&first_in, ImgNum, regA);
    }
  } else {
    /* we have an image attribute */
    regA = ImageStat (pfx, 0, WHICH_ATTR_CHAN, pel->img_attr_qual);
  }
  return(regA);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
