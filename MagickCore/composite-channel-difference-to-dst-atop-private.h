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
  of CompositeChannelColor: CompositeChannelColorDifference,
  CompositeChannelNodeDifference, CompositeChannelColorDivideDst,
  CompositeChannelColorDstAtop. composite-image.c includes this header only,
  directly after composite-channel-color-dodge-to-dissolve-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_DIFFERENCE_TO_DST_ATOP_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_DIFFERENCE_TO_DST_ATOP_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorDifference(const CompositeRowInputs *row,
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
    D = 0.0,
    S = 0.0;

  if (compose_sync == MagickFalse)
    {
       (*pixel)=(double) QuantumRange*RoundToUnity(fabs((double) Sc-
        (double) Dc));
       return;
    }
  S=(Sa > 0.0) ? (Sca/Sa) : 0.0;
  D=(Da > 0.0) ? (Dca/Da) : 0.0;
  (*pixel)=(double) QuantumRange*RoundToUnity(fabs(S-D));
}

static void CompositeChannelNodeDifference(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == DifferenceCompositeOp)
    {
      CompositeChannelColorDifference(row,authentic,tile,pixel);
      return;
    }
  if (compose > DifferenceCompositeOp)
    {
      CompositeChannelColorDisplaceToDissolve(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorDarkenIntensity(row,authentic,tile,pixel);
}

static void CompositeChannelColorDivideDst(const CompositeRowInputs *row,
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
      (*pixel)=GetChannelQuotient(Sc,Dc);
      return;
    }
  if (fabs(Dca) < MagickEpsilon)
    (*pixel)=(double) QuantumRange*gamma*(Sca+(1.0-Sa));
  else
    (*pixel)=(double) QuantumRange*gamma*(Sca/Dca+Sca*(1.0-Da)+Dca*(1.0-Sa));
}

static void CompositeChannelColorDstAtop(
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

  (*pixel)=(double) QuantumRange*(Dca*Sa+Sca*(1.0-Da));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
