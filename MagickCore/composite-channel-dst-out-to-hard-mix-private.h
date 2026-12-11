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
  of CompositeChannelColor: CompositeChannelColorDstOut,
  CompositeChannelNodeDstOut, CompositeChannelColorHardMix,
  CompositeChannelColorHardLight, CompositeChannelNodeHardLight.
  composite-image.c includes this header only, directly after
  composite-channel-divide-src-to-dst-over-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_DST_OUT_TO_HARD_MIX_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_DST_OUT_TO_HARD_MIX_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorDstOut(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickRealType
    Sa = authentic->Sa;

  const MagickRealType
    Dca = tile->Dca;

  const double
    gamma = tile->gamma;

  magick_unreferenced(row);

  (*pixel)=(double) QuantumRange*gamma*(Dca*(1.0-Sa));
}

static void CompositeChannelNodeDstOut(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == DstOutCompositeOp)
    {
      CompositeChannelColorDstOut(row,authentic,tile,pixel);
      return;
    }
  if (compose > DstOutCompositeOp)
    {
      CompositeChannelColorDstOver(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorDstIn(row,authentic,tile,pixel);
}

static void CompositeChannelColorHardMix(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dca = tile->Dca,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  MagickRealType
    D = 0.0,
    S = 0.0;

  double
    hardmix,
    vivid;

  magick_unreferenced(row);

  S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
  D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
  vivid=GetHardMixVivid(S,D);
  hardmix=(vivid < 0.5) ? 0.0 : 1.0;
  (*pixel)=(double) QuantumRange*gamma*RoundToUnity(Sa*Da*hardmix+Sca*
    (1.0-Da)+Dca*(1.0-Sa));
}

static void CompositeChannelColorHardLight(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dca = tile->Dca,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  MagickRealType
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  magick_unreferenced(row);

  D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
  S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
  if (S <= 0.5)
    blend=2.0*S*D;
  else
    blend=1.0-2.0*(1.0-S)*(1.0-D);
  (*pixel)=(double) QuantumRange*gamma*RoundToUnity((1.0-Da)*Sca+
    (1.0-Sa)*Dca+blend*Sa*Da);
}

static void CompositeChannelNodeHardLight(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose > HardLightCompositeOp)
    {
      CompositeChannelColorHardMix(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorHardLight(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
