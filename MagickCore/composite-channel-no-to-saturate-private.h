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
  CompositeChannelRangeNoToSaturate, which CompositeChannelColor reaches for
  the operators from NoCompositeOp to SaturateCompositeOp, and the selections
  it calls for each run of them. composite-image.c includes this header only,
  directly after composite-channel-mathematics-to-multiply-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_NO_TO_SATURATE_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_NO_TO_SATURATE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorNoToOverlay(const CompositeRowInputs *row,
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

  switch (compose)
  {
    case NoCompositeOp:
    {
      (*pixel)=(double) QuantumRange*Dca;
      break;
    }
    case OutCompositeOp:
    {
      (*pixel)=(double) QuantumRange*(Sca*(1.0-Da));
      break;
    }
    case OverCompositeOp:
    {
      if ((Sa+Da*(1.0-Sa)) <= MagickEpsilon)
        (*pixel)=0.0;
      else
        (*pixel)=(double) QuantumRange*gamma*((Sca+Dca*(1.0-Sa))/
          (Sa+Da*(1.0-Sa)));
      break;
    }
    case OverlayCompositeOp:
    {
      if ((2.0*Dca) < Da)
        {
          (*pixel)=(double) QuantumRange*gamma*(2.0*Dca*Sca+Dca*(1.0-Sa)+
            Sca*(1.0-Da));
          break;
        }
      (*pixel)=(double) QuantumRange*gamma*(Da*Sa-2.0*(Sa-Sca)*(Da-Dca)+Dca*
        (1.0-Sa)+Sca*(1.0-Da));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorPegtopLightToPinLight(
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
    case PegtopLightCompositeOp:
    {
      if (fabs((double) Da) < MagickEpsilon)
        {
          (*pixel)=(double) QuantumRange*gamma*Sca;
          break;
        }
      blend=GetPegtopLightBlend(Sca,Da,Dca);
      (*pixel)=(double) QuantumRange*gamma*(RoundToUnity(blend)*Da*Sa+Dca*
        (1.0-Sa));
      break;
    }
    case PinLightCompositeOp:
    {
      /*
        Adobe Pin Light (colors in [0,1]):

          if (Cs <= 0.5)
            f = min(Cd, 2*Cs);
          else
            f = max(Cd, 2*Cs - 1);
      */
      D=(Da > 0.0) ? RoundToUnity(Dca/Da) : 0.0;
      S=(Sa > 0.0) ? RoundToUnity(Sca/Sa) : 0.0;
      if (S <= 0.5)
        blend=MagickMin(D,2.0*S);
      else
        blend=MagickMax(D,2.0*S-1.0);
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

static void CompositeChannelColorPlusToReplace(const CompositeRowInputs *row,
  const CompositePixelInputs *magick_unused(authentic),
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickBooleanType
    compose_sync = row->compose_sync;

  const MagickRealType
    Dc = tile->Dc,
    Dca = tile->Dca,
    Sc = tile->Sc,
    Sca = tile->Sca;

  magick_unreferenced(authentic);

  switch (compose)
  {
    case ReplaceCompositeOp:
    {
      (*pixel)=(double) QuantumRange*Sca;
      break;
    }
    case PlusCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
          (*pixel)=(double) QuantumRange*(Sc+Dc);
          break;
        }
      (*pixel)=(double) QuantumRange*(Sca+Dca);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorSaturate(const CompositeRowInputs *row,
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
    case SaturateCompositeOp:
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
        white_luminance,illuminant,&sans,&chroma,&sans);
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

static void CompositeChannelRangeNoToSaturate(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= OverlayCompositeOp)
    {
      CompositeChannelColorNoToOverlay(row,authentic,tile,pixel);
      return;
    }
  if (compose <= PinLightCompositeOp)
    {
      CompositeChannelColorPegtopLightToPinLight(row,authentic,tile,pixel);
      return;
    }
  if (compose <= ReplaceCompositeOp)
    {
      CompositeChannelColorPlusToReplace(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorSaturate(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
