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

  MagickCore private f/x image attribute lookups, ImageStatInputs to
  ImageStatPageHeightToRes; included by fx-execute-private.h only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_STAT_ATTR_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_STAT_ATTR_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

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

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
