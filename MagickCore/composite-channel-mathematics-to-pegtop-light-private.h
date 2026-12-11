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
  of CompositeChannelColor: CompositeChannelColorModulusAdd,
  CompositeChannelNodeModulusAdd, CompositeChannelColorMathematics,
  CompositeChannelNodeMathematics, CompositeChannelColorOutToOver,
  CompositeChannelColorPegtopLight. composite-image.c includes this header
  only, directly after
  composite-channel-modulus-subtract-to-multiply-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_MATHEMATICS_TO_PEGTOP_LIGHT_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_MATHEMATICS_TO_PEGTOP_LIGHT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorModulusAdd(const CompositeRowInputs *row,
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
      (*pixel)=(Quantum) QuantumRange*((Sc+Dc)-floor(Sc+Dc));
      return;
    }
  (*pixel)=(Quantum) QuantumRange*((Sca+Dca)-floor(Sca+Dca));
}

static void CompositeChannelNodeModulusAdd(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == ModulusAddCompositeOp)
    {
      CompositeChannelColorModulusAdd(row,authentic,tile,pixel);
      return;
    }
  if (compose > ModulusAddCompositeOp)
    {
      CompositeChannelNodeModulusSubtract(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeMinusDst(row,authentic,tile,pixel);
}

static void CompositeChannelColorMathematics(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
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
      return;
    }
  (*pixel)=(double) QuantumRange*gamma*(geometry_info.rho*Sca*Dca+
    geometry_info.sigma*Sca*Da+geometry_info.xi*Dca*Sa+
    geometry_info.psi*Sa*Da+Sca*(1.0-Da)+Dca*(1.0-Sa));
}

static void CompositeChannelNodeMathematics(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == MathematicsCompositeOp)
    {
      CompositeChannelColorMathematics(row,authentic,tile,pixel);
      return;
    }
  if (compose > MathematicsCompositeOp)
    {
      CompositeChannelNodeModulusAdd(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelNodeLinearBurn(row,authentic,tile,pixel);
}

static void CompositeChannelColorOutToOver(const CompositeRowInputs *row,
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
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorPegtopLight(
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
    blend = 0.0;

  magick_unreferenced(row);

  if (fabs((double) Da) < MagickEpsilon)
    {
      (*pixel)=(double) QuantumRange*gamma*Sca;
      return;
    }
  blend=GetPegtopLightBlend(Sca,Da,Dca);
  (*pixel)=(double) QuantumRange*gamma*(RoundToUnity(blend)*Da*Sa+Dca*
    (1.0-Sa));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
