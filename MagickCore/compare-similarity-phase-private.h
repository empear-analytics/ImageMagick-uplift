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

  MagickCore private methods of compare-similarity-private.h: the PHASE, PHASH, PSNR and RMSE similarity measures, from GetEdgeCorrelationSurface to GetRMSESimilarity, with the PHASE measure in compare-similarity-phase-correlation-private.h, named where it stood; included by that header only.
*/
#ifndef MAGICKCORE_COMPARE_SIMILARITY_PHASE_PRIVATE_H
#define MAGICKCORE_COMPARE_SIMILARITY_PHASE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

#include "MagickCore/compare-similarity-phase-correlation-private.h"

static inline double AddPHashDifferences(
  const ChannelPerceptualHash *channel_phash,
  const ChannelPerceptualHash *reconstruct_phash,const ssize_t i,
  double difference)
{
  ssize_t
    j;

  for (j=0; j < (ssize_t) channel_phash[0].number_colorspaces; j++)
  {
    double
      alpha,
      beta;

    ssize_t
      k;

    for (k=0; k < MaximumNumberOfPerceptualHashes; k++)
    {
      double
        error;

      alpha=channel_phash[i].phash[j][k];
      beta=reconstruct_phash[i].phash[j][k];
      error=beta-alpha;
      if (IsNaN(error) != 0)
        error=0.0;
      difference+=error*error;
    }
  }
  return(difference);
}

static inline void NormalizePHashSimilarity(const Image *image,
  const Image *reconstruct_image,const ChannelPerceptualHash *channel_phash,
  double *similarity)
{
  ssize_t
    i;

  for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
  {
    PixelChannel channel = GetPixelChannelChannel(image,i);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    PixelTrait reconstruct_traits = GetPixelChannelTraits(reconstruct_image,
      channel);
    if (((traits & UpdatePixelTrait) == 0) ||
        ((reconstruct_traits & UpdatePixelTrait) == 0))
      continue;
    similarity[i]=sqrt(similarity[i]/(double)
      channel_phash[0].number_colorspaces);
  }
  similarity[CompositePixelChannel]=sqrt(similarity[CompositePixelChannel]/
    (double) channel_phash[0].number_colorspaces);
}

static inline MagickBooleanType IsChannelSkipped(const PixelTrait traits,
  const PixelTrait reconstruct_traits)
{
  return((((traits & UpdatePixelTrait) == 0) ||
    ((reconstruct_traits & UpdatePixelTrait) == 0)) ? MagickTrue : MagickFalse);
}

static inline MagickBooleanType GetPHASHSimilarity(const Image *image,
  const Image *reconstruct_image,double *similarity,ExceptionInfo *exception)
{
  ChannelPerceptualHash
    *channel_phash,
    *reconstruct_phash;

  const char
    *artifact;

  ssize_t
    channels = 0,
    i;

  /*
    Compute the perceptual hash similarity.
  */
  channel_phash=GetImagePerceptualHash(image,exception);
  if (channel_phash == (ChannelPerceptualHash *) NULL)
    return(MagickFalse);
  reconstruct_phash=GetImagePerceptualHash(reconstruct_image,exception);
  if (reconstruct_phash == (ChannelPerceptualHash *) NULL)
    {
      channel_phash=(ChannelPerceptualHash *) RelinquishMagickMemory(
        channel_phash);
      return(MagickFalse);
    }
  for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
  {
    double
      difference = 0.0;

    PixelChannel channel = GetPixelChannelChannel(image,i);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    PixelTrait reconstruct_traits = GetPixelChannelTraits(reconstruct_image,
      channel);
    if (IsChannelSkipped(traits,reconstruct_traits) != MagickFalse)
      continue;
    difference=AddPHashDifferences(channel_phash,reconstruct_phash,i,
      difference);
    similarity[i]+=difference;
    similarity[CompositePixelChannel]+=difference;
    channels++;
  }
  if (channels != 0)
    similarity[CompositePixelChannel]/=(double) channels;
  artifact=GetImageArtifact(image,"phash:normalize");
  if (IsStringTrue(artifact) != MagickFalse)
    NormalizePHashSimilarity(image,reconstruct_image,channel_phash,
      similarity);
  /*
    Free resources.
  */
  reconstruct_phash=(ChannelPerceptualHash *) RelinquishMagickMemory(
    reconstruct_phash);
  channel_phash=(ChannelPerceptualHash *) RelinquishMagickMemory(channel_phash);
  return(MagickTrue);
}

static inline double GetPSNRChannelSimilarity(const double value)
{
  return(10.0*MagickSafeLog10(MagickSafeReciprocal(value))/
    MagickSafePSNRRecipicol(10.0));
}

typedef double
  (*ChannelSimilarityMethod)(const double);

typedef struct _MSEChannelMethod
{
  ChannelSimilarityMethod
    method;

  const Image
    *image;
} MSEChannelMethod;

static inline MagickBooleanType GetMSEMethodSimilarity(
  const MSEChannelMethod *channel_method,const Image *reconstruct_image,
  double *similarity,ExceptionInfo *exception)
{
  const ChannelSimilarityMethod
    method = channel_method->method;

  const Image
    *const image = channel_method->image;

  MagickBooleanType
    status = MagickTrue;

  ssize_t
    i;

  /*
    Compute the mean squared error similarity, then apply the method to each
    channel.
  */
  status=GetMSESimilarity(image,reconstruct_image,similarity,exception);
  for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
  {
    PixelChannel channel = GetPixelChannelChannel(image,i);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    PixelTrait reconstruct_traits = GetPixelChannelTraits(reconstruct_image,
      channel);
    if (((traits & UpdatePixelTrait) == 0) ||
        ((reconstruct_traits & UpdatePixelTrait) == 0))
      continue;
    similarity[i]=method(similarity[i]);
  }
  similarity[CompositePixelChannel]=method(
    similarity[CompositePixelChannel]);
  return(status);
}

static inline MagickBooleanType GetPSNRSimilarity(const Image *image,
  const Image *reconstruct_image,double *similarity,ExceptionInfo *exception)
{
  const MSEChannelMethod
    channel_method = { GetPSNRChannelSimilarity, image };

  /*
    Compute the peak signal-to-noise ratio similarity.
  */
  return(GetMSEMethodSimilarity(&channel_method,reconstruct_image,similarity,
    exception));
}

#define RMSESquareRoot(x)  sqrt((x) < 0.0 ? 0.0 : (x))

static inline double GetRMSEChannelSimilarity(const double value)
{
  return(RMSESquareRoot(value));
}

static inline MagickBooleanType GetRMSESimilarity(const Image *image,
  const Image *reconstruct_image,double *similarity,ExceptionInfo *exception)
{
  const MSEChannelMethod
    channel_method = { GetRMSEChannelSimilarity, image };

  /*
    Compute the root mean-squared error similarity.
  */
  return(GetMSEMethodSimilarity(&channel_method,reconstruct_image,similarity,
    exception));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
