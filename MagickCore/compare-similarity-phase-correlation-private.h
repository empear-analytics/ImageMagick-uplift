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

  MagickCore private methods of compare-similarity-phase-private.h: the PHASE
  similarity measure, the Pearson correlation of two edge surfaces, from
  GetEdgeCorrelationSurface to GetPHASESimilarity; included by that header
  only, on the line where these items stood.
*/
#ifndef MAGICKCORE_COMPARE_SIMILARITY_PHASE_CORRELATION_PRIVATE_H
#define MAGICKCORE_COMPARE_SIMILARITY_PHASE_CORRELATION_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static inline Image *GetEdgeCorrelationSurface(const Image *image,
  ExceptionInfo *exception)
{
  Image
    *surface;

  KernelInfo
    *kernel;

  /*
    Build a spatial-domain edge/correlation surface using a LoG convolution.
  */
  kernel=AcquireKernelInfo("LoG:0,1",exception);
  if (kernel == (KernelInfo *) NULL)
    return((Image *) NULL);
  surface=MorphologyImage(image,ConvolveMorphology,1,kernel,exception);
  kernel=DestroyKernelInfo(kernel);
  return(surface);
}

static inline MagickBooleanType IsPhasePairMissing(const Quantum *p,
  const Quantum *q)
{
  return(((p == (const Quantum *) NULL) || (q == (const Quantum *) NULL)) ?
    MagickTrue : MagickFalse);
}

static inline MagickBooleanType IsPhaseRowMissing(const Quantum *p,
  const Quantum *q,const Quantum *pm,const Quantum *qm)
{
  return(((IsPhasePairMissing(p,q) != MagickFalse) ||
    (pm == (const Quantum *) NULL) || (qm == (const Quantum *) NULL)) ?
    MagickTrue : MagickFalse);
}

typedef struct _PHASEPixel
{
  Image
    *edge_image,
    *edge_reconstruct;

  const Quantum
    *p,
    *q;
} PHASEPixel;

typedef struct _PHASEPixelTargets
{
  double
    (*channel_image_sum)[MaxPixelChannels+1],
    (*channel_image_sum_squared)[MaxPixelChannels+1],
    (*channel_reconstruct_sum)[MaxPixelChannels+1],
    (*channel_reconstruct_sum_squared)[MaxPixelChannels+1],
    (*channel_correlation)[MaxPixelChannels+1];
} PHASEPixelTargets;

static inline void AccumulatePHASEPixel(const PHASEPixel *phase,
  const PHASEPixelTargets *targets)
{
  Image
    *const edge_image = phase->edge_image,
    *const edge_reconstruct = phase->edge_reconstruct;

  const Quantum
    *const p = phase->p,
    *const q = phase->q;

  double
    (*const channel_image_sum)[MaxPixelChannels+1] =
      targets->channel_image_sum,
    (*const channel_image_sum_squared)[MaxPixelChannels+1] =
      targets->channel_image_sum_squared,
    (*const channel_reconstruct_sum)[MaxPixelChannels+1] =
      targets->channel_reconstruct_sum,
    (*const channel_reconstruct_sum_squared)[MaxPixelChannels+1] =
      targets->channel_reconstruct_sum_squared,
    (*const channel_correlation)[MaxPixelChannels+1] =
      targets->channel_correlation;

  ssize_t
    i;

  for (i=0; i < (ssize_t) GetPixelChannels(edge_image); i++)
  {
    double
      alpha,
      beta;

    PixelChannel
      channel;

    PixelTrait
      reconstruct_traits,
      traits;

    ssize_t
      offset;

    channel=GetPixelChannelChannel(edge_image,i);
    traits=GetPixelChannelTraits(edge_image,channel);
    reconstruct_traits=GetPixelChannelTraits(edge_reconstruct,channel);
    if (((traits & UpdatePixelTrait) == 0) ||
        ((reconstruct_traits & UpdatePixelTrait) == 0))
      continue;
    offset=GetPixelChannelOffset(edge_reconstruct,channel);
    if (offset < 0)
      continue;
    alpha=QuantumScale*(double) p[i];
    beta=QuantumScale*(double) q[offset];
    (*channel_image_sum)[i]+=alpha;
    (*channel_image_sum_squared)[i]+=alpha*alpha;
    (*channel_reconstruct_sum)[i]+=beta;
    (*channel_reconstruct_sum_squared)[i]+=beta*beta;
    (*channel_correlation)[i]+=alpha*beta;
  }
}

typedef struct _PHASERow
{
  const Image
    *image,
    *reconstruct_image;

  Image
    *edge_image,
    *edge_reconstruct;

  const Quantum
    *p,
    *pm,
    *q,
    *qm;

  size_t
    columns;
} PHASERow;

static inline void AccumulatePHASERow(const PHASERow *row,
  const PHASEPixelTargets *sums,double *channel_area)
{
  const Image
    *image = row->image,
    *reconstruct_image = row->reconstruct_image;

  Image
    *const edge_image = row->edge_image,
    *const edge_reconstruct = row->edge_reconstruct;

  const Quantum
    *magick_restrict p = row->p,
    *magick_restrict pm = row->pm,
    *magick_restrict q = row->q,
    *magick_restrict qm = row->qm;

  const size_t
    columns = row->columns;

  double
    (*const channel_image_sum)[MaxPixelChannels+1] =
      sums->channel_image_sum,
    (*const channel_image_sum_squared)[MaxPixelChannels+1] =
      sums->channel_image_sum_squared,
    (*const channel_reconstruct_sum)[MaxPixelChannels+1] =
      sums->channel_reconstruct_sum,
    (*const channel_reconstruct_sum_squared)[MaxPixelChannels+1] =
      sums->channel_reconstruct_sum_squared,
    (*const channel_correlation)[MaxPixelChannels+1] =
      sums->channel_correlation;

  ssize_t
    x;

  for (x=0; x < (ssize_t) columns; x++)
  {
    PHASEPixel
      phase;

    PHASEPixelTargets
      targets;

    if ((GetPixelReadMask(image,pm) <= (QuantumRange/2)) ||
        (GetPixelReadMask(reconstruct_image,qm) <= (QuantumRange/2)))
      {
        p+=(ptrdiff_t) GetPixelChannels(edge_image);
        q+=(ptrdiff_t) GetPixelChannels(edge_reconstruct);
        pm+=(ptrdiff_t) GetPixelChannels(image);
        qm+=(ptrdiff_t) GetPixelChannels(reconstruct_image);
        continue;
      }
    phase.edge_image=edge_image;
    phase.edge_reconstruct=edge_reconstruct;
    phase.p=p;
    phase.q=q;
    targets.channel_image_sum=channel_image_sum;
    targets.channel_image_sum_squared=channel_image_sum_squared;
    targets.channel_reconstruct_sum=channel_reconstruct_sum;
    targets.channel_reconstruct_sum_squared=
      channel_reconstruct_sum_squared;
    targets.channel_correlation=channel_correlation;
    AccumulatePHASEPixel(&phase,&targets);
    (*channel_area)++;
    p+=(ptrdiff_t) GetPixelChannels(edge_image);
    q+=(ptrdiff_t) GetPixelChannels(edge_reconstruct);
    pm+=(ptrdiff_t) GetPixelChannels(image);
    qm+=(ptrdiff_t) GetPixelChannels(reconstruct_image);
  }
}

typedef struct _PHASECorrelationSums
{
  double
    area,
    *correlation,
    *image_sum,
    *image_sum_squared,
    *reconstruct_sum,
    *reconstruct_sum_squared;
} PHASECorrelationSums;

static inline double ClampPHASEPearson(double pearson)
{
  if (pearson < -1.0)
    pearson=(-1.0);
  if (pearson > 1.0)
    pearson=1.0;
  return(pearson);
}

static inline double GetPHASEPearson(const PHASECorrelationSums *sums,
  const ssize_t j)
{
  const double
    area = sums->area;

  double
    *const correlation = sums->correlation,
    *const image_sum = sums->image_sum,
    *const image_sum_squared = sums->image_sum_squared,
    *const reconstruct_sum = sums->reconstruct_sum,
    *const reconstruct_sum_squared = sums->reconstruct_sum_squared;

  double
    denominator,
    image_variance,
    numerator,
    pearson,
    reconstruct_variance;

  numerator=area*correlation[j]-image_sum[j]*reconstruct_sum[j];
  image_variance=area*image_sum_squared[j]-image_sum[j]*image_sum[j];
  reconstruct_variance=area*reconstruct_sum_squared[j]-reconstruct_sum[j]*
    reconstruct_sum[j];
  if ((image_variance < MagickEpsilon) &&
      (reconstruct_variance < MagickEpsilon))
    pearson=(fabs(image_sum[j]-reconstruct_sum[j]) < MagickEpsilon) ?
      1.0 : 0.0;
  else
    {
      denominator=sqrt(image_variance)*sqrt(reconstruct_variance);
      pearson=denominator < MagickEpsilon ? 0.0 : numerator/denominator;
    }
  return(ClampPHASEPearson(pearson));
}

typedef struct _PHASEReduction
{
  const Image
    *image,
    *reconstruct_image;

  double
    area,
    *correlation,
    *image_sum,
    *image_sum_squared,
    *reconstruct_sum,
    *reconstruct_sum_squared;
} PHASEReduction;

static inline void ReducePHASESimilarity(const PHASEReduction *reduction,
  double *similarity)
{
  const Image
    *const image = reduction->image,
    *const reconstruct_image = reduction->reconstruct_image;

  const double
    area = reduction->area;

  double
    *const correlation = reduction->correlation,
    *const image_sum = reduction->image_sum,
    *const image_sum_squared = reduction->image_sum_squared,
    *const reconstruct_sum = reduction->reconstruct_sum,
    *const reconstruct_sum_squared = reduction->reconstruct_sum_squared;

  PHASECorrelationSums
    sums;

  ssize_t
    channels = 0,
    j;

  similarity[CompositePixelChannel]=0.0;
  for (j=0; j < (ssize_t) GetPixelChannels(image); j++)
  {
    double
      pearson;

    PixelChannel
      channel;

    PixelTrait
      reconstruct_traits,
      traits;

    channel=GetPixelChannelChannel(image,j);
    traits=GetPixelChannelTraits(image,channel);
    reconstruct_traits=GetPixelChannelTraits(reconstruct_image,channel);
    if (((traits & UpdatePixelTrait) == 0) ||
        ((reconstruct_traits & UpdatePixelTrait) == 0))
      continue;
    sums.area=area;
    sums.correlation=correlation;
    sums.image_sum=image_sum;
    sums.image_sum_squared=image_sum_squared;
    sums.reconstruct_sum=reconstruct_sum;
    sums.reconstruct_sum_squared=reconstruct_sum_squared;
    pearson=GetPHASEPearson(&sums,j);
    similarity[j]=pearson;
    similarity[CompositePixelChannel]+=pearson;
    channels++;
  }
  if (channels != 0)
    similarity[CompositePixelChannel]/=(double) channels;
}

typedef struct _PHASEEdgeSurfaces
{
  Image
    **edge_image,
    **edge_reconstruct;
} PHASEEdgeSurfaces;

static inline MagickBooleanType AcquirePHASEEdges(const Image *image,
  const Image *reconstruct_image,ExceptionInfo *exception,
  const PHASEEdgeSurfaces *targets)
{
  Image
    **const edge_image = targets->edge_image,
    **const edge_reconstruct = targets->edge_reconstruct;

  *edge_image=GetEdgeCorrelationSurface(image,exception);
  *edge_reconstruct=GetEdgeCorrelationSurface(reconstruct_image,exception);
  if ((*edge_image == (Image *) NULL) ||
      (*edge_reconstruct == (Image *) NULL))
    {
      if (*edge_image != (Image *) NULL)
        *edge_image=DestroyImage(*edge_image);
      if (*edge_reconstruct != (Image *) NULL)
        *edge_reconstruct=DestroyImage(*edge_reconstruct);
      return(MagickFalse);
    }
  return(MagickTrue);
}

static inline MagickBooleanType CheckPHASEArea(const Image *image,
  const double area,ExceptionInfo *exception)
{
  if (area < 1.0)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
        "InsufficientImageDataInRaster","`%s'",image->filename);
      return(MagickFalse);
    }
  return(MagickTrue);
}

typedef struct _PHASETotals
{
  double
    *correlation,
    *image_sum,
    *image_sum_squared,
    *reconstruct_sum,
    *reconstruct_sum_squared;
} PHASETotals;

static inline void MergePHASERow(const PHASEPixelTargets *sums,
  const PHASETotals *totals)
{
  const double
    *const channel_correlation = *sums->channel_correlation,
    *const channel_image_sum = *sums->channel_image_sum,
    *const channel_image_sum_squared = *sums->channel_image_sum_squared,
    *const channel_reconstruct_sum = *sums->channel_reconstruct_sum,
    *const channel_reconstruct_sum_squared =
      *sums->channel_reconstruct_sum_squared;

  double
    *const correlation = totals->correlation,
    *const image_sum = totals->image_sum,
    *const image_sum_squared = totals->image_sum_squared,
    *const reconstruct_sum = totals->reconstruct_sum,
    *const reconstruct_sum_squared = totals->reconstruct_sum_squared;

  ssize_t
    i;

  for (i=0; i <= (ssize_t) MaxPixelChannels; i++)
  {
    correlation[i]+=channel_correlation[i];
    image_sum[i]+=channel_image_sum[i];
    image_sum_squared[i]+=channel_image_sum_squared[i];
    reconstruct_sum[i]+=channel_reconstruct_sum[i];
    reconstruct_sum_squared[i]+=channel_reconstruct_sum_squared[i];
  }
}

typedef struct _PHASEScan
{
  const Image
    *image,
    *reconstruct_image;

  Image
    *edge_image,
    *edge_reconstruct;

  CacheView
    *image_view,
    *reconstruct_view,
    *edge_view,
    *edge_reconstruct_view;

  size_t
    columns;

  ssize_t
    y;

  ExceptionInfo
    *exception;
} PHASEScan;

static inline MagickBooleanType AccumulatePHASEScanRow(const PHASEScan *scan,
  const PHASEPixelTargets *sums,double *channel_area,MagickBooleanType *status)
{
  const Image
    *image = scan->image,
    *reconstruct_image = scan->reconstruct_image;

  Image
    *edge_image = scan->edge_image,
    *edge_reconstruct = scan->edge_reconstruct;

  CacheView
    *image_view = scan->image_view,
    *reconstruct_view = scan->reconstruct_view,
    *edge_view = scan->edge_view,
    *edge_reconstruct_view = scan->edge_reconstruct_view;

  const size_t
    columns = scan->columns;

  const ssize_t
    y = scan->y;

  ExceptionInfo
    *exception = scan->exception;

  const Quantum
    *magick_restrict p,
    *magick_restrict pm,
    *magick_restrict q,
    *magick_restrict qm;

  PHASERow
    row;

  if ((*status) == MagickFalse)
    return(MagickFalse);
  pm=GetCacheViewVirtualPixels(image_view,0,y,columns,1,exception);
  qm=GetCacheViewVirtualPixels(reconstruct_view,0,y,columns,1,exception);
  p=GetCacheViewVirtualPixels(edge_view,0,y,columns,1,exception);
  q=GetCacheViewVirtualPixels(edge_reconstruct_view,0,y,columns,1,exception);
  if (IsPhaseRowMissing(p,q,pm,qm) != MagickFalse)
    {
      (*status)=MagickFalse;
      return(MagickFalse);
    }
  row.image=image;
  row.reconstruct_image=reconstruct_image;
  row.edge_image=edge_image;
  row.edge_reconstruct=edge_reconstruct;
  row.p=p;
  row.pm=pm;
  row.q=q;
  row.qm=qm;
  row.columns=columns;
  AccumulatePHASERow(&row,&(*sums),&(*channel_area));
  return(MagickTrue);
}

typedef struct _PHASELoop
{
  const Image
    *image,
    *reconstruct_image;

  Image
    *edge_image,
    *edge_reconstruct;

  CacheView
    *image_view,
    *reconstruct_view,
    *edge_view,
    *edge_reconstruct_view;

  size_t
    columns,
    rows;

  ExceptionInfo
    *exception;

  double
    *correlation,
    *image_sum,
    *image_sum_squared,
    *reconstruct_sum,
    *reconstruct_sum_squared;
} PHASELoop;

static inline void AccumulatePHASELoop(const PHASELoop *loop,
  MagickBooleanType *status,double *area)
{
  const Image
    *image = loop->image,
    *reconstruct_image = loop->reconstruct_image;

  Image
    *const edge_image = loop->edge_image,
    *const edge_reconstruct = loop->edge_reconstruct;

  CacheView
    *const image_view = loop->image_view,
    *const reconstruct_view = loop->reconstruct_view,
    *const edge_view = loop->edge_view,
    *const edge_reconstruct_view = loop->edge_reconstruct_view;

  const size_t
    columns = loop->columns,
    rows = loop->rows;

  ExceptionInfo
    *const exception = loop->exception;

  double
    *const correlation = loop->correlation,
    *const image_sum = loop->image_sum,
    *const image_sum_squared = loop->image_sum_squared,
    *const reconstruct_sum = loop->reconstruct_sum,
    *const reconstruct_sum_squared = loop->reconstruct_sum_squared;

  ssize_t
    y;

#if defined(MAGICKCORE_OPENMP_SUPPORT)
  #pragma omp parallel for schedule(static) shared(status) \
    magick_number_threads(edge_image,edge_reconstruct,rows,1)
#endif
  for (y=0; y < (ssize_t) rows; y++)
  {
    double
      channel_area = 0,
      channel_correlation[MaxPixelChannels+1] = { 0.0 },
      channel_image_sum[MaxPixelChannels+1] = { 0.0 },
      channel_image_sum_squared[MaxPixelChannels+1] = { 0.0 },
      channel_reconstruct_sum[MaxPixelChannels+1] = { 0.0 },
      channel_reconstruct_sum_squared[MaxPixelChannels+1] = { 0.0 };

    const PHASEPixelTargets
      sums = { &channel_image_sum, &channel_image_sum_squared,
        &channel_reconstruct_sum, &channel_reconstruct_sum_squared,
        &channel_correlation };

    const PHASETotals
      totals = { correlation, image_sum, image_sum_squared, reconstruct_sum,
        reconstruct_sum_squared };

    const PHASEScan
      scan = { image, reconstruct_image, edge_image, edge_reconstruct,
        image_view, reconstruct_view, edge_view, edge_reconstruct_view,
        columns, y, exception };

    if (AccumulatePHASEScanRow(&scan,&sums,&channel_area,&(*status)) ==
        MagickFalse)
      continue;
#if defined(MAGICKCORE_OPENMP_SUPPORT)
    #pragma omp critical (MagickCore_GetPHASESimilarity)
#endif
    {
      (*area)+=channel_area;
      MergePHASERow(&sums,&totals);
    }
  }
}

static inline MagickBooleanType GetPHASESimilarity(const Image *image,
  const Image *reconstruct_image,double *similarity,ExceptionInfo *exception)
{
  CacheView
    *edge_reconstruct_view,
    *edge_view,
    *image_view,
    *reconstruct_view;

  double
    area = 0,
    correlation[MaxPixelChannels+1] = { 0.0 },
    image_sum[MaxPixelChannels+1] = { 0.0 },
    image_sum_squared[MaxPixelChannels+1] = { 0.0 },
    reconstruct_sum[MaxPixelChannels+1] = { 0.0 },
    reconstruct_sum_squared[MaxPixelChannels+1] = { 0.0 };

  Image
    *edge_image,
    *edge_reconstruct;

  MagickBooleanType
    status = MagickTrue;

  size_t
    columns = 0,
    rows = 0;

  const PHASEEdgeSurfaces
    edges = { &edge_image, &edge_reconstruct };

  /*
    Compute a Pearson-correlation similarity between two Laplacian-of-
    Gaussian edge surfaces.
  */
  SetImageCompareBounds(image,reconstruct_image,&columns,&rows);
  if (AcquirePHASEEdges(image,reconstruct_image,exception,&edges) ==
      MagickFalse)
    return(MagickFalse);
  image_view=AcquireVirtualCacheView(image,exception);
  reconstruct_view=AcquireVirtualCacheView(reconstruct_image,exception);
  edge_view=AcquireVirtualCacheView(edge_image,exception);
  edge_reconstruct_view=AcquireVirtualCacheView(edge_reconstruct,exception);
  {
    const PHASELoop
      loop = { image, reconstruct_image, edge_image, edge_reconstruct,
        image_view, reconstruct_view, edge_view, edge_reconstruct_view,
        columns, rows, exception, correlation, image_sum, image_sum_squared,
        reconstruct_sum, reconstruct_sum_squared };

    AccumulatePHASELoop(&loop,&status,&area);
  }
  edge_reconstruct_view=DestroyCacheView(edge_reconstruct_view);
  edge_view=DestroyCacheView(edge_view);
  reconstruct_view=DestroyCacheView(reconstruct_view);
  image_view=DestroyCacheView(image_view);
  edge_image=DestroyImage(edge_image);
  edge_reconstruct=DestroyImage(edge_reconstruct);
  if (status == MagickFalse)
    return(MagickFalse);
  if (CheckPHASEArea(image,area,exception) == MagickFalse)
    return(MagickFalse);
  /*
    Reduce to a per-channel Pearson coefficient and average.
  */
  {
    const PHASEReduction
      reduction = { image, reconstruct_image, area, correlation, image_sum,
        image_sum_squared, reconstruct_sum, reconstruct_sum_squared };

    ReducePHASESimilarity(&reduction,similarity);
  }
  return(MagickTrue);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
