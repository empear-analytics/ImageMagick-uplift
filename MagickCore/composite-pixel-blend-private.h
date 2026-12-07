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

  MagickCore private alpha composite plus method for pixel infos;
  included by composite-private.h only.
*/
#ifndef MAGICKCORE_COMPOSITE_PIXEL_BLEND_PRIVATE_H
#define MAGICKCORE_COMPOSITE_PIXEL_BLEND_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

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

static inline void CompositePixelInfoPlus(const CompositePixelInfoPair *pair,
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
    Add two pixels with the given opacities.
  */
  Sa=QuantumScale*alpha;
  Da=QuantumScale*beta;
  gamma=RoundToUnity(Sa+Da);  /* 'Plus' blending -- not 'Over' blending */
  composite->alpha=(double) QuantumRange*RoundToUnity(gamma);
  gamma=MagickSafeReciprocal(gamma);
  composite->red=gamma*(Sa*p->red+Da*q->red);
  composite->green=gamma*(Sa*p->green+Da*q->green);
  composite->blue=gamma*(Sa*p->blue+Da*q->blue);
  if (q->colorspace == CMYKColorspace)
    composite->black=gamma*(Sa*p->black+Da*q->black);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
