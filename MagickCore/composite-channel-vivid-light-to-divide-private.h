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
  CompositeChannelRangeVividLightToDivide, which CompositeChannelColor reaches
  for the operators from VividLightCompositeOp to DivideCompositeOp, and the
  selections it calls for each run of them. composite-image.c includes this
  header only, directly after composite-channel-screen-to-threshold-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_VIVID_LIGHT_TO_DIVIDE_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_VIVID_LIGHT_TO_DIVIDE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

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

static void CompositeChannelColorFreezeToNegate(const CompositeRowInputs *row,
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
    case FreezeCompositeOp:
    {          
      if (Dca != 0.0)
        blend=1.0-(1.0-Sca)*(1.0-Sca)/Dca;
      else
        blend=0.0;
      (*pixel)=(double) QuantumRange*gamma*RoundToUnity(blend);
      break;
    }
    case InterpolateCompositeOp:
    {
      (*pixel)=(double) QuantumRange*(0.5-0.25*cos(MagickPI*Sca)-0.25*
        cos(MagickPI*Dca));
      break;
    }
    case NegateCompositeOp:
    {
      D=(Da > 0.0) ? Dca/Da : 0.0;
      S=(Sa > 0.0) ? Sca/Sa : 0.0;
      (*pixel)=(double) QuantumRange*((1.0-fabs(1.0-S-D))*Da);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorReflectToSoftBurn(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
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

  MagickRealType
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  switch (compose)
  {
    case ReflectCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
          blend=GetReflectBlend(Sc,Dc);
          (*pixel)=(double) QuantumRange*RoundToUnity(blend);
          break;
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
      break;
    }
    case SoftBurnCompositeOp:
    {
      blend=GetSoftBurnBlend(Sca,Dca);
      (*pixel)=(double) QuantumRange*gamma*RoundToUnity(blend);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorSoftDodgeToSeamlessBlend(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const PixelInfo
    *const canvas_pixel = authentic->canvas_pixel,
    *const source_pixel = authentic->source_pixel;

  const MagickRealType
    Dc = tile->Dc,
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  MagickRealType
    blend = 0.0;

  switch (compose)
  {
    case RMSECompositeOp:
    {
      double
        gray;

      if (fabs((double) QuantumRange*Sa-(double) TransparentAlpha) < MagickEpsilon)
        {
          (*pixel)=Dc;
          break;
        }
      if (fabs((double) QuantumRange*Da-(double) TransparentAlpha) < MagickEpsilon)
        {
          (*pixel)=Sc;
          break;
        }
      gray=sqrt(
        ((*canvas_pixel).red-(*source_pixel).red)*
        ((*canvas_pixel).red-(*source_pixel).red)+
        ((*canvas_pixel).green-(*source_pixel).green)*
        ((*canvas_pixel).green-(*source_pixel).green)+
        ((*canvas_pixel).blue-(*source_pixel).blue)*
        ((*canvas_pixel).blue-(*source_pixel).blue)/3.0);
      (*pixel)=GetCompositeChannelColor(tile,gray,gray,gray);
      break;
    }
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

static void CompositeChannelColorDivide(const CompositeRowInputs *row,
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

static void CompositeChannelRangeVividLightToDivide(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= StereoCompositeOp)
    {
      CompositeChannelColorVividLightToStereo(row,authentic,tile,pixel);
      return;
    }
  if (compose <= NegateCompositeOp)
    {
      CompositeChannelColorFreezeToNegate(row,authentic,tile,pixel);
      return;
    }
  if (compose <= SoftBurnCompositeOp)
    {
      CompositeChannelColorReflectToSoftBurn(row,authentic,tile,pixel);
      return;
    }
  if (compose <= SeamlessBlendCompositeOp)
    {
      CompositeChannelColorSoftDodgeToSeamlessBlend(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorDivide(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
