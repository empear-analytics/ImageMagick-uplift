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
  of CompositeChannelColor: CompositeChannelColorSoftBurn,
  CompositeChannelColorSoftDodgeToStamp, CompositeChannelSpanSoftBurnToStamp,
  CompositeChannelColorReflect, CompositeChannelNodeReflect,
  CompositeChannelColorSaliencyBlendToDivide. composite-image.c includes this
  header only, directly after
  composite-channel-threshold-to-interpolate-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_REFLECT_TO_DIVIDE_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_REFLECT_TO_DIVIDE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorSoftBurn(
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

  blend=GetSoftBurnBlend(Sca,Dca);
  (*pixel)=(double) QuantumRange*gamma*RoundToUnity(blend);
}

static void CompositeChannelColorSoftDodgeToStamp(const CompositeRowInputs *row,
  const CompositePixelInputs *magick_unused(authentic),
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickRealType
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  MagickRealType
    blend = 0.0;

  magick_unreferenced(authentic);

  switch (compose)
  {
    case SoftDodgeCompositeOp:
    {
      blend=GetSoftDodgeBlend(Sca,Dca);
      (*pixel)=(double) QuantumRange*gamma*RoundToUnity(blend);
      break;
    }
    case StampCompositeOp:
    {
      (*pixel)=(double) QuantumRange*RoundToUnity(Sca+Dca-1.0);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelSpanSoftBurnToStamp(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= SoftBurnCompositeOp)
    {
      CompositeChannelColorSoftBurn(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorSoftDodgeToStamp(row,authentic,tile,pixel);
}

static void CompositeChannelColorReflect(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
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

  MagickRealType
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  if (compose_sync == MagickFalse)
    {
      blend=GetReflectBlend(Sc,Dc);
      (*pixel)=(double) QuantumRange*RoundToUnity(blend);
      return;
    }
  if (Sa > 0.0)
    S=Sca/Sa;
  else
    S=0.0;
  if (Da > 0.0)
    D=Dca/Da;
  else
    D=0.0;
  if (D < 1.0)
    blend=(S*S)/(1.0-D);
  else
    blend=1.0;
  (*pixel)=(double) QuantumRange*RoundToUnity((Sa+Da-Sa*Da)*blend);
}

static void CompositeChannelNodeReflect(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose > ReflectCompositeOp)
    {
      CompositeChannelSpanSoftBurnToStamp(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorReflect(row,authentic,tile,pixel);
}

static void CompositeChannelColorSaliencyBlendToDivide(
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
    case DivideCompositeOp:
    {
      D=(Da > 0.0) ? (Dca/Da) : 0.0;
      S=(Sa > 0.0) ? (Sca/Sa) : 0.0;
      if (fabs(S) < MagickEpsilon)
        blend=1.0;
      else
        blend=RoundToUnity(D/S);
      (*pixel)=(double) QuantumRange*gamma*RoundToUnity(Sca*(1.0-Da)+Dca*(1.0-Sa)+
        Sa*Da*blend);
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
