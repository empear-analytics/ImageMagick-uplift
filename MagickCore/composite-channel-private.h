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

  MagickCore private composite channel color methods.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelRangeUndefinedToDivideDst(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= ColorizeCompositeOp)
    {
      CompositeChannelRangeUndefinedToColorize(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelRangeCopyBlackToDivideDst(row,authentic,tile,pixel);
}

static void CompositeChannelRangeDivideSrcToDivide(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= HardMixCompositeOp)
    {
      CompositeChannelRangeDivideSrcToHardMix(row,authentic,tile,pixel);
      return;
    }
  if (compose <= LuminizeCompositeOp)
    {
      CompositeChannelRangeHueToLuminize(row,authentic,tile,pixel);
      return;
    }
  if (compose <= MultiplyCompositeOp)
    {
      CompositeChannelRangeMathematicsToMultiply(row,authentic,tile,pixel);
      return;
    }
  if (compose <= SaturateCompositeOp)
    {
      CompositeChannelRangeNoToSaturate(row,authentic,tile,pixel);
      return;
    }
  if (compose <= ThresholdCompositeOp)
    {
      CompositeChannelRangeScreenToThreshold(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelRangeVividLightToDivide(row,authentic,tile,pixel);
}

static void CompositeChannelColor(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= DivideDstCompositeOp)
    {
      CompositeChannelRangeUndefinedToDivideDst(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelRangeDivideSrcToDivide(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
