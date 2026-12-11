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
  of CompositeChannelColor: CompositeChannelColorIn,
  CompositeChannelColorIntensity, CompositeChannelSpanInToIntensity,
  CompositeChannelColorLightenIntensity. composite-image.c includes this
  header only, directly after composite-channel-darken-to-exclusion-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_IN_TO_LIGHTEN_INTENSITY_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_IN_TO_LIGHTEN_INTENSITY_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorIn(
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

static void CompositeChannelColorIntensity(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *magick_unused(authentic),
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const MagickRealType
    Sc = tile->Sc;

  magick_unreferenced(row);
  magick_unreferenced(authentic);

  (*pixel)=Sc;
}

static void CompositeChannelSpanInToIntensity(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= InCompositeOp)
    {
      CompositeChannelColorIn(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorIntensity(row,authentic,tile,pixel);
}

static void CompositeChannelColorLightenIntensity(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickRealType
    Di = authentic->Di,
    Si = authentic->Si;

  const MagickRealType
    Dc = tile->Dc,
    Sc = tile->Sc;

  magick_unreferenced(row);

  (*pixel)=Si > Di ? Sc : Dc;
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
