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
  of CompositeChannelColor: CompositeChannelColorReplace,
  CompositeChannelNodeReplace, CompositeChannelColorPinLight,
  CompositeChannelNodePinLight, CompositeChannelColorSrcOver,
  CompositeChannelColorVividLightToStereo. composite-image.c includes this
  header only, directly after
  composite-channel-soft-light-to-src-in-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_PIN_LIGHT_TO_STEREO_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_PIN_LIGHT_TO_STEREO_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorReplace(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *magick_unused(authentic),
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const MagickRealType
    Sca = tile->Sca;

  magick_unreferenced(row);
  magick_unreferenced(authentic);

  (*pixel)=(double) QuantumRange*Sca;
}

static void CompositeChannelNodeReplace(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == ReplaceCompositeOp)
    {
      CompositeChannelColorReplace(row,authentic,tile,pixel);
      return;
    }
  if (compose > ReplaceCompositeOp)
    {
      CompositeChannelNodeSrc(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorPlus(row,authentic,tile,pixel);
}

static void CompositeChannelColorPinLight(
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
    Adobe Pin Light (colors in [0,1]):

      if (Cs <= 0.5)
        f = min(Cd, 2*Cs);
      else
        f = max(Cd, 2*Cs - 1);
  */
  D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
  S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
  if (S <= 0.5)
    blend=MagickMin(D,2.0*S);
  else
    blend=MagickMax(D,2.0*S-1.0);
  (*pixel)=(double) QuantumRange*gamma*RoundToUnity(Sa*Da*blend+Sca*
    (1.0-Da)+Dca*(1.0-Sa));
}

static void CompositeChannelNodePinLight(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == PinLightCompositeOp)
    {
      CompositeChannelColorPinLight(row,authentic,tile,pixel);
      return;
    }
  if (compose > PinLightCompositeOp)
    {
      CompositeChannelNodeReplace(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeOverlay(row,authentic,tile,pixel);
}

static void CompositeChannelColorSrcOver(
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

  magick_unreferenced(row);

  if ((Sa+Da*(1.0-Sa)) <= MagickEpsilon)
    (*pixel)=0.0;
  else
    (*pixel)=(double) QuantumRange*gamma*((Sca+Dca*(1.0-Sa))/
      (Sa+Da*(1.0-Sa)));
}

static void CompositeChannelColorVividLightToStereo(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  Image
    *const source_image = row->source_image;

  const CompositeOperator
    compose = row->compose;

  const Quantum
    *const p = authentic->p;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const PixelChannel
    channel = tile->channel;

  const MagickRealType
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  MagickRealType
    blend = 0.0;

  switch (compose)
  {
    case StereoCompositeOp:
    {
      if (channel == RedPixelChannel)
        (*pixel)=(MagickRealType) GetPixelRed(source_image,p);
      break;
    }
    case VividLightCompositeOp:
    {
      if ((fabs((double) Sa) < MagickEpsilon) ||
          (fabs((double) Da) < MagickEpsilon))
        {
          (*pixel)=(double) QuantumRange*gamma*(Sa*Da+Sca*(1.0-Da)+Dca*
            (1.0-Sa));
          break;
        }
      blend=GetVividLightBlend(Sa,Sca,Da,Dca);
      (*pixel)=(double) QuantumRange*gamma*(Sa*Da*RoundToUnity(blend)+Sca*
        (1.0-Da)+Dca*(1.0-Sa));
      break;
    }
    case XorCompositeOp:
    {
      (*pixel)=(double) QuantumRange*(Sca*(1.0-Da)+Dca*(1.0-Sa));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
