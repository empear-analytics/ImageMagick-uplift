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

  MagickCore private methods of compare-similarity-metric-private.h: the PA pixel accumulator, AccumulatePAPixel; included by that header only, on the line where it stood.
*/
#ifndef MAGICKCORE_COMPARE_SIMILARITY_ACCUMULATE_PA_PRIVATE_H
#define MAGICKCORE_COMPARE_SIMILARITY_ACCUMULATE_PA_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline void AccumulatePAPixel(const ComparePixels *pixels,
  double *channel_similarity)
{
  const Image
    *image = pixels->image,
    *reconstruct_image = pixels->reconstruct_image;

  const Quantum
    *p = pixels->p,
    *q = pixels->q;

  double
    Da,
    Sa;

  ssize_t
    i;

  Sa=QuantumScale*(double) GetPixelAlpha(image,p);
  Da=QuantumScale*(double) GetPixelAlpha(reconstruct_image,q);
  for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
  {
    double
      distance;

    PixelChannel channel = GetPixelChannelChannel(image,i);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    PixelTrait reconstruct_traits = GetPixelChannelTraits(reconstruct_image,
      channel);
    if (((traits & UpdatePixelTrait) == 0) ||
        ((reconstruct_traits & UpdatePixelTrait) == 0))
      continue;
    if (channel == AlphaPixelChannel)
      distance=QuantumScale*fabs((double) p[i]-(double)
        GetPixelChannel(reconstruct_image,channel,q));
    else
      distance=QuantumScale*fabs(Sa*(double) p[i]-Da*(double) GetPixelChannel(
        reconstruct_image,channel,q));
    if (distance > channel_similarity[i])
      channel_similarity[i]=distance;
    if (distance > channel_similarity[CompositePixelChannel])
      channel_similarity[CompositePixelChannel]=distance;
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
