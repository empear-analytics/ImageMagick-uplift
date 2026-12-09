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

  MagickCore private composite channel color methods:
  CompositeChannelRangeDisplaceToHardMix, which CompositeChannelColor reaches
  for the operators from DisplaceCompositeOp to HardMixCompositeOp, and the
  selections it calls for each run of them. composite-image.c includes this
  header only, directly after
  composite-channel-copy-black-to-difference-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_DISPLACE_TO_HARD_MIX_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_DISPLACE_TO_HARD_MIX_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorDisplaceToDivideDst(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickRealType
    canvas_dissolve = row->canvas_dissolve,
    source_dissolve = row->source_dissolve;

  const MagickBooleanType
    compose_sync = row->compose_sync;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dc = tile->Dc,
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  switch (compose)
  {
    case DisplaceCompositeOp:
    case DistortCompositeOp:
    {
      (*pixel)=Sc;
      break;
    }
    case DissolveCompositeOp:
    {
      (*pixel)=gamma*(source_dissolve*Sa*Sc-source_dissolve*Sa*
        canvas_dissolve*Da*Dc+canvas_dissolve*Da*Dc);
      break;
    }
    case DivideDstCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
          (*pixel)=GetChannelQuotient(Sc,Dc);
          break;
        }
      if (fabs(Dca) < MagickEpsilon)
        (*pixel)=(double) QuantumRange*gamma*(Sca+(1.0-Sa));
      else
        (*pixel)=(double) QuantumRange*gamma*(Sca/Dca+Sca*(1.0-Da)+Dca*(1.0-Sa));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorDivideSrcToDstIn(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickBooleanType
    compose_sync = row->compose_sync;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dc = tile->Dc,
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  switch (compose)
  {
    case DstCompositeOp:
    {
      (*pixel)=Dc;
      break;
    }
    case DivideSrcCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
          (*pixel)=GetChannelQuotient(Dc,Sc);
          break;
        }
      if (fabs(Dca) < MagickEpsilon)
        (*pixel)=(double) QuantumRange*gamma*(Dca+(1.0-Da));
      else
        (*pixel)=(double) QuantumRange*gamma*(Dca/Sca+Dca*(1.0-Sa)+Sca*(1.0-Da));
      break;
    }
    case DstAtopCompositeOp:
    {
      (*pixel)=(double) QuantumRange*(Dca*Sa+Sca*(1.0-Da));
      break;
    }
    case DstInCompositeOp:
    {
      (*pixel)=(double) QuantumRange*gamma*(Dca*Sa);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorDstOutToExclusion(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  MagickRealType
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  switch (compose)
  {
    case DstOutCompositeOp:
    {
      (*pixel)=(double) QuantumRange*gamma*(Dca*(1.0-Sa));
      break;
    }
    case DstOverCompositeOp:
    {
      (*pixel)=(double) QuantumRange*gamma*(Dca+Sca*(1.0-Da));
      break;
    }
    case ExclusionCompositeOp:
    {
      S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
      D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
      blend=RoundToUnity(S+D-2.0*S*D);
      (*pixel)=(double) QuantumRange*RoundToUnity((blend*Sa+D*(1.0-Sa))*
        (Sa+Da-Sa*Da));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorHardLight(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  MagickRealType
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  switch (compose)
  {
    case HardLightCompositeOp:
    {
      D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
      S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
      if (S <= 0.5)
        blend=2.0*S*D;
      else
        blend=1.0-2.0*(1.0-S)*(1.0-D);
      (*pixel)=(double) QuantumRange*gamma*RoundToUnity((1.0-Da)*Sca+
        (1.0-Sa)*Dca+blend*Sa*Da);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorHardMix(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  MagickRealType
    D = 0.0,
    S = 0.0;

  switch (compose)
  {
    case HardMixCompositeOp:
    {
      double
        hardmix,
        vivid;

      S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
      D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
      vivid=GetHardMixVivid(S,D);
      hardmix=(vivid < 0.5) ? 0.0 : 1.0;
      (*pixel)=(double) QuantumRange*gamma*RoundToUnity(Sa*Da*hardmix+Sca*
        (1.0-Da)+Dca*(1.0-Sa));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelRangeDisplaceToHardMix(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= DivideDstCompositeOp)
    {
      CompositeChannelColorDisplaceToDivideDst(row,authentic,tile,pixel);
      return;
    }
  if (compose <= DstInCompositeOp)
    {
      CompositeChannelColorDivideSrcToDstIn(row,authentic,tile,pixel);
      return;
    }
  if (compose <= ExclusionCompositeOp)
    {
      CompositeChannelColorDstOutToExclusion(row,authentic,tile,pixel);
      return;
    }
  if (compose <= HardLightCompositeOp)
    {
      CompositeChannelColorHardLight(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorHardMix(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
