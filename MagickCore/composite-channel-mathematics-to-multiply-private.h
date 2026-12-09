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
  CompositeChannelRangeMathematicsToMultiply, which CompositeChannelColor
  reaches for the operators from MathematicsCompositeOp to
  MultiplyCompositeOp, and the selections it calls for each run of them.
  composite-image.c includes this header only, directly after
  composite-channel-hue-to-luminize-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_MATHEMATICS_TO_MULTIPLY_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_MATHEMATICS_TO_MULTIPLY_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorMathematics(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  const MagickBooleanType
    compose_sync = row->compose_sync;

  const GeometryInfo
    geometry_info = row->geometry_info;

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

  switch (compose)
  {
    case MathematicsCompositeOp:
    {
      /*
        'Mathematics' a free form user control mathematical composition
        is defined as...

          f(Sc,Dc) = A*Sc*Dc + B*Sc + C*Dc + D

        Where the arguments A,B,C,D are (currently) passed to composite
        as a command separated 'geometry' string in "compose:args" image
        artifact.

           A = a->rho,   B = a->sigma,  C = a->xi,  D = a->psi

        Applying the SVG transparency formula (see above), we get...

         Dca' = Sa*Da*f(Sc,Dc) + Sca*(1.0-Da) + Dca*(1.0-Sa)

         Dca' = A*Sca*Dca + B*Sca*Da + C*Dca*Sa + D*Sa*Da + Sca*(1.0-Da) +
           Dca*(1.0-Sa)
      */
      if (compose_sync == MagickFalse)
        {
          (*pixel)=geometry_info.rho*Sc*Dc+geometry_info.sigma*Sc+
            geometry_info.xi*Dc+geometry_info.psi;
          break;
        }
      (*pixel)=(double) QuantumRange*gamma*(geometry_info.rho*Sca*Dca+
        geometry_info.sigma*Sca*Da+geometry_info.xi*Dca*Sa+
        geometry_info.psi*Sa*Da+Sca*(1.0-Da)+Dca*(1.0-Sa));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorMinusDstToMinusSrc(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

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

  switch (compose)
  {
    case MinusDstCompositeOp:
    {
     if (compose_sync == MagickFalse)
        {
          (*pixel)=Dc-Sc;
          break;
        }
      (*pixel)=gamma*(Sa*Sc+Da*Dc-2.0*Da*Dc*Sa);
      break;
    }
    case MinusSrcCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
          (*pixel)=Sc-Dc;
          break;
        }
      (*pixel)=gamma*(Da*Dc+Sa*Sc-2.0*Sa*Sc*Da);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorModulate(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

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
    Dc = tile->Dc,
    Sc = tile->Sc;

  MagickRealType
    blue = 0.0,
    chroma = 0.0,
    green = 0.0,
    hue = 0.0,
    luma = 0.0,
    red = 0.0;

  switch (compose)
  {
    case ModulateCompositeOp:
    {
      ssize_t
        offset;

      if (fabs((double) QuantumRange*Sa-(double) TransparentAlpha) < MagickEpsilon)
        {
          (*pixel)=Dc;
          break;
        }
      offset=(ssize_t) (Si-midpoint);
      if (offset == 0)
        {
          (*pixel)=Dc;
          break;
        }
      ConvertRGBToGeneric(colorspace,(double) (*canvas_pixel).red,
        (double) (*canvas_pixel).green,(double) (*canvas_pixel).blue,
        white_luminance,illuminant,&hue,&chroma,&luma);
      luma+=(0.01*percent_luma*offset)/midpoint;
      chroma*=0.01*percent_chroma;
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

static void CompositeChannelColorModulusAddToMultiply(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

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

  const double
    gamma = tile->gamma;

  switch (compose)
  {
    case ModulusAddCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
          (*pixel)=(Quantum) QuantumRange*((Sc+Dc)-floor(Sc+Dc));
          break;
        }
      (*pixel)=(Quantum) QuantumRange*((Sca+Dca)-floor(Sca+Dca));
      break;
    }
    case ModulusSubtractCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
          (*pixel)=(Quantum) QuantumRange*((Sc-Dc)-floor(Sc-Dc));
          break;
        }
      (*pixel)=(Quantum) QuantumRange*((Sca-Dca)-floor(Sca-Dca));
      break;
    }
    case MultiplyCompositeOp:
    {
      if (compose_sync == MagickFalse)
        {
          (*pixel)=(double) QuantumRange*Sc*Dc;
          break;
        }
      (*pixel)=(double) QuantumRange*gamma*(Sca*Dca+Sca*(1.0-Da)+Dca*(1.0-Sa));
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelRangeMathematicsToMultiply(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose <= MathematicsCompositeOp)
    {
      CompositeChannelColorMathematics(row,authentic,tile,pixel);
      return;
    }
  if (compose <= MinusSrcCompositeOp)
    {
      CompositeChannelColorMinusDstToMinusSrc(row,authentic,tile,pixel);
      return;
    }
  if (compose <= ModulateCompositeOp)
    {
      CompositeChannelColorModulate(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorModulusAddToMultiply(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
