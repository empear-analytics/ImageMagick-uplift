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

  MagickCore private methods of compare-similarity-private.h: the correlation totals and the DPC similarity measure, from SimilarityImageTag to GetDPCSimilarity; included by that header only.
*/
#ifndef MAGICKCORE_COMPARE_SIMILARITY_CORRELATION_PRIVATE_H
#define MAGICKCORE_COMPARE_SIMILARITY_CORRELATION_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

#define SimilarityImageTag  "Similarity/Image"

typedef struct _CorrelationTotals
{
  const Image
    *image,
    *reconstruct_image;

  ChannelStatistics
    *image_statistics,
    *reconstruct_statistics;

  double
    *similarity,
    *norm,
    *reconstruct_norm;
} CorrelationTotals;

static void MergeCorrelationTotals(const Image *image,
  const Image *reconstruct_image,const CorrelationSums *sums,
  const CorrelationSums *merged)
{
  double
    *const channel_similarity = sums->channel_similarity,
    *const channel_norm = sums->channel_norm,
    *const channel_reconstruct_norm = sums->channel_reconstruct_norm,
    *const similarity = merged->channel_similarity,
    *const norm = merged->channel_norm,
    *const reconstruct_norm = merged->channel_reconstruct_norm;

  ssize_t
    j;

  for (j=0; j < (ssize_t) GetPixelChannels(image); j++)
  {
    PixelChannel channel = GetPixelChannelChannel(image,j);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    PixelTrait reconstruct_traits = GetPixelChannelTraits(reconstruct_image,
      channel);
    if (((traits & UpdatePixelTrait) == 0) ||
        ((reconstruct_traits & UpdatePixelTrait) == 0))
      continue;
    similarity[j]+=channel_similarity[j];
    similarity[CompositePixelChannel]+=channel_similarity[j];
    norm[j]+=channel_norm[j];
    norm[CompositePixelChannel]+=channel_norm[j];
    reconstruct_norm[j]+=channel_reconstruct_norm[j];
    reconstruct_norm[CompositePixelChannel]+=channel_reconstruct_norm[j];
  }
}

static inline void SetCorrelationProgress(const Image *image,
  const MagickOffsetType progress,const size_t rows,MagickBooleanType *status)
{
  MagickBooleanType
    proceed;

  proceed=SetImageProgress(image,SimilarityImageTag,progress,rows);
  if (proceed == MagickFalse)
    (*status)=MagickFalse;
}

static inline void MergeCorrelationTotalsCritical(const Image *image,
  const Image *reconstruct_image,const CorrelationSums sums,
  const CorrelationSums merged)
{
#if defined(MAGICKCORE_OPENMP_SUPPORT)
  #pragma omp critical (MagickCore_GetCorrelationTotals)
#endif
  {
    MergeCorrelationTotals(image,reconstruct_image,&sums,&merged);
  }
}

typedef struct _CorrelationRowViews
{
  CacheView
    *image_view,
    *reconstruct_view;

  ssize_t
    y;

  size_t
    columns;

  ExceptionInfo
    *exception;
} CorrelationRowViews;

static MagickBooleanType GetCorrelationRowPixels(
  const CorrelationRowViews *views,const Quantum *magick_restrict *p,
  const Quantum *magick_restrict *q,MagickBooleanType *status)
{
  (*p)=GetCacheViewVirtualPixels(views->image_view,0,views->y,views->columns,1,
    views->exception);
  (*q)=GetCacheViewVirtualPixels(views->reconstruct_view,0,views->y,
    views->columns,1,views->exception);
  if (((*p) == (const Quantum *) NULL) || ((*q) == (const Quantum *) NULL))
    {
      (*status)=MagickFalse;
      return(MagickFalse);
    }
  return(MagickTrue);
}

static MagickBooleanType GetCorrelationTotals(const CorrelationTotals *totals,
  ExceptionInfo *exception)
{
  const Image
    *const image = totals->image,
    *const reconstruct_image = totals->reconstruct_image;

  ChannelStatistics
    *const image_statistics = totals->image_statistics,
    *const reconstruct_statistics = totals->reconstruct_statistics;

  double
    *const similarity = totals->similarity,
    *const norm = totals->norm,
    *const reconstruct_norm = totals->reconstruct_norm;

  CacheView
    *image_view,
    *reconstruct_view;

  MagickBooleanType
    status = MagickTrue;

  MagickOffsetType
    progress = 0;

  size_t
    columns,
    rows;

  ssize_t
    y;

  const CorrelationSums
    merged = { similarity, norm, reconstruct_norm };

  SetImageCompareBounds(image,reconstruct_image,&columns,&rows);
  image_view=AcquireVirtualCacheView(image,exception);
  reconstruct_view=AcquireVirtualCacheView(reconstruct_image,exception);
#if defined(MAGICKCORE_OPENMP_SUPPORT)
  #pragma omp parallel for schedule(static) shared(norm,reconstruct_norm,similarity,status) \
    magick_number_threads(image,image,rows,1)
#endif
  for (y=0; y < (ssize_t) rows; y++)
  {
    const Quantum
      *magick_restrict p,
      *magick_restrict q;

    double
      channel_norm[MaxPixelChannels+1] = { 0.0 },
      channel_reconstruct_norm[MaxPixelChannels+1] = { 0.0 },
      channel_similarity[MaxPixelChannels+1] = { 0.0 };

    const CorrelationSums
      sums = { channel_similarity, channel_norm,
        channel_reconstruct_norm };

    const CorrelationRow
      row = { image, reconstruct_image, columns, image_statistics,
        reconstruct_statistics };

    const CorrelationRowViews
      views = { image_view, reconstruct_view, y, columns, exception };

    if (GetCorrelationRowPixels(&views,&p,&q,&status) == MagickFalse)
      continue;
    AccumulateCorrelationRow(&row,p,q,sums);
    MergeCorrelationTotalsCritical(image,reconstruct_image,sums,merged);
    if (image->progress_monitor != (MagickProgressMonitor) NULL)
      {
#if defined(MAGICKCORE_OPENMP_SUPPORT)
        #pragma omp atomic
#endif
        progress++;
        SetCorrelationProgress(image,progress,rows,&status);
      }
  }
  reconstruct_view=DestroyCacheView(reconstruct_view);
  image_view=DestroyCacheView(image_view);
  return(status);
}

static inline MagickBooleanType GetDPCSimilarity(const Image *image,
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
    norm[MaxPixelChannels+1] = { 0.0 },
    reconstruct_norm[MaxPixelChannels+1] = { 0.0 };

  MagickBooleanType
    status = MagickTrue;

  ssize_t
    k;

  /*
    Compute the dot product correlation similarity.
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
  totals.norm=norm;
  totals.reconstruct_norm=reconstruct_norm;
  status=GetCorrelationTotals(&totals,exception);
  /*
    Compute dot product correlation: divide by mean.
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
    similarity[k]*=MagickSafeReciprocal(sqrt(norm[k]*reconstruct_norm[k]));
  }
  similarity[CompositePixelChannel]*=MagickSafeReciprocal(sqrt(
    norm[CompositePixelChannel]*reconstruct_norm[CompositePixelChannel]));
  /*
    Free resources.
  */
  reconstruct_statistics=(ChannelStatistics *) RelinquishMagickMemory(
    reconstruct_statistics);
  image_statistics=(ChannelStatistics *) RelinquishMagickMemory(
    image_statistics);
  return(status);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
