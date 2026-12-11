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
  CompositeChannelRangeCopyBlackToDivideDst, which CompositeChannelColor
  reaches for the operators from CopyBlackCompositeOp to
  DivideDstCompositeOp, and the selections it calls for each run of them.
  composite-image.c includes this header only, directly after
  composite-channel-undefined-to-colorize-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_COPY_BLACK_TO_DIVIDE_DST_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_COPY_BLACK_TO_DIVIDE_DST_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorCopyBlackToCopy(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  Image
    *const source_image = row->source_image;

  const CompositeOperator
    compose = row->compose;

  const Quantum
    *const p = authentic->p;

  const PixelChannel
    channel = tile->channel;

  const MagickRealType
    Sc = tile->Sc,
    Sca = tile->Sca;

  switch (compose)
  {
    case CopyCompositeOp:
    {
      (*pixel)=(double) QuantumRange*Sca;
      break;
    }
    case CopyBlackCompositeOp:
    {
      if (channel == BlackPixelChannel)
        (*pixel)=(MagickRealType) GetPixelBlack(source_image,p);
      break;
    }
    case CopyBlueCompositeOp:
    {
      if (channel == BluePixelChannel)
        (*pixel)=(MagickRealType) GetPixelBlue(source_image,p);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorCopyCyanToCopyAlpha(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  Image
    *const source_image = row->source_image;

  const CompositeOperator
    compose = row->compose;

  const Quantum
    *const p = authentic->p;

  const PixelChannel
    channel = tile->channel;

  const MagickRealType
    Dc = tile->Dc,
    Sc = tile->Sc;

  switch (compose)
  {
    case CopyAlphaCompositeOp:
    {
      (*pixel)=Dc;
      break;
    }
    case CopyGreenCompositeOp:
    case CopyMagentaCompositeOp:
    {
      if (channel == GreenPixelChannel)
        (*pixel)=(MagickRealType) GetPixelGreen(source_image,p);
      break;
    }
    case CopyCyanCompositeOp:
    {
      if (channel == RedPixelChannel)
        (*pixel)=(MagickRealType) GetPixelRed(source_image,p);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorCopyRedToDarken(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  Image
    *const source_image = row->source_image;

  const CompositeOperator
    compose = row->compose;

  const MagickBooleanType
    compose_sync = row->compose_sync;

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

  switch (compose)
  {
    case CopyYellowCompositeOp:
    {
      if (channel == BluePixelChannel)
        (*pixel)=(MagickRealType) GetPixelBlue(source_image,p);
      break;
    }
    case CopyRedCompositeOp:
    {
      if (channel == RedPixelChannel)
        (*pixel)=(MagickRealType) GetPixelRed(source_image,p);
      break;
    }
    case DarkenCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
          (*pixel)=RoundToUnity(MagickMin(Sca,Dca)+Sca*(1.0-Da)+Dca*
            (1.0-Sa));
          break;
        }
      (*pixel)=(double) QuantumRange*RoundToUnity(MagickMin(Sca,Dca)+Sca*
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

static void CompositeChannelColorDarkenIntensityToDifference(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickBooleanType
    compose_sync = row->compose_sync;

  const MagickRealType
    Da = authentic->Da,
    Di = authentic->Di,
    Sa = authentic->Sa,
    Si = authentic->Si;

  const MagickRealType
    Dc = tile->Dc,
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  MagickRealType
    D = 0.0,
    S = 0.0;

  switch (compose)
  {
    case DarkenIntensityCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
          (*pixel)=RoundToUnity(MagickMin(Sca,Dca)+Sca*(1.0-Di)+Dca*
            (1.0-Si));
          break;
        }
      (*pixel)=(double) QuantumRange*RoundToUnity(MagickMin(Sca,Dca)+Sca*
        (1.0-Di)+Dca*(1.0-Si));
      break;
    }
    case DifferenceCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
           (*pixel)=(double) QuantumRange*RoundToUnity(fabs((double) Sc-
            (double) Dc));
           break;
        }
      S=(Sa > 0.0) ? (Sca/Sa) : 0.0;
      D=(Da > 0.0) ? (Dca/Da) : 0.0;
      (*pixel)=(double) QuantumRange*RoundToUnity(fabs(S-D));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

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

static void CompositeChannelRangeCopyBlackToDivideDst(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= CopyCompositeOp)
    {
      CompositeChannelColorCopyBlackToCopy(row,authentic,tile,pixel);
      return;
    }
  if (compose <= CopyAlphaCompositeOp)
    {
      CompositeChannelColorCopyCyanToCopyAlpha(row,authentic,tile,pixel);
      return;
    }
  if (compose <= DarkenCompositeOp)
    {
      CompositeChannelColorCopyRedToDarken(row,authentic,tile,pixel);
      return;
    }
  if (compose <= DifferenceCompositeOp)
    {
      CompositeChannelColorDarkenIntensityToDifference(row,authentic,tile,
        pixel);
      return;
    }
  CompositeChannelColorDisplaceToDivideDst(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
