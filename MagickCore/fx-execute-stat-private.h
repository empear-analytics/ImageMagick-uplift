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

  MagickCore private f/x image attribute lookups, ImageStatMinimaToPageWidth
  to ImageStat; included by fx-execute-private.h only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_STAT_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_STAT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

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

static inline fxFltType ImageStat (
  FxInfo * pfx, ssize_t ImgNum, PixelChannel channel, ImgAttrE ia)
{
  ChannelStatistics * cs = NULL;
  fxFltType ret = 0;
  MagickBooleanType NeedRelinq = MagickFalse;
  ImageStatInputs attr;

  if (ImgNum < 0)
    {
      (void) ThrowMagickException(pfx->exception,GetMagickModule(),
        OptionError,"NoSuchImage","%lu",(unsigned long) ImgNum);
      ImgNum=0;
    }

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
  if (NeedRelinq) cs = (ChannelStatistics *)RelinquishMagickMemory (cs);

  return ret;
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
