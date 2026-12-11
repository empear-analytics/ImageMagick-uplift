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
  of CompositeChannelColor: CompositeChannelColorMinusSrc,
  CompositeChannelColorModulate, CompositeChannelSpanMinusSrcToModulate,
  CompositeChannelColorMinusDst, CompositeChannelNodeMinusDst.
  composite-image.c includes this header only, directly after
  composite-channel-linear-burn-to-linear-light-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_MINUS_DST_TO_MODULATE_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_MINUS_DST_TO_MODULATE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorMinusSrc(const CompositeRowInputs *row,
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
    Sc = tile->Sc;

  const double
    gamma = tile->gamma;

  if (compose_sync == MagickFalse)
    {
      (*pixel)=Sc-Dc;
      return;
    }
  (*pixel)=gamma*(Da*Dc+Sa*Sc-2.0*Sa*Sc*Da);
}

static void CompositeChannelColorModulate(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickRealType
    midpoint = row->midpoint,
    percent_luma = row->percent_luma,
    percent_chroma = row->percent_chroma;

  const ColorspaceType
    colorspace = row->colorspace;

  const double
    white_luminance = row->white_luminance;

  const IlluminantType
    illuminant = row->illuminant;

  const MagickRealType
    Sa = authentic->Sa,
    Si = authentic->Si;

  const PixelInfo
    *const canvas_pixel = authentic->canvas_pixel;

  const MagickRealType
    Dc = tile->Dc;

  MagickRealType
    hue = 0.0,
    blue = 0.0,
    chroma = 0.0,
    green = 0.0,
    luma = 0.0,
    red = 0.0;

  ssize_t
    offset;

  if (fabs((double) QuantumRange*Sa-(double) TransparentAlpha) < MagickEpsilon)
    {
      (*pixel)=Dc;
      return;
    }
  offset=(ssize_t) (Si-midpoint);
  if (offset == 0)
    {
      (*pixel)=Dc;
      return;
    }
  ConvertRGBToGeneric(colorspace,(double) (*canvas_pixel).red,
    (double) (*canvas_pixel).green,(double) (*canvas_pixel).blue,
    white_luminance,illuminant,&hue,&chroma,&luma);
  luma+=(0.01*percent_luma*offset)/midpoint;
  chroma*=0.01*percent_chroma;
  {
    const GenericToRGBContext
      generic = { colorspace, white_luminance, illuminant, (&red),
        (&green), (&blue) };

    ConvertGenericToRGB(&generic,hue,chroma,luma);
  }
  (*pixel)=GetCompositeChannelColor(tile,red,green,blue);
}

static void CompositeChannelSpanMinusSrcToModulate(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= MinusSrcCompositeOp)
    {
      CompositeChannelColorMinusSrc(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorModulate(row,authentic,tile,pixel);
}

static void CompositeChannelColorMinusDst(const CompositeRowInputs *row,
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
    Sc = tile->Sc;

  const double
    gamma = tile->gamma;

 if (compose_sync == MagickFalse)
    {
      (*pixel)=Dc-Sc;
      return;
    }
  (*pixel)=gamma*(Sa*Sc+Da*Dc-2.0*Da*Dc*Sa);
}

static void CompositeChannelNodeMinusDst(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose > MinusDstCompositeOp)
    {
      CompositeChannelSpanMinusSrcToModulate(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorMinusDst(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
