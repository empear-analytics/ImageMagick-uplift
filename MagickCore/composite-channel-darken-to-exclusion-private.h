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
  of CompositeChannelColor: CompositeChannelColorExclusion,
  CompositeChannelNodeExclusion, CompositeChannelNodeDst,
  CompositeChannelColorDarken, CompositeChannelNodeDarken. composite-image.c
  includes this header only, directly after
  composite-channel-dst-out-to-hard-mix-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_DARKEN_TO_EXCLUSION_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_DARKEN_TO_EXCLUSION_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorExclusion(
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

  S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
  D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
  blend=RoundToUnity(S+D-2.0*S*D);
  (*pixel)=(double) QuantumRange*RoundToUnity((blend*Sa+D*(1.0-Sa))*
    (Sa+Da-Sa*Da));
}

static void CompositeChannelNodeExclusion(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == ExclusionCompositeOp)
    {
      CompositeChannelColorExclusion(row,authentic,tile,pixel);
      return;
    }
  if (compose > ExclusionCompositeOp)
    {
      CompositeChannelNodeHardLight(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeDstOut(row,authentic,tile,pixel);
}

static void CompositeChannelNodeDst(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == DstCompositeOp)
    {
      (*pixel)=tile->Dc;
      return;
    }
  if (compose > DstCompositeOp)
    {
      CompositeChannelNodeExclusion(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeDistort(row,authentic,tile,pixel);
}

static void CompositeChannelColorDarken(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickBooleanType
    compose_sync = row->compose_sync;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dca = tile->Dca,
    Sca = tile->Sca;

  if (compose_sync == MagickFalse)
    {
      (*pixel)=RoundToUnity(MagickMin(Sca,Dca)+Sca*(1.0-Da)+Dca*
        (1.0-Sa));
      return;
    }
  (*pixel)=(double) QuantumRange*RoundToUnity(MagickMin(Sca,Dca)+Sca*
    (1.0-Da)+Dca*(1.0-Sa));
}

static void CompositeChannelNodeDarken(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == DarkenCompositeOp)
    {
      CompositeChannelColorDarken(row,authentic,tile,pixel);
      return;
    }
  if (compose > DarkenCompositeOp)
    {
      CompositeChannelNodeDst(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeColorDodge(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
