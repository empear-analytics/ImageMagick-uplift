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
  of CompositeChannelColor: CompositeChannelColorUndefinedToAlpha,
  CompositeChannelColorBlendToBlur, CompositeChannelColorAtop,
  CompositeChannelNodeAtop, CompositeChannelColorChangeMask,
  CompositeChannelColorColorBurn. composite-image.c includes this header only,
  directly after composite-channel-groups-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_UNDEFINED_TO_COLOR_BURN_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_UNDEFINED_TO_COLOR_BURN_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorUndefinedToAlpha(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickRealType
    Sa = authentic->Sa;

  const MagickRealType
    Sc = tile->Sc;

  switch (compose)
  {
    case AlphaCompositeOp:
    {
      (*pixel)=(double) QuantumRange*Sa;
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorBlendToBlur(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickRealType
    canvas_dissolve = row->canvas_dissolve,
    source_dissolve = row->source_dissolve;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dc = tile->Dc,
    Sc = tile->Sc;

  const double
    gamma = tile->gamma;

  switch (compose)
  {
    case BlendCompositeOp:
    {
      (*pixel)=gamma*(source_dissolve*Sa*Sc+canvas_dissolve*Da*Dc);
      break;
    }
    case BlurCompositeOp:
    {
      (*pixel)=Sc;
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorAtop(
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

  magick_unreferenced(row);

  (*pixel)=(double) QuantumRange*(Sca*Da+Dca*(1.0-Sa));
}

static void CompositeChannelNodeAtop(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == AtopCompositeOp)
    {
      CompositeChannelColorAtop(row,authentic,tile,pixel);
      return;
    }
  if (compose > AtopCompositeOp)
    {
      CompositeChannelColorBlendToBlur(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorUndefinedToAlpha(row,authentic,tile,pixel);
}

static void CompositeChannelColorChangeMask(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *magick_unused(authentic),
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const MagickRealType
    Dc = tile->Dc;

  magick_unreferenced(row);
  magick_unreferenced(authentic);

  (*pixel)=Dc;
}

static void CompositeChannelColorColorBurn(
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
  if (fabs(S) < MagickEpsilon)
    blend=0.0;
  else
    blend=MagickMin(1.0,MagickMax(0.0,1.0-(1.0-D)/S));
  (*pixel)=(double) QuantumRange*gamma*RoundToUnity(Sa*Da*blend+Sa*
    (1.0-Da)*S+Da*(1.0-Sa)*D);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
