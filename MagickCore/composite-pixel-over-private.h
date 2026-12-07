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

  MagickCore private alpha composite over methods for pixels; included by
  composite-private.h only.
*/
#ifndef MAGICKCORE_COMPOSITE_PIXEL_OVER_PRIVATE_H
#define MAGICKCORE_COMPOSITE_PIXEL_OVER_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

/*
  ImageMagick Alpha Composite Inline Methods (special export)
*/
static inline double MagickOver_(const double p,const double alpha,
  const double q,const double beta)
{
  double
    Da,
    Sa;

  Sa=QuantumScale*alpha;
  Da=QuantumScale*beta;
  return(Sa*p+Da*q*(1.0-Sa));
}

static inline double RoundToUnity(const double value)
{
  return(value < 0.0 ? 0.0 : (value > 1.0) ? 1.0 : value);
}

typedef struct _CompositePixelOverPair
{
  const PixelInfo
    *p;

  const double
    alpha;

  const Quantum
    *q;

  const double
    beta;
} CompositePixelOverPair;

static inline CompositePixelOverPair CompositePixelOverPairOf(
  const PixelInfo *p,const double alpha,const Quantum *q,const double beta)
{
  const CompositePixelOverPair
    pair = { p, alpha, q, beta };

  return(pair);
}

typedef struct _CompositePixelOverChannel
{
  PixelChannel
    channel;

  ssize_t
    i;

  const PixelInfo
    *p;

  double
    alpha;

  const Quantum
    *q;

  double
    beta,
    gamma,
    Sa,
    Da;

  Quantum
    *composite;
} CompositePixelOverChannel;

static inline void CompositePixelOverOtherChannel(
  const CompositePixelOverChannel *name)
{
  const PixelChannel
    channel = name->channel;

  const ssize_t
    i = name->i;

  const PixelInfo
    *p = name->p;

  const double
    alpha = name->alpha;

  const Quantum
    *q = name->q;

  const double
    beta = name->beta,
    gamma = name->gamma,
    Sa = name->Sa,
    Da = name->Da;

  Quantum
    *composite = name->composite;

  switch (channel)
  {
    case BlackPixelChannel:
    {
      composite[i]=ClampToQuantum(gamma*MagickOver_((double) p->black,alpha,
        (double) q[i],beta));
      break;
    }
    case AlphaPixelChannel:
    {
      composite[i]=ClampToQuantum((double) QuantumRange*
        RoundToUnity(Sa+Da-Sa*Da));
      break;
    }
    default:
    {
      composite[i]=q[i];
      break;
    }
  }
}

static inline void CompositePixelOver(const Image *image,
  const CompositePixelOverPair blend,Quantum *composite)
{
  const PixelInfo
    *p = blend.p;

  const Quantum
    *q = blend.q;

  const double
    alpha = blend.alpha,
    beta = blend.beta;

  double
    Da,
    gamma,
    Sa;

  ssize_t
    i;

  /*
    Compose pixel p over pixel q with the given alpha.
  */
  Sa=QuantumScale*alpha;
  Da=QuantumScale*beta;
  gamma=Sa+Da-Sa*Da;
  gamma=MagickSafeReciprocal(gamma);
  for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
  {
    PixelChannel
      channel;

    PixelTrait
      traits;

    channel=GetPixelChannelChannel(image,i);
    traits=GetPixelChannelTraits(image,channel);
    if (traits == UndefinedPixelTrait)
      continue;
    switch (channel)
    {
      case RedPixelChannel:
      {
        composite[i]=ClampToQuantum(gamma*MagickOver_((double) p->red,alpha,
          (double) q[i],beta));
        break;
      }
      case GreenPixelChannel:
      {
        composite[i]=ClampToQuantum(gamma*MagickOver_((double) p->green,alpha,
          (double) q[i],beta));
        break;
      }
      case BluePixelChannel:
      {
        composite[i]=ClampToQuantum(gamma*MagickOver_((double) p->blue,alpha,
          (double) q[i],beta));
        break;
      }
      default:
      {
        const CompositePixelOverChannel
          name = { channel, i, p, alpha, q, beta, gamma, Sa, Da, composite };

        CompositePixelOverOtherChannel(&name);
        break;
      }
    }
  }
}

typedef struct _CompositePixelInfoPair
{
  const PixelInfo
    *p;

  const double
    alpha;

  const PixelInfo
    *q;

  const double
    beta;
} CompositePixelInfoPair;

static inline CompositePixelInfoPair CompositePixelInfoPairOf(
  const PixelInfo *p,const double alpha,const PixelInfo *q,const double beta)
{
  const CompositePixelInfoPair
    pair = { p, alpha, q, beta };

  return(pair);
}

static inline void CompositePixelInfoOver(const CompositePixelInfoPair *pair,
  PixelInfo *composite)
{
  const PixelInfo
    *p = pair->p,
    *q = pair->q;

  const double
    alpha = pair->alpha,
    beta = pair->beta;

  double
    Da,
    gamma,
    Sa;

  /*
    Compose pixel p over pixel q with the given opacities.
  */
  Sa=QuantumScale*alpha;
  Da=QuantumScale*beta,
  gamma=Sa+Da-Sa*Da;
  composite->alpha=(double) QuantumRange*RoundToUnity(gamma);
  gamma=MagickSafeReciprocal(gamma);
  composite->red=gamma*MagickOver_(p->red,alpha,q->red,beta);
  composite->green=gamma*MagickOver_(p->green,alpha,q->green,beta);
  composite->blue=gamma*MagickOver_(p->blue,alpha,q->blue,beta);
  if (q->colorspace == CMYKColorspace)
    composite->black=gamma*MagickOver_(p->black,alpha,q->black,beta);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
