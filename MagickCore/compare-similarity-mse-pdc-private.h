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

  MagickCore private methods of compare-similarity-metric-private.h: the MSE,
  NCC, PA and PDC similarity measures, from AccumulateMSEPixel to
  AccumulatePDCPixel; included by that header only, on the line where these
  items stood.
*/
#ifndef MAGICKCORE_COMPARE_SIMILARITY_MSE_PDC_PRIVATE_H
#define MAGICKCORE_COMPARE_SIMILARITY_MSE_PDC_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline void AccumulateMSEPixel(const ComparePixels *pixels,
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
      error;

    PixelChannel channel = GetPixelChannelChannel(image,i);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    PixelTrait reconstruct_traits = GetPixelChannelTraits(reconstruct_image,
      channel);
    if (((traits & UpdatePixelTrait) == 0) ||
        ((reconstruct_traits & UpdatePixelTrait) == 0))
      continue;
    if (channel == AlphaPixelChannel)
      error=QuantumScale*((double) p[i]-(double) GetPixelChannel(
        reconstruct_image,channel,q));
    else
      error=QuantumScale*(Sa*(double) p[i]-Da*(double) GetPixelChannel(
        reconstruct_image,channel,q));
    channel_similarity[i]+=error*error;
    channel_similarity[CompositePixelChannel]+=error*error;
  }
}

static inline MagickBooleanType GetMSESimilarity(const Image *image,
  const Image *reconstruct_image,double *similarity,ExceptionInfo *exception)
{
  const PixelMetricInfo
    info = { image, reconstruct_image, MeanSquaredErrorMetric,
      0.0 };

  /*
    Compute the mean sequared error similarity.
  */
  return(GetNormalizedMetricSimilarity(&info,similarity,exception));
}

static inline MagickBooleanType GetNCCSimilarity(const Image *image,
  const Image *reconstruct_image,double *similarity,ExceptionInfo *exception)
{
  ChannelStatistics
    *image_statistics,
    *reconstruct_statistics;

  CorrelationStatisticsTargets
    targets;

  CorrelationTotals
    totals;

  double
    reconstruct_variance[MaxPixelChannels+1] = { 0.0 },
    variance[MaxPixelChannels+1] = { 0.0 };

  MagickBooleanType
    status = MagickTrue;

  ssize_t
    k;

  /*
    Compute the normalized criss-correlation similarity.
  */
  targets.image_statistics=(&image_statistics);
  targets.reconstruct_statistics=(&reconstruct_statistics);
  if (AcquireCorrelationStatistics(image,reconstruct_image,exception,
        &targets) == MagickFalse)
    return(MagickFalse);
  (void) memset(similarity,0,(MaxPixelChannels+1)*sizeof(*similarity));
  totals.image=image;
  totals.reconstruct_image=reconstruct_image;
  totals.image_statistics=image_statistics;
  totals.reconstruct_statistics=reconstruct_statistics;
  totals.similarity=similarity;
  totals.norm=variance;
  totals.reconstruct_norm=reconstruct_variance;
  status=GetCorrelationTotals(&totals,exception);
  /*
    Compute normalized cross correlation: divide by standard deviation.
  */
  for (k=0; k < (ssize_t) GetPixelChannels(image); k++)
  {
    PixelChannel channel = GetPixelChannelChannel(image,k);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    PixelTrait reconstruct_traits = GetPixelChannelTraits(reconstruct_image,
      channel);
    if (((traits & UpdatePixelTrait) == 0) ||
        ((reconstruct_traits & UpdatePixelTrait) == 0))
      continue;
    similarity[k]*=MagickSafeReciprocal(sqrt(variance[k])*
      sqrt(reconstruct_variance[k]));
  }
  similarity[CompositePixelChannel]*=MagickSafeReciprocal(sqrt(
    variance[CompositePixelChannel])*sqrt(
    reconstruct_variance[CompositePixelChannel]));
  /*
    Free resources.
  */
  reconstruct_statistics=(ChannelStatistics *) RelinquishMagickMemory(
    reconstruct_statistics);
  image_statistics=(ChannelStatistics *) RelinquishMagickMemory(
    image_statistics);
  return(status);
}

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

static inline MagickBooleanType
  GetClearedMetricSimilarity(const PixelMetricInfo,double *,ExceptionInfo *);

static inline MagickBooleanType GetPASimilarity(const Image *image,
  const Image *reconstruct_image,double *similarity,ExceptionInfo *exception)
{
  const PixelMetricInfo
    info = { image, reconstruct_image, PeakAbsoluteErrorMetric,
      0.0 };

  /*
    Compute the peak absolute similarity.
  */
  return(GetClearedMetricSimilarity(info,similarity,exception));
}

static inline void AccumulatePDCPixel(const ComparePixels *pixels,const double fuzz,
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

  size_t
    count = 0;

  ssize_t
    i;

  Sa=QuantumScale*(double) GetPixelAlpha(image,p);
  Da=QuantumScale*(double) GetPixelAlpha(reconstruct_image,q);
  for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
  {
    double
      error;

    PixelChannel channel = GetPixelChannelChannel(image,i);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    PixelTrait reconstruct_traits = GetPixelChannelTraits(reconstruct_image,
      channel);
    if (((traits & UpdatePixelTrait) == 0) ||
        ((reconstruct_traits & UpdatePixelTrait) == 0))
      continue;
    if (channel == AlphaPixelChannel)
      error=(double) p[i]-(double) GetPixelChannel(reconstruct_image,
        channel,q);
    else
      error=Sa*(double) p[i]-Da*(double) GetPixelChannel(reconstruct_image,
        channel,q);
    if (MagickSafeSignificantError(error*error,fuzz) != MagickFalse)
      {
        channel_similarity[i]++;
        count++;
      }
  }
  if (count != 0)
    channel_similarity[CompositePixelChannel]++;
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
