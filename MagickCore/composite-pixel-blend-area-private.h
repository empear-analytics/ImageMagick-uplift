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

  MagickCore private alpha composite area blend and blend methods for
  pixel infos; included by composite-private.h only.
*/
#ifndef MAGICKCORE_COMPOSITE_PIXEL_BLEND_AREA_PRIVATE_H
#define MAGICKCORE_COMPOSITE_PIXEL_BLEND_AREA_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline void CompositePixelInfoAreaBlend(
  const CompositePixelInfoPair blend,const double area,PixelInfo *composite)
{
  const PixelInfo
    *p = blend.p,
    *q = blend.q;

  const double
    alpha = blend.alpha,
    beta = blend.beta;

  const CompositePixelInfoPair
    pair = { p, (double) (1.0-area)*alpha, q, (double) (area*beta) };

  /*
    Blend pixel colors p and q by the amount given and area.
  */
  CompositePixelInfoPlus(&pair,composite);
}

static inline void CompositePixelInfoBlend(const CompositePixelInfoPair blend,
  PixelInfo *composite)
{
  const PixelInfo
    *p = blend.p,
    *q = blend.q;

  const double
    alpha = blend.alpha,
    beta = blend.beta;

  const CompositePixelInfoPair
    pair = { p, (double) (alpha*p->alpha), q, (double) (beta*q->alpha) };

  /*
    Blend pixel colors p and q by the amount given.
  */
  CompositePixelInfoPlus(&pair,composite);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
