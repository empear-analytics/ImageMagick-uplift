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

  MagickCore private run-time execution of the f/x image attributes (the
  ImgAttrE opcodes aDepth to aNull: depth, extent, the channel statistics,
  page, print size, quality, resolution, h, n, t, w and z), one opcode of
  the translated program per call; included by fx-execute-private.h only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_ATTRIBUTE_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_ATTRIBUTE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static magick_attribute((__always_inline__)) inline void ExecuteRpnAttributeDepthToMaxima (
  const RpnElementInputs * in)
{
  FxInfo
    *const pfx = in->pfx;

  ElementT
    *const pel = in->pel;

  const PixelChannel
    channel = in->channel;

  Image
    *const img = in->img;

  ChannelStatistics
    *const cs = in->cs;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case aDepth:
          (*regA) = (fxFltType) GetImageDepth (img, pfx->exception);
          break;
        case aExtent:
          (*regA) = (fxFltType) img->extent;
          break;
        case aKurtosis:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].kurtosis;
          break;
        case aMaxima:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].maxima;
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnAttributeMeanToPage (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  const PixelChannel
    channel = in->channel;

  ChannelStatistics
    *const cs = in->cs;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case aMean:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].mean;
          break;
        case aMedian:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].median;
          break;
        case aMinima:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].minima;
          break;
        case aPage:
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnAttributePageToPrintsize (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  Image
    *const img = in->img;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case aPageX:
          (*regA) = (fxFltType) img->page.x;
          break;
        case aPageY:
          (*regA) = (fxFltType) img->page.y;
          break;
        case aPageWid:
          (*regA) = (fxFltType) img->page.width;
          break;
        case aPageHt:
          (*regA) = (fxFltType) img->page.height;
          break;
        case aPrintsize:
          break;
        case aPrintsizeX:
          (*regA) = (fxFltType) MagickSafeReciprocal (img->resolution.x) * img->columns;
          break;
        case aPrintsizeY:
          (*regA) = (fxFltType) MagickSafeReciprocal (img->resolution.y) * img->rows;
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnAttributeQualityToSkewness (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  const PixelChannel
    channel = in->channel;

  Image
    *const img = in->img;

  ChannelStatistics
    *const cs = in->cs;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case aQuality:
          (*regA) = (fxFltType) img->quality;
          break;
        case aRes:
          break;
        case aResX:
          (*regA) = (fxFltType) img->resolution.x;
          break;
        case aResY:
          (*regA) = (fxFltType) img->resolution.y;
          break;
        case aSkewness:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].skewness;
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnAttributeStdDevToZ (
  const RpnElementInputs * in)
{
  FxInfo
    *const pfx = in->pfx;

  ElementT
    *const pel = in->pel;

  const PixelChannel
    channel = in->channel;

  Image
    *const img = in->img;

  ChannelStatistics
    *const cs = in->cs;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case aStdDev:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].standard_deviation;
          break;
        case aH: /* image->rows */
          (*regA) = (fxFltType) img->rows;
          break;
        case aN: /* image list length */
          (*regA) = (fxFltType) pfx->ImgListLen;
          break;
        case aT: /* image index in list */
          (*regA) = (fxFltType) pfx->ImgNum;
          break;
        case aW: /* image->columns */
          (*regA) = (fxFltType) img->columns;
          break;
        case aZ: /* image depth */
          (*regA) = (fxFltType) GetImageDepth (img, pfx->exception);
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnAttribute (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  if (pel->operator_index < aMean)
    {
      ExecuteRpnAttributeDepthToMaxima (in);
      return;
    }

  if (pel->operator_index < aPageX)
    {
      ExecuteRpnAttributeMeanToPage (in);
      return;
    }

  if (pel->operator_index < aQuality)
    {
      ExecuteRpnAttributePageToPrintsize (in);
      return;
    }

  if (pel->operator_index < aStdDev)
    {
      ExecuteRpnAttributeQualityToSkewness (in);
      return;
    }

  if (pel->operator_index < aNull)
    {
      ExecuteRpnAttributeStdDevToZ (in);
      return;
    }

      switch (pel->operator_index) {
        case aNull:
          break;
    }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
