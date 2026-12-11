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
  of CompositeChannelColor: CompositeChannelNodeClear,
  CompositeChannelColorBumpmap, CompositeChannelNodeBumpmap,
  CompositeChannelColorColorize, CompositeChannelColorCopyBlueToCopy.
  composite-image.c includes this header only, directly after
  composite-channel-undefined-to-color-burn-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_BUMPMAP_TO_COPY_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_BUMPMAP_TO_COPY_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelNodeClear(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == ClearCompositeOp)
    {
      (*pixel)=0.0;
      return;
    }
  if (compose > ClearCompositeOp)
    {
      CompositeChannelColorColorBurn(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorChangeMask(row,authentic,tile,pixel);
}

static void CompositeChannelColorBumpmap(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const MagickRealType
    Sa = authentic->Sa,
    Si = authentic->Si;

  const MagickRealType
    Dc = tile->Dc;

  magick_unreferenced(row);

  if (fabs((double) QuantumRange*Sa-(double) TransparentAlpha) < MagickEpsilon)
    {
      (*pixel)=Dc;
      return;
    }
  (*pixel)=(QuantumScale*Si)*Dc;
}

static void CompositeChannelNodeBumpmap(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == BumpmapCompositeOp)
    {
      CompositeChannelColorBumpmap(row,authentic,tile,pixel);
      return;
    }
  if (compose > BumpmapCompositeOp)
    {
      CompositeChannelNodeClear(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeAtop(row,authentic,tile,pixel);
}

static void CompositeChannelColorColorize(const CompositeRowInputs *row,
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
    white_luminance,illuminant,&sans,&sans,&luma);
  ConvertRGBToGeneric(colorspace,(double) (*source_pixel).red,
    (double) (*source_pixel).green,(double) (*source_pixel).blue,
    white_luminance,illuminant,&hue,&chroma,&sans);
  {
    const GenericToRGBContext
      generic = { colorspace, white_luminance, illuminant, (&red),
        (&green), (&blue) };

    ConvertGenericToRGB(&generic,hue,chroma,luma);
  }
  (*pixel)=GetCompositeChannelColor(tile,red,green,blue);
}

static void CompositeChannelColorCopyBlueToCopy(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  Image
    *const source_image = row->source_image;

  const CompositeOperator
    compose = row->compose;

  const Quantum
    *const p = authentic->p;

  const PixelChannel
    channel = tile->channel;

  const MagickRealType
    Sc = tile->Sc,
    Sca = tile->Sca;

  switch (compose)
  {
    case CopyCompositeOp:
    {
      (*pixel)=(double) QuantumRange*Sca;
      break;
    }
    case CopyBlueCompositeOp:
    {
      if (channel == BluePixelChannel)
        (*pixel)=(MagickRealType) GetPixelBlue(source_image,p);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
