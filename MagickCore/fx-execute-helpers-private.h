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

  MagickCore private run-time helpers of the f/x expression engine: the
  value stack, image statistics, pixel and channel fetches and the operand
  arithmetic that ExecuteRPN calls; included by fx-execute-private.h only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_HELPERS_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_HELPERS_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline void TrimShortExpAt (FxInfo *pfx, const int c)
{
  char *p;

  p = strchr(pfx->ShortExp, c);
  if (p) (void) CopyMagickString(p, "...", 4);
}

  #define MaxLen 20

static inline void CopyShortExp (FxInfo *pfx, char *pExp)
{
  size_t slen;

  slen = CopyMagickString(pfx->ShortExp, pExp, MagickPathExtent);

  if (slen > MaxLen) {
    (void) CopyMagickString(pfx->ShortExp + MaxLen, "...", 4);
  }

  TrimShortExpAt(pfx, '\n');

  TrimShortExpAt(pfx, '\r');
}

static inline char * SetPtrShortExp (FxInfo *pfx, char *pExp, size_t len)
{
  *pfx->ShortExp = '\0';

  if (pExp && len) {
    CopyShortExp(pfx, pExp);
  }

  return pfx->ShortExp;
}

static inline const char * OprStr (int oprNum)
{
  const char * str;
  if      (oprNum < 0) str = "bad OprStr";
  else if (oprNum <= oNull) str = Operators[oprNum].str;
  else if (oprNum <= fNull) str = Functions[oprNum-(int) FirstFunc].str;
  else if (oprNum <= aNull) str = ImgAttrs[oprNum-(int) FirstImgAttr].str;
  else if (oprNum <= sNull) str = Symbols[oprNum-(int) FirstSym].str;
  else if (oprNum <= rNull) str = Controls[oprNum-(int) FirstCont].str;
  else {
    str = "bad OprStr";
  }
  return str;
}

static inline MagickBooleanType IsHslChannelQualifier(const PixelChannel chQual)
{
  return((chQual == HUE_CHANNEL || chQual == SAT_CHANNEL ||
    chQual == LIGHT_CHANNEL) ? MagickTrue : MagickFalse);
}

/*--------------------------------------------------------------------
   Run-time
*/

static inline ChannelStatistics *CollectOneImgStats (FxInfo * pfx, Image * img)
{
  int ch;
  ChannelStatistics * cs = GetImageStatistics (img, pfx->exception);
  /* Use RelinquishMagickMemory() somewhere. */

  if (cs == (ChannelStatistics *) NULL)
    return((ChannelStatistics *) NULL);

  for (ch=0; ch <= (int) MaxPixelChannels; ch++) {
    cs[ch].mean *= QuantumScale;
    cs[ch].median *= QuantumScale;
    cs[ch].maxima *= QuantumScale;
    cs[ch].minima *= QuantumScale;
    cs[ch].standard_deviation *= QuantumScale;
  }

  return cs;
}

static inline MagickBooleanType PushVal (FxInfo * pfx, fxRtT * pfxrt, fxFltType val, int addr)
{
  if (pfxrt->usedValStack >=pfxrt->numValStack) {
    (void) ThrowMagickException (
      pfx->exception, GetMagickModule(), OptionError,
      "ValStack overflow at addr=", "%i",
      addr);
    return MagickFalse;
  }

  pfxrt->ValStack[pfxrt->usedValStack++] = val;
  return MagickTrue;
}

static inline fxFltType PopVal (FxInfo * pfx, fxRtT * pfxrt, int addr)
{
  if (pfxrt->usedValStack <= 0) {
    (void) ThrowMagickException (
      pfx->exception, GetMagickModule(), OptionError,
      "ValStack underflow at addr=", "%i",
      addr);
    return (fxFltType) 0;
  }

  return pfxrt->ValStack[--pfxrt->usedValStack];
}

static inline PixelChannel CheckStatisticsChannel (FxInfo * pfx, PixelChannel channel)
{
  if ((channel < 0) || (channel > MaxPixelChannels))
    {
      (void) ThrowMagickException(pfx->exception,GetMagickModule(),
        OptionError,"NoSuchImageChannel","%i",channel);
      channel=(PixelChannel) 0;
    }
  return(channel);
}

typedef struct _ImageStatInputs
{
  FxInfo
    *pfx;

  ssize_t
    ImgNum;

  PixelChannel
    channel;

  ChannelStatistics
    *cs;

  ImgAttrE
    ia;
} ImageStatInputs;

static inline MagickBooleanType HasChannelStatistics(
  const ChannelStatistics *cs,const PixelChannel channel)
{
  return(((cs != (ChannelStatistics *) NULL) && (channel >= 0)) ?
    MagickTrue : MagickFalse);
}

static inline void ImageStatHToZ (const ImageStatInputs *attr, fxFltType *ret)
{
  FxInfo
    *const pfx = attr->pfx;

  const ssize_t
    ImgNum = attr->ImgNum;

  const ImgAttrE
    ia = attr->ia;

  switch (ia) {
    case aH:
      (*ret) = (fxFltType) pfx->Images[ImgNum]->rows;
      break;
    case aN:
      (*ret) = (fxFltType) pfx->ImgListLen;
      break;
    case aT: /* image index in list */
      (*ret) = (fxFltType) ImgNum;
      break;
    case aW:
      (*ret) = (fxFltType) pfx->Images[ImgNum]->columns;
      break;
    case aZ:
      (*ret) = (fxFltType) GetImageDepth (pfx->Images[ImgNum], pfx->exception);
      break;
    default:
      (void) ThrowMagickException (pfx->exception,GetMagickModule(),OptionError,
        "Unknown ia=","%i",ia);
  }
}

static inline void ImageStatResolutionToStdDev (const ImageStatInputs *attr, fxFltType *ret)
{
  FxInfo
    *const pfx = attr->pfx;

  const ssize_t
    ImgNum = attr->ImgNum;

  const PixelChannel
    channel = attr->channel;

  ChannelStatistics
    *const cs = attr->cs;

  const ImgAttrE
    ia = attr->ia;

  switch (ia) {
    case aResX:
      (*ret) = pfx->Images[ImgNum]->resolution.x;
      break;
    case aResY:
      (*ret) = pfx->Images[ImgNum]->resolution.y;
      break;
    case aSkewness:
      if (HasChannelStatistics(cs,channel) != MagickFalse)
        (*ret) = cs[channel].skewness;
      break;
    case aStdDev:
      if (HasChannelStatistics(cs,channel) != MagickFalse)
        (*ret) = cs[channel].standard_deviation;
      break;
    default:
      {
        ImageStatHToZ (attr, &(*ret));
        break;
      }
  }
}

static inline void ImageStatPageHeightToRes (const ImageStatInputs *attr, fxFltType *ret)
{
  FxInfo
    *const pfx = attr->pfx;

  const ssize_t
    ImgNum = attr->ImgNum;

  const ImgAttrE
    ia = attr->ia;

  switch (ia) {
    case aPageHt:
      (*ret) = (fxFltType) pfx->Images[ImgNum]->page.height;
      break;
    case aPrintsize:
      /* Do nothing */
      break;
    case aPrintsizeX:
      (*ret) = (fxFltType) MagickSafeReciprocal (pfx->Images[ImgNum]->resolution.x)
                        * pfx->Images[ImgNum]->columns;
      break;
    case aPrintsizeY:
      (*ret) = (fxFltType) MagickSafeReciprocal (pfx->Images[ImgNum]->resolution.y)
                        * pfx->Images[ImgNum]->rows;
      break;
    case aQuality:
      (*ret) = (fxFltType) pfx->Images[ImgNum]->quality;
      break;
    case aRes:
      /* Do nothing */
      break;
    default:
      {
        ImageStatResolutionToStdDev (attr, &(*ret));
        break;
      }
  }
}

static inline void ImageStatMinimaToPageWidth (const ImageStatInputs *attr, fxFltType *ret)
{
  FxInfo
    *const pfx = attr->pfx;

  const ssize_t
    ImgNum = attr->ImgNum;

  const PixelChannel
    channel = attr->channel;

  ChannelStatistics
    *const cs = attr->cs;

  const ImgAttrE
    ia = attr->ia;

  switch (ia) {
    case aMinima:
      if (HasChannelStatistics(cs,channel) != MagickFalse)
        (*ret) = cs[channel].minima;
      break;
    case aPage:
      /* Do nothing */
      break;
    case aPageX:
      (*ret) = (fxFltType) pfx->Images[ImgNum]->page.x;
      break;
    case aPageY:
      (*ret) = (fxFltType) pfx->Images[ImgNum]->page.y;
      break;
    case aPageWid:
      (*ret) = (fxFltType) pfx->Images[ImgNum]->page.width;
      break;
    default:
      {
        ImageStatPageHeightToRes (attr, &(*ret));
        break;
      }
  }
}

static inline void ImageStatMaximaToMedian (const ImageStatInputs *attr, fxFltType *ret)
{
  const PixelChannel
    channel = attr->channel;

  ChannelStatistics
    *const cs = attr->cs;

  const ImgAttrE
    ia = attr->ia;

  switch (ia) {
    case aMaxima:
      if (HasChannelStatistics(cs,channel) != MagickFalse)
        (*ret) = cs[channel].maxima;
      break;
    case aMean:
      if (HasChannelStatistics(cs,channel) != MagickFalse)
        (*ret) = cs[channel].mean;
      break;
    case aMedian:
      if (HasChannelStatistics(cs,channel) != MagickFalse)
        (*ret) = cs[channel].median;
      break;
    default:
      {
        ImageStatMinimaToPageWidth (attr, &(*ret));
        break;
      }
  }
}

static inline void ImageStatKurtosis (const ImageStatInputs *attr, fxFltType *ret)
{
  const PixelChannel
    channel = attr->channel;

  ChannelStatistics
    *const cs = attr->cs;

  const ImgAttrE
    ia = attr->ia;

  switch (ia) {
    case aKurtosis:
      if (HasChannelStatistics(cs,channel) != MagickFalse)
        (*ret) = cs[channel].kurtosis;
      break;
    default:
      {
        ImageStatMaximaToMedian (attr, &(*ret));
        break;
      }
  }
}

static inline ssize_t CheckImageStatImgNum (FxInfo * pfx, ssize_t ImgNum)
{
  if (ImgNum < 0)
    {
      (void) ThrowMagickException(pfx->exception,GetMagickModule(),
        OptionError,"NoSuchImage","%lu",(unsigned long) ImgNum);
      ImgNum=0;
    }
  return(ImgNum);
}

static inline void ReleaseImageStatStatistics (
  const MagickBooleanType NeedRelinq, ChannelStatistics * cs)
{
  if (NeedRelinq) cs = (ChannelStatistics *)RelinquishMagickMemory (cs);
}

static inline fxFltType ImageStat (
  FxInfo * pfx, ssize_t ImgNum, PixelChannel channel, ImgAttrE ia)
{
  ChannelStatistics * cs = NULL;
  fxFltType ret = 0;
  MagickBooleanType NeedRelinq = MagickFalse;
  ImageStatInputs attr;

  ImgNum=CheckImageStatImgNum (pfx, ImgNum);

  if (pfx->GotStats) {
    channel=CheckStatisticsChannel (pfx, channel);
    cs = pfx->statistics[ImgNum];
  } else if (pfx->NeedStats) {
    /* If we need more than one statistic per pixel, this is inefficient. */
    channel=CheckStatisticsChannel (pfx, channel);
    cs = CollectOneImgStats (pfx, pfx->Images[ImgNum]);
    NeedRelinq = MagickTrue;
  }

  attr.pfx=pfx;
  attr.ImgNum=ImgNum;
  attr.channel=channel;
  attr.cs=cs;
  attr.ia=ia;
  switch (ia) {
    case aDepth:
      ret = (fxFltType) GetImageDepth (pfx->Images[ImgNum], pfx->exception);
      break;
    case aExtent:
      ret = (fxFltType) GetBlobSize (pfx->image);
      break;
    default:
      {
        ImageStatKurtosis (&attr, &ret);
        break;
      }
  }
  ReleaseImageStatStatistics (NeedRelinq, cs);

  return ret;
}

static inline fxFltType FxGcd (fxFltType x, fxFltType y, const size_t depth)
{
#define FxMaxFunctionDepth  200

  if (x < y)
    return (FxGcd (y, x, depth+1));
  if ((fabs((double) y) < 0.001) || (depth >= FxMaxFunctionDepth))
    return (x);
  return (FxGcd (y, x-y*floor((double) (x/y)), depth+1));
}

static inline ssize_t WrapImgNum (FxInfo * pfx, ssize_t i)
{
  if (i < 0) i += (ssize_t) pfx->ImgListLen;
  return(i);
}

static inline ssize_t ChkImgNum (FxInfo * pfx, fxFltType f)
/* Returns -1 if f is too large. */
{
  ssize_t i = (ssize_t) floor ((double) f + 0.5);
  i = WrapImgNum (pfx, i);
  if (i < 0 || i >= (ssize_t) pfx->ImgListLen) {
    (void) ThrowMagickException (
      pfx->exception, GetMagickModule(), OptionError,
      "ImgNum", "%lu bad for ImgListLen %lu",
      (unsigned long) i, (unsigned long) pfx->ImgListLen);
    i = -1;
  }
  return i;
}

#define WHICH_ATTR_CHAN \
  (pel->channel_qual == NO_CHAN_QUAL) ? CompositePixelChannel : \
  (pel->channel_qual == THIS_CHANNEL) ? channel : pel->channel_qual

#define WHICH_NON_ATTR_CHAN \
  (pel->channel_qual == NO_CHAN_QUAL || \
   pel->channel_qual == THIS_CHANNEL || \
   pel->channel_qual == CompositePixelChannel \
  ) ? (channel == CompositePixelChannel ? RedPixelChannel: channel) \
    : pel->channel_qual

static inline fxFltType SelectHslComponent (const PixelChannel channel,
  const double hue, const double saturation, const double lightness)
{
  if (channel == HUE_CHANNEL)   return hue;
  if (channel == SAT_CHANNEL)   return saturation;
  if (channel == LIGHT_CHANNEL) return lightness;

  return 0.0;
}

static inline fxFltType GetHslFlt (FxInfo * pfx, ssize_t ImgNum, const fxFltXYT * fxy,
  PixelChannel channel)
{
  const fxFltType fx = fxy->fx;
  const fxFltType fy = fxy->fy;
  Image * img = pfx->Images[ImgNum];

  double red, green, blue;
  double hue=0, saturation=0, lightness=0;

  MagickBooleanType okay = MagickTrue;
  if(!InterpolatePixelChannel (img, pfx->Imgs[ImgNum].View, RedPixelChannel, img->interpolate,
    (double) fx, (double) fy, &red, pfx->exception)) okay = MagickFalse;
  if(!InterpolatePixelChannel (img, pfx->Imgs[ImgNum].View, GreenPixelChannel, img->interpolate,
    (double) fx, (double) fy, &green, pfx->exception)) okay = MagickFalse;
  if(!InterpolatePixelChannel (img, pfx->Imgs[ImgNum].View, BluePixelChannel, img->interpolate,
    (double) fx, (double) fy, &blue, pfx->exception)) okay = MagickFalse;

  if (!okay)
    (void) ThrowMagickException (
      pfx->exception, GetMagickModule(), OptionError,
      "GetHslFlt failure", "%lu %g,%g %i", (unsigned long) ImgNum,
      (double) fx, (double) fy, channel);

  ConvertRGBToHSL (
    red, green, blue,
    &hue, &saturation, &lightness);

  return(SelectHslComponent (channel, hue, saturation, lightness));
}

static inline fxFltType GetHslInt (FxInfo * pfx, ssize_t ImgNum, const fxImgXYT * xy, PixelChannel channel)
{
  const ssize_t imgx = xy->imgx;
  const ssize_t imgy = xy->imgy;
  Image * img = pfx->Images[ImgNum];

  double hue=0, saturation=0, lightness=0;

  const Quantum * p = GetCacheViewVirtualPixels (pfx->Imgs[ImgNum].View, imgx, imgy, 1, 1, pfx->exception);
  if (p == (const Quantum *) NULL)
    {
      (void) ThrowMagickException (pfx->exception,GetMagickModule(),
        OptionError,"GetHslInt failure","%lu %li,%li %i",(unsigned long) ImgNum,
        (long) imgx,(long) imgy,channel);
      return(0.0);
    }

  ConvertRGBToHSL (
    GetPixelRed (img, p), GetPixelGreen (img, p), GetPixelBlue (img, p),
    &hue, &saturation, &lightness);

  if (channel == HUE_CHANNEL)   return hue;
  if (channel == SAT_CHANNEL)   return saturation;
  if (channel == LIGHT_CHANNEL) return lightness;

  return 0.0;
}

static inline fxFltType GetIntensity (FxInfo * pfx, ssize_t ImgNum, const fxFltType fx, const fxFltType fy)
{
  Quantum
    quantum_pixel[MaxPixelChannels];

  PixelInfo
    pixelinf;

  Image * img = pfx->Images[ImgNum];

  (void) GetPixelInfo (img, &pixelinf);

  if (!InterpolatePixelInfo (img, pfx->Imgs[ImgNum].View, img->interpolate,
              (double) fx, (double) fy, &pixelinf, pfx->exception))
  {
    (void) ThrowMagickException (
      pfx->exception, GetMagickModule(), OptionError,
      "GetIntensity failure", "%lu %g,%g", (unsigned long) ImgNum,
      (double) fx, (double) fy);
  }

  SetPixelViaPixelInfo (img, &pixelinf, quantum_pixel);
  return QuantumScale * GetPixelIntensity (img, quantum_pixel);
}

static inline fxFltType GetColourConstantValue (ElementT * pel,
  const PixelChannel channel)
{
  fxFltType
    regA;

  switch (channel) { default:
    case (PixelChannel) 0:
      regA = pel->val;
      break;
    case (PixelChannel) 1:
      regA = pel->val1;
      break;
    case (PixelChannel) 2:
      regA = pel->val2;
      break;
  }
  return(regA);
}

static inline fxFltType GetElementValue (ElementT * pel, const PixelChannel channel)
{
  fxFltType
    regA;

  if (pel->type == etColourConstant) {
    regA = GetColourConstantValue (pel, channel);
  } else {
    regA = pel->val;
  }
  return(regA);
}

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

static inline ssize_t SelectFuncPImgNum (ElementT * pel, ssize_t ImgNum)
{
  if (pel->operator_index == fVP) ImgNum = 1;
  return(ImgNum);
}

typedef struct _FuncPPointInputs
{
  ElementT
    *pel;

  ssize_t
    imgx,
    imgy;

  fxFltType
    regA,
    regB;
} FuncPPointInputs;

static inline void SetFuncPPoint (const FuncPPointInputs * point,
  fxFltType *fx, fxFltType *fy)
{
  ElementT
    *const pel = point->pel;

  const ssize_t
    imgx = point->imgx,
    imgy = point->imgy;

  const fxFltType
    regA = point->regA,
    regB = point->regB;

  if (pel->is_relative) {
    (*fx) = imgx + regA;
    (*fy) = imgy + regB;
  } else {
    (*fx) = regA;
    (*fy) = regB;
  }
}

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
  ImgNum = SelectFuncPImgNum (pel, ImgNum);
  {
    const FuncPPointInputs
      point = { pel, imgx, imgy, regA, regB };

    SetFuncPPoint (&point, &fx, &fy);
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

static inline fxFltType GetImageZeroCacheValueU0 (const RpnPixelInputs * in,
  Image * pimg, fxFltType regA)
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

  const Quantum * pv = GetCacheViewVirtualPixels (
                 pfx->Imgs[0].View, imgx, imgy, 1,1, pfx->exception);
  if (!pv) {
    (void) ThrowMagickException (
      pfx->exception, GetMagickModule(), OptionError,
      "fU0 can't get cache", "%i", 0);
    return(regA);
  }
  regA = QuantumScale * (double) pv[pimg->channel_map[WHICH_NON_ATTR_CHAN].offset];
  return(regA);
}

static inline fxFltType GetPixelValueSV (const RpnPixelInputs * in,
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

  const Quantum * pv = GetCacheViewVirtualPixels (
                         pfx->Imgs[ImgNum].View, imgx, imgy, 1,1, pfx->exception);
  if (!pv) {
    (void) ThrowMagickException (
      pfx->exception, GetMagickModule(), OptionError,
      "fV can't get cache", "%lu", (unsigned long) ImgNum);
    return(regA);
  }

  if ((int) pel->channel_qual < 0) {
    if (IsHslChannelQualifier(pel->channel_qual) != MagickFalse) {
      regA = GetHslInt (pfx, ImgNum, &xy, pel->channel_qual);
      return(regA);
    } else if (pel->channel_qual == INTENSITY_CHANNEL) {
      regA = GetIntensity (pfx, ImgNum, (double) imgx, (double) imgy);
      return(regA);
    }
  }

  regA = QuantumScale * (double)
    pv[pfx->Images[ImgNum]->channel_map[WHICH_NON_ATTR_CHAN].offset];
  return(regA);
}

static inline fxFltType GetImageZeroValueU0 (const RpnFirstImageInputs * in,
  fxFltType regA)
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

  RpnPixelInputs
    rpn_in;

  if (pfx->ImgNum==0) {
    regA = QuantumScale * (double) p[pimg->channel_map[WHICH_NON_ATTR_CHAN].offset];
  } else {
    rpn_in.pfx=pfx;
    rpn_in.pel=pel;
    rpn_in.channel=channel;
    rpn_in.imgx=imgx;
    rpn_in.imgy=imgy;
    regA = GetImageZeroCacheValueU0 (&rpn_in, pimg, regA);
  }
  return(regA);
}

static inline fxFltType GetQualifiedValueU0 (const RpnFirstImageInputs * in,
  const fxImgXYT xy, fxFltType regA)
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
    regA = GetImageZeroValueU0 (&first_in, regA);
  } else if (IsHslChannelQualifier(pel->channel_qual) != MagickFalse) {
    regA = GetHslInt (pfx, 0, &xy, pel->channel_qual);
    return(regA);
  } else if (pel->channel_qual == INTENSITY_CHANNEL) {
    regA = GetIntensity (pfx, 0, (fxFltType) imgx, (fxFltType) imgy);
  }
  return(regA);
}

typedef struct _RpnInterpInputs
{
  FxInfo
    *pfx;

  ElementT
    *pel;

  PixelChannel
    channel;

  ssize_t
    ImgNum;

  fxFltType
    fx,
    fy;
} RpnInterpInputs;

static inline fxFltType GetInterpolatedValueUP (const RpnInterpInputs * in,
  fxFltType regA)
{
  FxInfo
    *const pfx = in->pfx;

  ElementT
    *const pel = in->pel;

  const PixelChannel
    channel = in->channel;

  const ssize_t
    ImgNum = in->ImgNum;

  const fxFltType
    fx = in->fx,
    fy = in->fy;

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
    Image * imUP = pfx->Images[ImgNum];
    if (! InterpolatePixelChannel (imUP, pfx->Imgs[ImgNum].View, WHICH_NON_ATTR_CHAN,
            imUP->interpolate, (double) fx, (double) fy, &v, pfx->exception))
    {
      (void) ThrowMagickException (
        pfx->exception, GetMagickModule(), OptionError,
        "fUP can't get interpolate", "%lu", (unsigned long) ImgNum);
      return(regA);
    }
    regA = v * QuantumScale;
  }

  return(regA);
}

static inline void CheckRunTimeAddress (FxInfo * pfx, const int i)
{
  if (i < 0) {
    (void) ThrowMagickException (
      pfx->exception, GetMagickModule(), OptionError,
      "Bad run-time address", "%i", i);
  }
}

typedef struct _PopInputs
{
  FxInfo
    *pfx;

  fxRtT
    *pfxrt;

  ElementT
    *pel;

  int
    i;
} PopInputs;

typedef struct _PopTargets
{
  fxFltType
    *regA,
    *regB,
    *regC,
    *regD,
    *regE;
} PopTargets;

static inline void PopArguments (const PopInputs * pop, const PopTargets * targets)
{
  FxInfo
    *const pfx = pop->pfx;

  fxRtT
    *const pfxrt = pop->pfxrt;

  ElementT
    *const pel = pop->pel;

  const int
    i = pop->i;

  fxFltType
    *const regA = targets->regA,
    *const regB = targets->regB,
    *const regC = targets->regC,
    *const regD = targets->regD,
    *const regE = targets->regE;

  switch (pel->number_args) {
      case 0:
        break;
      case 1:
        (*regA) = PopVal (pfx, pfxrt, i);
        break;
      case 2:
        (*regB) = PopVal (pfx, pfxrt, i);
        (*regA) = PopVal (pfx, pfxrt, i);
        break;
      case 3:
        (*regC) = PopVal (pfx, pfxrt, i);
        (*regB) = PopVal (pfx, pfxrt, i);
        (*regA) = PopVal (pfx, pfxrt, i);
        break;
      case 4:
        (*regD) = PopVal (pfx, pfxrt, i);
        (*regC) = PopVal (pfx, pfxrt, i);
        (*regB) = PopVal (pfx, pfxrt, i);
        (*regA) = PopVal (pfx, pfxrt, i);
        break;
      case 5:
        (*regE) = PopVal (pfx, pfxrt, i);
        (*regD) = PopVal (pfx, pfxrt, i);
        (*regC) = PopVal (pfx, pfxrt, i);
        (*regB) = PopVal (pfx, pfxrt, i);
        (*regA) = PopVal (pfx, pfxrt, i);
        break;
      default:
        (void) ThrowMagickException (
          pfx->exception, GetMagickModule(), OptionError,
          "Too many args:", "%i", pel->number_args);
        break;
    }
}

static inline MagickBooleanType IsAttrStatisticsChannel(
  const ChannelStatistics *cs,const PixelChannel channel)
{
  return(((cs != (ChannelStatistics *) NULL) && (channel > 0)) ?
    MagickTrue : MagickFalse);
}

static inline fxFltType GetFxModValue (fxFltType regA, fxFltType regB)
{
          if (regB == 0) {
            regA = 0;
          } else {
            regA = regA - floor((double) (regA/regB))*regB;
          }
  return(regA);
}

static inline fxFltType GetFxClampValue (fxFltType regA)
{
          if (regA < 0) regA = 0.0;
          else if (regA > 1.0) regA = 1.0;
  return(regA);
}

static inline fxFltType GetFxTruncValue (fxFltType regA)
{
          if (regA >= 0) regA = floor ((double) regA);
          else regA = ceil ((double) regA);
  return(regA);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
