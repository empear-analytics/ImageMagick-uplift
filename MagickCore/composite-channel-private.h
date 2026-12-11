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

  MagickCore private composite channel color methods: CompositeChannelColor,
  which runs the pivot tree whose root is CompositeChannelNodeHue (the nodes
  compare the operator with their pivot, equal first, then greater), and
  CompositeChannelColorNo, CompositeChannelNodeNo, CompositeChannelColorHue.
  composite-image.c includes this header directly after
  composite-channel-src-out-to-rmse-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorNo(
  const CompositeRowInputs *magick_unused(row),
  const CompositePixelInputs *magick_unused(authentic),
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const MagickRealType
    Dca = tile->Dca;

  magick_unreferenced(row);
  magick_unreferenced(authentic);

  (*pixel)=(double) QuantumRange*Dca;
}

static void CompositeChannelNodeNo(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == NoCompositeOp)
    {
      CompositeChannelColorNo(row,authentic,tile,pixel);
      return;
    }
  if (compose > NoCompositeOp)
    {
      CompositeChannelNodeSrcOut(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeMathematics(row,authentic,tile,pixel);
}

static void CompositeChannelColorHue(const CompositeRowInputs *row,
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
    white_luminance,illuminant,&hue,&sans,&sans);
  {
    const GenericToRGBContext generic = { colorspace, white_luminance, illuminant, (&red), (&green), (&blue) };

    ConvertGenericToRGB(&generic,hue,chroma,luma);
  }
  (*pixel)=GetCompositeChannelColor(tile,red,green,blue);
}

static void CompositeChannelNodeHue(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == HueCompositeOp)
    {
      CompositeChannelColorHue(row,authentic,tile,pixel);
      return;
    }
  if (compose > HueCompositeOp)
    {
      CompositeChannelNodeNo(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeDarken(row,authentic,tile,pixel);
}

static void CompositeChannelColor(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  CompositeChannelNodeHue(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
