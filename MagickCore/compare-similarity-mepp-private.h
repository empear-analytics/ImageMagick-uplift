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

  MagickCore private methods of compare-similarity-metric-private.h: the MEPP similarity measure, from AccumulateMEPPPixel to GetMEPPSimilarity; included by that header only, on the line where these items stood.
*/
#ifndef MAGICKCORE_COMPARE_SIMILARITY_MEPP_PRIVATE_H
#define MAGICKCORE_COMPARE_SIMILARITY_MEPP_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline void AccumulateMEPPPixel(const ComparePixels *pixels,
  double *channel_similarity,double *channel_mean_error,
  double *channel_maximum_error)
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
      error=QuantumScale*fabs((double) p[i]-(double) GetPixelChannel(
        reconstruct_image,channel,q));
    else
      error=QuantumScale*fabs(Sa*(double) p[i]-Da*(double)
        GetPixelChannel(reconstruct_image,channel,q));
    channel_similarity[i]+=error;
    channel_similarity[CompositePixelChannel]+=error;
    *channel_mean_error+=error*error;
    if (error > *channel_maximum_error)
      *channel_maximum_error=error;
  }
}

typedef struct _MEPPRow
{
  const Image
    *image,
    *reconstruct_image;

  const Quantum
    *p,
    *q;

  size_t
    columns;

  double
    *channel_similarity;
} MEPPRow;

static inline void AccumulateMEPPRow(const MEPPRow *row,
  double *channel_mean_error,double *channel_maximum_error,
  double *channel_area)
{
  const Image
    *image = row->image,
    *reconstruct_image = row->reconstruct_image;

  const Quantum
    *magick_restrict p = row->p,
    *magick_restrict q = row->q;

  const size_t
    columns = row->columns;

  double
    *const channel_similarity = row->channel_similarity;

  ssize_t
    x;

  for (x=0; x < (ssize_t) columns; x++)
  {
    const ComparePixels pixels = { image, reconstruct_image, p, q };

    if ((GetPixelReadMask(image,p) <= (QuantumRange/2)) ||
        (GetPixelReadMask(reconstruct_image,q) <= (QuantumRange/2)))
      {
        p+=(ptrdiff_t) GetPixelChannels(image);
        q+=(ptrdiff_t) GetPixelChannels(reconstruct_image);
        continue;
      }
    AccumulateMEPPPixel(&pixels,channel_similarity,
      channel_mean_error,channel_maximum_error);
    (*channel_area)++;
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) GetPixelChannels(reconstruct_image);
  }
}

typedef struct _MEPPErrors
{
  double
    area,
    mean_error,
    maximum_error;
} MEPPErrors;

static inline void NormalizeMEPPSimilarity(Image *image,
  const Image *reconstruct_image,const MEPPErrors *errors,double *similarity)
{
  double
    area = errors->area;

  const double
    mean_error = errors->mean_error,
    maximum_error = errors->maximum_error;

  ssize_t
    channels = 0,
    k;

  area=MagickSafeReciprocal(area);
  for (k=0; k < (ssize_t) GetPixelChannels(image); k++)
  {
    PixelChannel channel = GetPixelChannelChannel(image,k);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    PixelTrait reconstruct_traits = GetPixelChannelTraits(reconstruct_image,
      channel);
    if (((traits & UpdatePixelTrait) == 0) ||
        ((reconstruct_traits & UpdatePixelTrait) == 0))
      continue;
    similarity[k]*=area;
    channels++;
  }
  similarity[CompositePixelChannel]*=area;
  if (channels != 0)
    similarity[CompositePixelChannel]/=(double) channels;
  image->error.mean_error_per_pixel=(double) QuantumRange*
    similarity[CompositePixelChannel];
  image->error.normalized_mean_error=mean_error*area;
  image->error.normalized_maximum_error=maximum_error;
}

typedef struct _MEPPTotals
{
  double
    *similarity,
    *mean_error,
    *maximum_error;
} MEPPTotals;

static inline void MergeMEPPRow(const MEPPRow *row,
  const double channel_mean_error,const double channel_maximum_error,
  const MEPPTotals *totals)
{
  const Image
    *image = row->image,
    *reconstruct_image = row->reconstruct_image;

  const double
    *channel_similarity = row->channel_similarity;

  double
    *const similarity = totals->similarity,
    *const mean_error = totals->mean_error,
    *const maximum_error = totals->maximum_error;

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
  }
  similarity[CompositePixelChannel]+=
    channel_similarity[CompositePixelChannel];
  (*mean_error)+=channel_mean_error;
  if (channel_maximum_error > (*maximum_error))
    (*maximum_error)=channel_maximum_error;
}

static inline MagickBooleanType GetMEPPSimilarity(Image *image,
  const Image *reconstruct_image,double *similarity,ExceptionInfo *exception)
{
  CacheView
    *image_view,
    *reconstruct_view;

  double
    area = 0.0,
    maximum_error = -MagickMaximumValue,
    mean_error = 0.0;

  MagickBooleanType
    status = MagickTrue;

  size_t
    columns,
    rows;

  ssize_t
    y;

  MEPPErrors
    errors;

  /*
    Compute the mean error per pixel similarity.
  */
  SetImageCompareBounds(image,reconstruct_image,&columns,&rows);
  image_view=AcquireVirtualCacheView(image,exception);
  reconstruct_view=AcquireVirtualCacheView(reconstruct_image,exception);
#if defined(MAGICKCORE_OPENMP_SUPPORT)
  #pragma omp parallel for schedule(static) shared(area,similarity,maximum_error,mean_error,status) \
    magick_number_threads(image,image,rows,1)
#endif
  for (y=0; y < (ssize_t) rows; y++)
  {
    const Quantum
      *magick_restrict p,
      *magick_restrict q;

    double
      channel_area = 0.0,
      channel_similarity[MaxPixelChannels+1] = { 0.0 },
      channel_maximum_error = maximum_error,
      channel_mean_error = 0.0;

    MEPPRow
      row;

    const MEPPTotals
      totals = { similarity, &mean_error, &maximum_error };

    if (status == MagickFalse)
      continue;
    p=GetCacheViewVirtualPixels(image_view,0,y,columns,1,exception);
    q=GetCacheViewVirtualPixels(reconstruct_view,0,y,columns,1,exception);
    if ((p == (const Quantum *) NULL) || (q == (const Quantum *) NULL))
      {
        status=MagickFalse;
        continue;
      }
    row.image=image;
    row.reconstruct_image=reconstruct_image;
    row.p=p;
    row.q=q;
    row.columns=columns;
    row.channel_similarity=channel_similarity;
    AccumulateMEPPRow(&row,&channel_mean_error,&channel_maximum_error,
      &channel_area);
#if defined(MAGICKCORE_OPENMP_SUPPORT)
    #pragma omp critical (MagickCore_GetMEPPSimilarity)
#endif
    {
      area+=channel_area;
      MergeMEPPRow(&row,channel_mean_error,channel_maximum_error,&totals);
    }
  }
  reconstruct_view=DestroyCacheView(reconstruct_view);
  image_view=DestroyCacheView(image_view);
  errors.area=area;
  errors.mean_error=mean_error;
  errors.maximum_error=maximum_error;
  NormalizeMEPPSimilarity(image,reconstruct_image,&errors,similarity);
  return(status);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
