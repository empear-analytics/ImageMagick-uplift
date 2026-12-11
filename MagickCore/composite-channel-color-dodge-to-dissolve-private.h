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
  of CompositeChannelColor: CompositeChannelColorCopyCyan,
  CompositeChannelNodeCopyCyan, CompositeChannelColorColorDodge,
  CompositeChannelNodeColorDodge, CompositeChannelColorDarkenIntensity,
  CompositeChannelColorDisplaceToDissolve. composite-image.c includes this
  header only, directly after composite-channel-copy-red-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_COLOR_DODGE_TO_DISSOLVE_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_COLOR_DODGE_TO_DISSOLVE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorCopyCyan(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  Image
    *const source_image = row->source_image;

  const Quantum
    *const p = authentic->p;

  const PixelChannel
    channel = tile->channel;

  if (channel == RedPixelChannel)
    (*pixel)=(MagickRealType) GetPixelRed(source_image,p);
}

static void CompositeChannelNodeCopyCyan(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == CopyCyanCompositeOp)
    {
      CompositeChannelColorCopyCyan(row,authentic,tile,pixel);
      return;
    }
  if (compose > CopyCyanCompositeOp)
    {
      CompositeChannelNodeCopyAlpha(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeCopyBlack(row,authentic,tile,pixel);
}

static void CompositeChannelColorColorDodge(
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

  if (Sa > 0.0)
    S=RoundToUnity(Sca/Sa);
  else
    S=0.0;
  if (Da > 0.0)
    D=RoundToUnity(Dca/Da);
  else
    D=0.0;
  blend=GetColorDodgeBlend(S,D);
  (*pixel)=(double) QuantumRange*gamma*(Sa*Da*blend+Sca*(1.0-Da)+Dca*
    (1.0-Sa));
}

static void CompositeChannelNodeColorDodge(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == ColorDodgeCompositeOp)
    {
      CompositeChannelColorColorDodge(row,authentic,tile,pixel);
      return;
    }
  if (compose > ColorDodgeCompositeOp)
    {
      CompositeChannelNodeCopyCyan(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeBumpmap(row,authentic,tile,pixel);
}

static void CompositeChannelColorDarkenIntensity(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickBooleanType
    compose_sync = row->compose_sync;

  const MagickRealType
    Di = authentic->Di,
    Si = authentic->Si;

  const MagickRealType
    Dca = tile->Dca,
    Sca = tile->Sca;

  if (compose_sync == MagickFalse)
    {
      (*pixel)=RoundToUnity(MagickMin(Sca,Dca)+Sca*(1.0-Di)+Dca*
        (1.0-Si));
      return;
    }
  (*pixel)=(double) QuantumRange*RoundToUnity(MagickMin(Sca,Dca)+Sca*
    (1.0-Di)+Dca*(1.0-Si));
}

static void CompositeChannelColorDisplaceToDissolve(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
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
    case DisplaceCompositeOp:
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
