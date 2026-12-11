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
  of CompositeChannelColor: CompositeChannelColorOverlay,
  CompositeChannelNodeOverlay, CompositeChannelColorPlus,
  CompositeChannelColorSaturate, CompositeChannelColorScreen,
  CompositeChannelSpanSaturateToScreen. composite-image.c includes this header
  only, directly after
  composite-channel-mathematics-to-pegtop-light-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_OVERLAY_TO_SCREEN_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_OVERLAY_TO_SCREEN_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorOverlay(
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

  magick_unreferenced(row);

  if ((2.0*Dca) < Da)
    {
      (*pixel)=(double) QuantumRange*gamma*(2.0*Dca*Sca+Dca*(1.0-Sa)+
        Sca*(1.0-Da));
      return;
    }
  (*pixel)=(double) QuantumRange*gamma*(Da*Sa-2.0*(Sa-Sca)*(Da-Dca)+Dca*
    (1.0-Sa)+Sca*(1.0-Da));
}

static void CompositeChannelNodeOverlay(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == OverlayCompositeOp)
    {
      CompositeChannelColorOverlay(row,authentic,tile,pixel);
      return;
    }
  if (compose > OverlayCompositeOp)
    {
      CompositeChannelColorPegtopLight(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorOutToOver(row,authentic,tile,pixel);
}

static void CompositeChannelColorPlus(const CompositeRowInputs *row,
  const CompositePixelInputs *magick_unused(authentic),
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const MagickBooleanType
    compose_sync = row->compose_sync;

  const MagickRealType
    Dc = tile->Dc,
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  magick_unreferenced(authentic);

  if (compose_sync == MagickFalse)
    {
      (*pixel)=(double) QuantumRange*(Sc+Dc);
      return;
    }
  (*pixel)=(double) QuantumRange*(Sca+Dca);
}

static void CompositeChannelColorSaturate(const CompositeRowInputs *row,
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
    white_luminance,illuminant,&sans,&chroma,&sans);
  {
    const GenericToRGBContext
      generic = { colorspace, white_luminance, illuminant, (&red),
        (&green), (&blue) };

    ConvertGenericToRGB(&generic,hue,chroma,luma);
  }
  (*pixel)=GetCompositeChannelColor(tile,red,green,blue);
}

static void CompositeChannelColorScreen(const CompositeRowInputs *row,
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
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  if (compose_sync == MagickFalse)
    {
      (*pixel)=(double) QuantumRange*RoundToUnity(Sc+Dc-Sc*Dc);
      return;
    }
  S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
  D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
  blend=RoundToUnity(S+D-S*D);
  (*pixel)=(double) QuantumRange*RoundToUnity(Sa*Da*blend+Sca*(1.0-Da)+
    Dca*(1.0-Sa));
}

static void CompositeChannelSpanSaturateToScreen(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= SaturateCompositeOp)
    {
      CompositeChannelColorSaturate(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorScreen(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
