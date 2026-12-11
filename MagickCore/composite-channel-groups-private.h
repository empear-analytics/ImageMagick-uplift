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

  MagickCore private composite channel color methods: the row, pixel and
  channel input structs, and GetCompositeChannelColor. composite-image.c
  includes this header only, directly before
  composite-channel-undefined-to-color-burn-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_GROUPS_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_GROUPS_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

typedef struct _CompositeRowInputs
{
  Image
    *image,
    *source_image;

  CompositeOperator
    compose;

  MagickBooleanType
    clip_to_self;

  ssize_t
    x_offset,
    y_offset,
    y;

  ExceptionInfo
    *exception;

  const Quantum
    *pixels;

  MagickRealType
    amount,
    canvas_dissolve,
    midpoint,
    percent_luma,
    percent_chroma,
    source_dissolve,
    threshold;

  MagickBooleanType
    clamp,
    compose_sync;

  ColorspaceType
    colorspace;

  double
    white_luminance;

  IlluminantType
    illuminant;

  GeometryInfo
    geometry_info;

  MagickBooleanType
    union_coverage,
    canvas_alpha,
    source_alpha,
    pixel_info_inputs,
    intensity_inputs;
} CompositeRowInputs;

typedef struct _CompositePixelInputs
{
  const Quantum
    *p;

  MagickRealType
    alpha,
    Da,
    Di,
    Sa,
    Si;

  const PixelInfo
    *canvas_pixel,
    *source_pixel;
} CompositePixelInputs;

typedef struct _CompositeChannelInputs
{
  PixelChannel
    channel;

  MagickRealType
    Dc,
    Dca,
    Sc,
    Sca;

  double
    gamma;
} CompositeChannelInputs;

static MagickRealType GetCompositeChannelColor(
  const CompositeChannelInputs *tile,const MagickRealType red,
  const MagickRealType green,const MagickRealType blue)
{
  const PixelChannel
    channel = tile->channel;

  const MagickRealType
    Dc = tile->Dc;

  MagickRealType
    pixel;

  switch (channel)
  {
    case RedPixelChannel: pixel=red; break;
    case GreenPixelChannel: pixel=green; break;
    case BluePixelChannel: pixel=blue; break;
    default: pixel=Dc; break;
  }
  return(pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
