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

  MagickCore private composite channel color methods, part of the pivot tree
  of CompositeChannelColor: CompositeChannelColorThreshold,
  CompositeChannelNodeThreshold, CompositeChannelColorInterpolate,
  CompositeChannelColorFreeze, CompositeChannelNodeFreeze. composite-image.c
  includes this header only, directly after
  composite-channel-pin-light-to-stereo-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_THRESHOLD_TO_INTERPOLATE_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_THRESHOLD_TO_INTERPOLATE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorThreshold(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickRealType
    amount = row->amount,
    threshold = row->threshold;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dca = tile->Dca,
    Sca = tile->Sca;

  MagickRealType
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  S=(Sa > 0.0) ? (Sca/Sa) : 0.0;
  D=(Da > 0.0) ? (Dca/Da) : 0.0;
  if (fabs(2.0*(S-D)) < threshold)
    blend=D;
  else
    blend=D+(S-D)*amount;
  (*pixel)=(double) QuantumRange*(Sa*Da*RoundToUnity(blend)+Sca*
    (1.0-Da)+Dca*(1.0-Sa));
}

static void CompositeChannelNodeThreshold(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == ThresholdCompositeOp)
    {
      CompositeChannelColorThreshold(row,authentic,tile,pixel);
      return;
    }
  if (compose > ThresholdCompositeOp)
    {
      CompositeChannelColorVividLightToStereo(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorSrcOver(row,authentic,tile,pixel);
}

static void CompositeChannelColorInterpolate(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *magick_unused(authentic),
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const MagickRealType
    Dca = tile->Dca,
    Sca = tile->Sca;

  magick_unreferenced(row);
  magick_unreferenced(authentic);

  (*pixel)=(double) QuantumRange*(0.5-0.25*cos(MagickPI*Sca)-0.25*
    cos(MagickPI*Dca));
}

static void CompositeChannelColorFreeze(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *magick_unused(authentic),
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const MagickRealType
    Dca = tile->Dca,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  MagickRealType
    blend = 0.0;

  magick_unreferenced(row);
  magick_unreferenced(authentic);

  if (Dca != 0.0)
    blend=1.0-(1.0-Sca)*(1.0-Sca)/Dca;
  else
    blend=0.0;
  (*pixel)=(double) QuantumRange*gamma*RoundToUnity(blend);
}

static void CompositeChannelNodeFreeze(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == FreezeCompositeOp)
    {
      CompositeChannelColorFreeze(row,authentic,tile,pixel);
      return;
    }
  if (compose > FreezeCompositeOp)
    {
      CompositeChannelColorInterpolate(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeThreshold(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
