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

  MagickCore private composite channel color methods:
  CompositeChannelRangeHueToLuminize, which CompositeChannelColor reaches for
  the operators from HueCompositeOp to LuminizeCompositeOp, and the selections
  it calls for each run of them. composite-image.c includes this header only,
  directly after composite-channel-divide-src-to-hard-mix-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_HUE_TO_LUMINIZE_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_HUE_TO_LUMINIZE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorHueToIntensity(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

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
    Sc = tile->Sc,
    Sca = tile->Sca;

  MagickRealType
    hue = 0.0,
    blue = 0.0,
    chroma = 0.0,
    green = 0.0,
    luma = 0.0,
    red = 0.0,
    sans = 0.0;

  switch (compose)
  {
    case HueCompositeOp:
    {
      if (fabs((double) QuantumRange*Sa-(double) TransparentAlpha) < MagickEpsilon)
        {
          (*pixel)=Dc;
          break;
        }
      if (fabs((double) QuantumRange*Da-(double) TransparentAlpha) < MagickEpsilon)
        {
          (*pixel)=Sc;
          break;
        }
      ConvertRGBToGeneric(colorspace,(double) (*canvas_pixel).red,
        (double) (*canvas_pixel).green,(double) (*canvas_pixel).blue,
        white_luminance,illuminant,&hue,&chroma,&luma);
      ConvertRGBToGeneric(colorspace,(double) (*source_pixel).red,
        (double) (*source_pixel).green,(double) (*source_pixel).blue,
        white_luminance,illuminant,&hue,&sans,&sans);
      {
        const GenericToRGBContext generic = { colorspace, white_luminance, illuminant, (&red), (&green), (&blue) };

        ConvertGenericToRGB(&generic,hue,chroma,luma);
      }
      (*pixel)=GetCompositeChannelColor(tile,red,green,blue);
      break;
    }
    case InCompositeOp:
    {
      (*pixel)=(double) QuantumRange*(Sca*Da);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorLightenToLightenIntensity(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickBooleanType
    compose_sync = row->compose_sync;

  const MagickRealType
    Da = authentic->Da,
    Di = authentic->Di,
    Sa = authentic->Sa,
    Si = authentic->Si;

  const MagickRealType
    Dc = tile->Dc,
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  MagickRealType
    D = 0.0,
    S = 0.0;

  switch (compose)
  {
    case LightenCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
          (*pixel)=MagickMax(Sc,Dc);
          break;
        }
      S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
      D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
      (*pixel)=(double) QuantumRange*RoundToUnity(Sca*(1.0-Da)+Dca*(1.0-Sa)+
        MagickMax(S,D)*Sa*Da);
      break;
    }
    case LightenIntensityCompositeOp:
    {
      (*pixel)=Si > Di ? Sc : Dc;
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorLinearBurnToLinearDodge(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  MagickRealType
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  switch (compose)
  {
    case LinearBurnCompositeOp:
    {
      /*
        LinearBurn: as defined by Abode Photoshop, according to
        http://www.simplefilter.de/en/basics/mixmods.html is:

          f(Sc,Dc) = Sc + Dc - 1
      */
      S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
      D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
      blend=RoundToUnity(S+D-1.0);
      (*pixel)=(double) QuantumRange*RoundToUnity(Sa*Da*blend+Sca*(1.0-Da)+
        Dca*(1.0-Sa));
      break;
    }
    case LinearDodgeCompositeOp:
    {
      S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
      D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
      blend=RoundToUnity(S+D);
      (*pixel)=(double) QuantumRange*gamma*RoundToUnity(Sa*Da*blend+
        Sca*(1.0-Da)+Dca*(1.0-Sa));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorLinearLight(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa;

  const MagickRealType
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  MagickRealType
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  switch (compose)
  {
    case LinearLightCompositeOp:
    {
      /*
        Linear Light (Adobe standard):
          f(Sc, Dc) = Dc + 2*Sc - 1
        Applied in linear (HDRI) space with clamping.
      */
      S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
      D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
      blend=RoundToUnity(D+2.0*S-1.0);
      (*pixel)=(double) QuantumRange*gamma*RoundToUnity(Sa*Da*blend+Sca*
        (1.0-Da)+Dca*(1.0-Sa));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorLuminize(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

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

  switch (compose)
  {
    case LuminizeCompositeOp:
    {
      if (fabs((double) QuantumRange*Sa-(double) TransparentAlpha) < MagickEpsilon)
        {
          (*pixel)=Dc;
          break;
        }
      if (fabs((double) QuantumRange*Da-(double) TransparentAlpha) < MagickEpsilon)
        {
          (*pixel)=Sc;
          break;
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
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelRangeHueToLuminize(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= IntensityCompositeOp)
    {
      CompositeChannelColorHueToIntensity(row,authentic,tile,pixel);
      return;
    }
  if (compose <= LightenIntensityCompositeOp)
    {
      CompositeChannelColorLightenToLightenIntensity(row,authentic,tile,pixel);
      return;
    }
  if (compose <= LinearDodgeCompositeOp)
    {
      CompositeChannelColorLinearBurnToLinearDodge(row,authentic,tile,pixel);
      return;
    }
  if (compose <= LinearLightCompositeOp)
    {
      CompositeChannelColorLinearLight(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorLuminize(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
