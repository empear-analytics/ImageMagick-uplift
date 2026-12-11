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
  of CompositeChannelColor: CompositeChannelColorDivideSrc,
  CompositeChannelNodeDivideSrc, CompositeChannelNodeDistort,
  CompositeChannelColorDstIn, CompositeChannelColorDstOver. composite-image.c
  includes this header only, directly after
  composite-channel-difference-to-dst-atop-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_DIVIDE_SRC_TO_DST_OVER_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_DIVIDE_SRC_TO_DST_OVER_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorDivideSrc(const CompositeRowInputs *row,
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

  const double
    gamma = tile->gamma;

  if (compose_sync == MagickFalse)
    {
      (*pixel)=GetChannelQuotient(Dc,Sc);
      return;
    }
  if (fabs(Dca) < MagickEpsilon)
    (*pixel)=(double) QuantumRange*gamma*(Dca+(1.0-Da));
  else
    (*pixel)=(double) QuantumRange*gamma*(Dca/Sca+Dca*(1.0-Sa)+Sca*(1.0-Da));
}

static void CompositeChannelNodeDivideSrc(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == DivideSrcCompositeOp)
    {
      CompositeChannelColorDivideSrc(row,authentic,tile,pixel);
      return;
    }
  if (compose > DivideSrcCompositeOp)
    {
      CompositeChannelColorDstAtop(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorDivideDst(row,authentic,tile,pixel);
}

static void CompositeChannelNodeDistort(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == DistortCompositeOp)
    {
      (*pixel)=tile->Sc;
      return;
    }
  if (compose > DistortCompositeOp)
    {
      CompositeChannelNodeDivideSrc(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeDifference(row,authentic,tile,pixel);
}

static void CompositeChannelColorDstIn(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickRealType
    Sa = authentic->Sa;

  const MagickRealType
    Dca = tile->Dca;

  const double
    gamma = tile->gamma;

  magick_unreferenced(row);

  (*pixel)=(double) QuantumRange*gamma*(Dca*Sa);
}

static void CompositeChannelColorDstOver(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickRealType
    Da = authentic->Da;

  const MagickRealType
    Dca = tile->Dca,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  magick_unreferenced(row);

  (*pixel)=(double) QuantumRange*gamma*(Dca+Sca*(1.0-Da));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
