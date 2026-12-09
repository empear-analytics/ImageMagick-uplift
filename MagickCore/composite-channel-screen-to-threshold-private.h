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
  CompositeChannelRangeScreenToThreshold, which CompositeChannelColor reaches
  for the operators from ScreenCompositeOp to ThresholdCompositeOp, and the
  selections it calls for each run of them. composite-image.c includes this
  header only, directly after composite-channel-no-to-saturate-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_SCREEN_TO_THRESHOLD_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_SCREEN_TO_THRESHOLD_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorScreen(const CompositeRowInputs *row,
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

  MagickRealType
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  switch (compose)
  {
    case ScreenCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
          (*pixel)=(double) QuantumRange*RoundToUnity(Sc+Dc-Sc*Dc);
          break;
        }
      S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
      D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
      blend=RoundToUnity(S+D-S*D);
      (*pixel)=(double) QuantumRange*RoundToUnity(Sa*Da*blend+Sca*(1.0-Da)+
        Dca*(1.0-Sa));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorSoftLightToSrcIn(const CompositeRowInputs *row,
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
    blend = 0.0;

  switch (compose)
  {
    case SrcAtopCompositeOp:
    {
      (*pixel)=(double) QuantumRange*(Sca*Da+Dca*(1.0-Sa));
      break;
    }
    case SrcCompositeOp:
    {
      (*pixel)=Sc;
      break;
    }
    case SrcInCompositeOp:
    {
      (*pixel)=(double) QuantumRange*(Sca*Da);
      break;
    }
    case SoftLightCompositeOp:
    {
      if (RoundToUnity(Sca) <= 0.5)
        {
          (*pixel)=(double) QuantumRange*gamma*(RoundToUnity(Dca)*Sa+Da*
           (RoundToUnity(Dca)-(1.0-2.0*RoundToUnity(Sca))*
           RoundToUnity(Dca)*(1.0-RoundToUnity(Dca)))+RoundToUnity(Sca)*
           (1.0-Da)+RoundToUnity(Dca)*(1.0-Sa));
          break;
        }
      if (RoundToUnity(Dca) > 0.25)
        blend=sqrt(RoundToUnity(Dca));
      else
        blend=((16.0*RoundToUnity(Dca)-12.0)*RoundToUnity(Dca)+4.0)*
          RoundToUnity(Dca);
      (*pixel)=(double) QuantumRange*gamma*(RoundToUnity(Dca)*Sa+Da*
        (RoundToUnity(Dca)+(2.0*RoundToUnity(Sca)-1.0)*
        (RoundToUnity(blend)-RoundToUnity(Dca)))+RoundToUnity(Sca)*
        (1.0-Da)+RoundToUnity(Dca)*(1.0-Sa));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorSrcOutToSrcOver(const CompositeRowInputs *row,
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

  switch (compose)
  {
    case SrcOutCompositeOp:
    {
      (*pixel)=(double) QuantumRange*(Sca*(1.0-Da));
      break;
    }
    case SrcOverCompositeOp:
    {
      if ((Sa+Da*(1.0-Sa)) <= MagickEpsilon)
        (*pixel)=0.0;
      else
        (*pixel)=(double) QuantumRange*gamma*((Sca+Dca*(1.0-Sa))/
          (Sa+Da*(1.0-Sa)));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorThreshold(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickRealType
    amount = row->amount,
    threshold = row->threshold;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  MagickRealType
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  switch (compose)
  {
    case ThresholdCompositeOp:
    {
      S=(Sa > 0.0) ? (Sca/Sa) : 0.0;
      D=(Da > 0.0) ? (Dca/Da) : 0.0;
      if (fabs(2.0*(S-D)) < threshold)
        blend=D;
      else
        blend=D+(S-D)*amount;
      (*pixel)=(double) QuantumRange*(Sa*Da*RoundToUnity(blend)+Sca*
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

static void CompositeChannelRangeScreenToThreshold(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= ScreenCompositeOp)
    {
      CompositeChannelColorScreen(row,authentic,tile,pixel);
      return;
    }
  if (compose <= SrcInCompositeOp)
    {
      CompositeChannelColorSoftLightToSrcIn(row,authentic,tile,pixel);
      return;
    }
  if (compose <= SrcOverCompositeOp)
    {
      CompositeChannelColorSrcOutToSrcOver(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorThreshold(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
