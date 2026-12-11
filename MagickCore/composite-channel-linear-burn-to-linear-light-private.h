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
  of CompositeChannelColor: CompositeChannelColorLinearLight,
  CompositeChannelNodeLinearLight, CompositeChannelColorLinearBurn,
  CompositeChannelNodeLinearBurn. composite-image.c includes this header only,
  directly after composite-channel-lighten-to-luminize-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_LINEAR_BURN_TO_LINEAR_LIGHT_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_LINEAR_BURN_TO_LINEAR_LIGHT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorLinearLight(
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

  /*
    Linear Light (Adobe standard):
      f(Sc, Dc) = Dc + 2*Sc - 1
    Applied in linear (HDRI) space with clamping.
  */
  S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
  D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
  blend=RoundToUnity(D+2.0*S-1.0);
  (*pixel)=(double) QuantumRange*gamma*RoundToUnity(Sa*Da*blend+Sca*
    (1.0-Da)+Dca*(1.0-Sa));
}

static void CompositeChannelNodeLinearLight(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == LinearLightCompositeOp)
    {
      CompositeChannelColorLinearLight(row,authentic,tile,pixel);
      return;
    }
  if (compose > LinearLightCompositeOp)
    {
      CompositeChannelColorLuminize(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorLinearDodge(row,authentic,tile,pixel);
}

static void CompositeChannelColorLinearBurn(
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

  MagickRealType
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  magick_unreferenced(row);

  /*
    LinearBurn: as defined by Abode Photoshop, according to
    http://www.simplefilter.de/en/basics/mixmods.html is:

      f(Sc,Dc) = Sc + Dc - 1
  */
  S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
  D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
  blend=RoundToUnity(S+D-1.0);
  (*pixel)=(double) QuantumRange*RoundToUnity(Sa*Da*blend+Sca*(1.0-Da)+
    Dca*(1.0-Sa));
}

static void CompositeChannelNodeLinearBurn(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == LinearBurnCompositeOp)
    {
      CompositeChannelColorLinearBurn(row,authentic,tile,pixel);
      return;
    }
  if (compose > LinearBurnCompositeOp)
    {
      CompositeChannelNodeLinearLight(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeLighten(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
