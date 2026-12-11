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
  of CompositeChannelColor: CompositeChannelColorSrcAtop,
  CompositeChannelColorSoftLight, CompositeChannelNodeSoftLight,
  CompositeChannelColorSrcIn, CompositeChannelNodeSrc. composite-image.c
  includes this header only, directly after
  composite-channel-overlay-to-screen-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_SOFT_LIGHT_TO_SRC_IN_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_SOFT_LIGHT_TO_SRC_IN_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorSrcAtop(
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

static void CompositeChannelColorSoftLight(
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
    blend = 0.0;

  magick_unreferenced(row);

  if (RoundToUnity(Sca) <= 0.5)
    {
      (*pixel)=(double) QuantumRange*gamma*(RoundToUnity(Dca)*Sa+Da*
       (RoundToUnity(Dca)-(1.0-2.0*RoundToUnity(Sca))*
       RoundToUnity(Dca)*(1.0-RoundToUnity(Dca)))+RoundToUnity(Sca)*
       (1.0-Da)+RoundToUnity(Dca)*(1.0-Sa));
      return;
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
}

static void CompositeChannelNodeSoftLight(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == SoftLightCompositeOp)
    {
      CompositeChannelColorSoftLight(row,authentic,tile,pixel);
      return;
    }
  if (compose > SoftLightCompositeOp)
    {
      CompositeChannelColorSrcAtop(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelSpanSaturateToScreen(row,authentic,tile,pixel);
}

static void CompositeChannelColorSrcIn(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickRealType
    Da = authentic->Da;

  const MagickRealType
    Sca = tile->Sca;

  magick_unreferenced(row);

  (*pixel)=(double) QuantumRange*(Sca*Da);
}

static void CompositeChannelNodeSrc(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == SrcCompositeOp)
    {
      (*pixel)=tile->Sc;
      return;
    }
  if (compose > SrcCompositeOp)
    {
      CompositeChannelColorSrcIn(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeSoftLight(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
