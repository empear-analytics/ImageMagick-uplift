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

  MagickCore private methods of compare-similarity-private.h: the FUZZ, MAE, MSE, NCC, PA and PDC similarity measures and the pixel metric row loop, from AccumulateFUZZPixel to GetPDCSimilarity, with the FUZZ and MAE measures in compare-similarity-fuzz-mae-private.h, the MEPP measure in compare-similarity-mepp-private.h and the MSE, NCC, PA and PDC measures in compare-similarity-mse-pdc-private.h and the per-metric dispatch of the row loop in compare-similarity-metric-row-private.h, each named where it stood; included by that header only.
*/
#ifndef MAGICKCORE_COMPARE_SIMILARITY_METRIC_PRIVATE_H
#define MAGICKCORE_COMPARE_SIMILARITY_METRIC_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

#include "MagickCore/compare-similarity-fuzz-mae-private.h"

#include "MagickCore/compare-similarity-mepp-private.h"

#include "MagickCore/compare-similarity-mse-pdc-private.h"

#include "MagickCore/compare-similarity-metric-row-private.h"

static inline void MergeMetricValue(const MetricType metric,
  const double value,double *total)
{
  if (metric != PeakAbsoluteErrorMetric)
    {
      *total+=value;
      return;
    }
  if (value > *total)
    *total=value;
}

static inline void MergeMetricRow(const PixelMetricInfo *info,
  const PixelMetricSums *sums,double *similarity)
{
  const Image
    *image = info->image,
    *reconstruct_image = info->reconstruct_image;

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
    MergeMetricValue(info->metric,sums->similarity[j],similarity+j);
  }
  MergeMetricValue(info->metric,sums->similarity[CompositePixelChannel],
    similarity+CompositePixelChannel);
}

static inline MagickBooleanType GetPixelMetricSimilarity(const PixelMetricInfo *info,
  double *similarity,double *pixel_area,ExceptionInfo *exception)
{
  CacheView
    *image_view,
    *reconstruct_view;

  const Image
    *image = info->image,
    *reconstruct_image = info->reconstruct_image;

  double
    area = 0.0;

  MagickBooleanType
    status = MagickTrue;

  size_t
    columns,
    rows;

  ssize_t
    y;

  SetImageCompareBounds(image,reconstruct_image,&columns,&rows);
  image_view=AcquireVirtualCacheView(image,exception);
  reconstruct_view=AcquireVirtualCacheView(reconstruct_image,exception);
#if defined(MAGICKCORE_OPENMP_SUPPORT)
  #pragma omp parallel for schedule(static) shared(area,similarity,status) \
    magick_number_threads(image,image,rows,1)
#endif
  for (y=0; y < (ssize_t) rows; y++)
  {
    PixelMetricRow
      row = { image, reconstruct_image, (const Quantum *) NULL,
        (const Quantum *) NULL, columns, info->fuzz };

    PixelMetricSums
      sums = { 0.0, { 0.0 } };

    if (status == MagickFalse)
      continue;
    row.p=GetCacheViewVirtualPixels(image_view,0,y,columns,1,exception);
    row.q=GetCacheViewVirtualPixels(reconstruct_view,0,y,columns,1,exception);
    if ((row.p == (const Quantum *) NULL) || (row.q == (const Quantum *) NULL))
      {
        status=MagickFalse;
        continue;
      }
    AccumulateMetricRow(info->metric,&row,&sums);
#if defined(MAGICKCORE_OPENMP_SUPPORT)
    #pragma omp critical (MagickCore_GetPixelMetricSimilarity)
#endif
    {
      area+=sums.area;
      MergeMetricRow(info,&sums,similarity);
    }
  }
  reconstruct_view=DestroyCacheView(reconstruct_view);
  image_view=DestroyCacheView(image_view);
  *pixel_area=area;
  return(status);
}

static inline MagickBooleanType GetClearedMetricSimilarity(
  const PixelMetricInfo info,double *similarity,ExceptionInfo *exception)
{
  double
    area;

  (void) memset(similarity,0,(MaxPixelChannels+1)*sizeof(*similarity));
  return(GetPixelMetricSimilarity(&info,similarity,&area,exception));
}

static inline MagickBooleanType GetPDCSimilarity(const Image *image,
  const Image *reconstruct_image,double *similarity,ExceptionInfo *exception)
{
  const PixelMetricInfo
    info = { image, reconstruct_image, PixelDifferenceCountErrorMetric,
      GetFuzzyColorDistance(image,reconstruct_image) };

  /*
    Compute the pixel difference count similarity.
  */
  return(GetClearedMetricSimilarity(info,similarity,exception));
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
