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
  of CompositeChannelColor: CompositeChannelColorRMSE,
  CompositeChannelNodeRMSE, CompositeChannelColorNegate,
  CompositeChannelNodeNegate, CompositeChannelColorSrcOut,
  CompositeChannelNodeSrcOut. composite-image.c includes this header only,
  directly after composite-channel-reflect-to-divide-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_SRC_OUT_TO_RMSE_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_SRC_OUT_TO_RMSE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorRMSE(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const PixelInfo
    *const canvas_pixel = authentic->canvas_pixel,
    *const source_pixel = authentic->source_pixel;

  const MagickRealType
    Dc = tile->Dc,
    Sc = tile->Sc;

  double
    gray;

  magick_unreferenced(row);

  if (fabs((double) QuantumRange*Sa-(double) TransparentAlpha) < MagickEpsilon)
    {
      (*pixel)=Dc;
      return;
    }
  if (fabs((double) QuantumRange*Da-(double) TransparentAlpha) < MagickEpsilon)
    {
      (*pixel)=Sc;
      return;
    }
  gray=sqrt(
    ((*canvas_pixel).red-(*source_pixel).red)*
    ((*canvas_pixel).red-(*source_pixel).red)+
    ((*canvas_pixel).green-(*source_pixel).green)*
    ((*canvas_pixel).green-(*source_pixel).green)+
    ((*canvas_pixel).blue-(*source_pixel).blue)*
    ((*canvas_pixel).blue-(*source_pixel).blue)/3.0);
  (*pixel)=GetCompositeChannelColor(tile,gray,gray,gray);
}

static void CompositeChannelNodeRMSE(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == RMSECompositeOp)
    {
      CompositeChannelColorRMSE(row,authentic,tile,pixel);
      return;
    }
  if (compose > RMSECompositeOp)
    {
      CompositeChannelColorSaliencyBlendToDivide(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeReflect(row,authentic,tile,pixel);
}

static void CompositeChannelColorNegate(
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
    D = 0.0,
    S = 0.0;

  magick_unreferenced(row);

  D=(Da > 0.0) ? Dca/Da : 0.0;
  S=(Sa > 0.0) ? Sca/Sa : 0.0;
  (*pixel)=(double) QuantumRange*((1.0-fabs(1.0-S-D))*Da);
}

static void CompositeChannelNodeNegate(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == NegateCompositeOp)
    {
      CompositeChannelColorNegate(row,authentic,tile,pixel);
      return;
    }
  if (compose > NegateCompositeOp)
    {
      CompositeChannelNodeRMSE(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeFreeze(row,authentic,tile,pixel);
}

static void CompositeChannelColorSrcOut(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickRealType
    Da = authentic->Da;

  const MagickRealType
    Sca = tile->Sca;

  magick_unreferenced(row);

  (*pixel)=(double) QuantumRange*(Sca*(1.0-Da));
}

static void CompositeChannelNodeSrcOut(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == SrcOutCompositeOp)
    {
      CompositeChannelColorSrcOut(row,authentic,tile,pixel);
      return;
    }
  if (compose > SrcOutCompositeOp)
    {
      CompositeChannelNodeNegate(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodePinLight(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
