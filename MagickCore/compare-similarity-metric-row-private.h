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

  MagickCore private methods of compare-similarity-metric-private.h: the per-
  metric dispatch of the pixel metric row loop, from AccumulateMetricPixel to
  AccumulateMetricRow; included by that header only, on the line where these
  items stood.
*/
#ifndef MAGICKCORE_COMPARE_SIMILARITY_METRIC_ROW_PRIVATE_H
#define MAGICKCORE_COMPARE_SIMILARITY_METRIC_ROW_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static magick_attribute((__always_inline__)) inline void
  AccumulateMetricPixel(const MetricType metric,const double fuzz,
  const ComparePixels *pixels,PixelMetricSums *sums)
{
  switch (metric)
  {
    case AbsoluteErrorMetric:
    {
      AccumulateAEPixel(pixels,fuzz,sums->similarity);
      break;
    }
    case FuzzErrorMetric:
    {
      AccumulateFUZZPixel(pixels,fuzz,sums->similarity,
        &sums->area);
      break;
    }
    case MeanAbsoluteErrorMetric:
    {
      AccumulateMAEPixel(pixels,sums->similarity);
      sums->area++;
      break;
    }
    case MeanSquaredErrorMetric:
    {
      AccumulateMSEPixel(pixels,sums->similarity);
      sums->area++;
      break;
    }
    case PeakAbsoluteErrorMetric:
    {
      AccumulatePAPixel(pixels,sums->similarity);
      break;
    }
    case PixelDifferenceCountErrorMetric:
    default:
    {
      AccumulatePDCPixel(pixels,fuzz,sums->similarity);
      break;
    }
  }
}

static magick_attribute((__always_inline__)) inline void
  AccumulateMetricColumns(const MetricType metric,const PixelMetricRow *row,
  PixelMetricSums *sums)
{
  const Image
    *image = row->image,
    *reconstruct_image = row->reconstruct_image;

  const Quantum
    *magick_restrict p = row->p,
    *magick_restrict q = row->q;

  ssize_t
    x;

  for (x=0; x < (ssize_t) row->columns; x++)
  {
    const ComparePixels pixels = { image, reconstruct_image, p, q };

    if ((GetPixelReadMask(image,p) <= (QuantumRange/2)) ||
        (GetPixelReadMask(reconstruct_image,q) <= (QuantumRange/2)))
      {
        p+=(ptrdiff_t) GetPixelChannels(image);
        q+=(ptrdiff_t) GetPixelChannels(reconstruct_image);
        continue;
      }
    AccumulateMetricPixel(metric,row->fuzz,&pixels,sums);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) GetPixelChannels(reconstruct_image);
  }
}

static inline void AccumulateMetricRow(const MetricType metric,
  const PixelMetricRow *row,PixelMetricSums *sums)
{
  switch (metric)
  {
    case AbsoluteErrorMetric:
    {
      AccumulateMetricColumns(AbsoluteErrorMetric,row,sums);
      break;
    }
    case FuzzErrorMetric:
    {
      AccumulateMetricColumns(FuzzErrorMetric,row,sums);
      break;
    }
    case MeanAbsoluteErrorMetric:
    {
      AccumulateMetricColumns(MeanAbsoluteErrorMetric,row,sums);
      break;
    }
    case MeanSquaredErrorMetric:
    {
      AccumulateMetricColumns(MeanSquaredErrorMetric,row,sums);
      break;
    }
    case PeakAbsoluteErrorMetric:
    {
      AccumulateMetricColumns(PeakAbsoluteErrorMetric,row,sums);
      break;
    }
    case PixelDifferenceCountErrorMetric:
    default:
    {
      AccumulateMetricColumns(PixelDifferenceCountErrorMetric,row,sums);
      break;
    }
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
