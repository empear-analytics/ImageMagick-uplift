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
  of CompositeChannelColor: CompositeChannelColorLighten,
  CompositeChannelNodeLighten, CompositeChannelColorLinearDodge,
  CompositeChannelColorLuminize. composite-image.c includes this header only,
  directly after composite-channel-in-to-lighten-intensity-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_LIGHTEN_TO_LUMINIZE_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_LIGHTEN_TO_LUMINIZE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorLighten(const CompositeRowInputs *row,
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
      (*pixel)=MagickMax(Sc,Dc);
      return;
    }
  S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
  D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
  (*pixel)=(double) QuantumRange*RoundToUnity(Sca*(1.0-Da)+Dca*(1.0-Sa)+
    MagickMax(S,D)*Sa*Da);
}

static void CompositeChannelNodeLighten(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == LightenCompositeOp)
    {
      CompositeChannelColorLighten(row,authentic,tile,pixel);
      return;
    }
  if (compose > LightenCompositeOp)
    {
      CompositeChannelColorLightenIntensity(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelSpanInToIntensity(row,authentic,tile,pixel);
}

static void CompositeChannelColorLinearDodge(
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

  S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
  D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
  blend=RoundToUnity(S+D);
  (*pixel)=(double) QuantumRange*gamma*RoundToUnity(Sa*Da*blend+
    Sca*(1.0-Da)+Dca*(1.0-Sa));
}

static void CompositeChannelColorLuminize(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const ColorspaceType
    colorspace = row->colorspace;

  const double
    white_luminance = row->white_luminance;

  const IlluminantType
    illuminant = row->illuminant;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const PixelInfo
    *const canvas_pixel = authentic->canvas_pixel,
    *const source_pixel = authentic->source_pixel;

  const MagickRealType
    Dc = tile->Dc,
    Sc = tile->Sc;

  MagickRealType
    hue = 0.0,
    blue = 0.0,
    chroma = 0.0,
    green = 0.0,
    luma = 0.0,
    red = 0.0,
    sans = 0.0;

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
  ConvertRGBToGeneric(colorspace,(double) (*canvas_pixel).red,
    (double) (*canvas_pixel).green,(double) (*canvas_pixel).blue,
    white_luminance,illuminant,&hue,&chroma,&luma);
  ConvertRGBToGeneric(colorspace,(double) (*source_pixel).red,
    (double) (*source_pixel).green,(double) (*source_pixel).blue,
    white_luminance,illuminant,&sans,&sans,&luma);
  {
    const GenericToRGBContext
      generic = { colorspace, white_luminance, illuminant, (&red),
        (&green), (&blue) };

    ConvertGenericToRGB(&generic,hue,chroma,luma);
  }
  (*pixel)=GetCompositeChannelColor(tile,red,green,blue);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
