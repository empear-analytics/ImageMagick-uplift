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
  CompositeChannelRangeUndefinedToColorize, which CompositeChannelColor
  reaches for the operators from UndefinedCompositeOp to ColorizeCompositeOp,
  and the selections it calls for each run of them. composite-image.c includes
  this header only, directly after composite-channel-groups-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_UNDEFINED_TO_COLORIZE_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_UNDEFINED_TO_COLORIZE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorUndefinedToBumpmap(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickRealType
    canvas_dissolve = row->canvas_dissolve,
    source_dissolve = row->source_dissolve;

  const MagickRealType
    Da = authentic->Da,
    Sa = authentic->Sa,
    Si = authentic->Si;

  const MagickRealType
    Dc = tile->Dc,
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  const double
    gamma = tile->gamma;

  switch (compose)
  {
    case AlphaCompositeOp:
    {
      (*pixel)=(double) QuantumRange*Sa;
      break;
    }
    case AtopCompositeOp:
    {
      (*pixel)=(double) QuantumRange*(Sca*Da+Dca*(1.0-Sa));
      break;
    }
    case BlendCompositeOp:
    {
      (*pixel)=gamma*(source_dissolve*Sa*Sc+canvas_dissolve*Da*Dc);
      break;
    }
    case BlurCompositeOp:
    {
      (*pixel)=Sc;
      break;
    }
    case BumpmapCompositeOp:
    {
      if (fabs((double) QuantumRange*Sa-(double) TransparentAlpha) < MagickEpsilon)
        {
          (*pixel)=Dc;
          break;
        }
      (*pixel)=(QuantumScale*Si)*Dc;
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorChangeMaskToColorBurn(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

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

  MagickRealType
    blend = 0.0,
    D = 0.0,
    S = 0.0;

  switch (compose)
  {
    case ChangeMaskCompositeOp:
    {
      (*pixel)=Dc;
      break;
    }
    case ClearCompositeOp:
    {
      (*pixel)=0.0;
      break;
    }
    case ColorBurnCompositeOp:
    {
      D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
      S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
      if (fabs(S) < MagickEpsilon)
        blend=0.0;
      else
        blend=MagickMin(1.0,MagickMax(0.0,1.0-(1.0-D)/S));
      (*pixel)=(double) QuantumRange*gamma*RoundToUnity(Sa*Da*blend+Sa*
        (1.0-Da)*S+Da*(1.0-Sa)*D);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorColorDodge(const CompositeRowInputs *row,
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
    case ColorDodgeCompositeOp:
    {
      if (Sa > 0.0)
        S=RoundToUnity(Sca/Sa);
      else
        S=0.0;
      if (Da > 0.0)
        D=RoundToUnity(Dca/Da);
      else
        D=0.0;
      blend=GetColorDodgeBlend(S,D);
      (*pixel)=(double) QuantumRange*gamma*(Sa*Da*blend+Sca*(1.0-Da)+Dca*
        (1.0-Sa));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorColorize(const CompositeRowInputs *row,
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
    blue = 0.0,
    chroma = 0.0,
    green = 0.0,
    hue = 0.0,
    luma = 0.0,
    red = 0.0,
    sans = 0.0;

  switch (compose)
  {
    case ColorizeCompositeOp:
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
        white_luminance,illuminant,&sans,&sans,&luma);
      ConvertRGBToGeneric(colorspace,(double) (*source_pixel).red,
        (double) (*source_pixel).green,(double) (*source_pixel).blue,
        white_luminance,illuminant,&hue,&chroma,&sans);
      {
        const GenericToRGBInput
          generic = { colorspace, hue, chroma, luma, white_luminance,
            illuminant, (&red), (&green), (&blue) };

        ConvertGenericToRGB(&generic);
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

static void CompositeChannelRangeUndefinedToColorize(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= BumpmapCompositeOp)
    {
      CompositeChannelColorUndefinedToBumpmap(row,authentic,tile,pixel);
      return;
    }
  if (compose <= ColorBurnCompositeOp)
    {
      CompositeChannelColorChangeMaskToColorBurn(row,authentic,tile,pixel);
      return;
    }
  if (compose <= ColorDodgeCompositeOp)
    {
      CompositeChannelColorColorDodge(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorColorize(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
