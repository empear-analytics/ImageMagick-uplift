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

  MagickCore private methods of identify.c: the report types and the
  channel printers of IdentifyImage, ChannelMomentsReport to
  PrintChannelDepths; included by that file only.
*/
#ifndef MAGICKCORE_IDENTIFY_CHANNEL_PRIVATE_H
#define MAGICKCORE_IDENTIFY_CHANNEL_PRIVATE_H

/*
  Typedef declarations.
*/
typedef struct _ChannelMomentsReport
{
  FILE
    *file;

  double
    scale;

  const ChannelMoments
    *channel_moments;
} ChannelMomentsReport;

typedef struct _ChannelLocationsReport
{
  FILE
    *file;

  const Image
    *image;

  StatisticType
    type;

  size_t
    locations;

  const ChannelStatistics
    *channel_statistics;
} ChannelLocationsReport;

typedef struct _ChannelStatisticsReport
{
  FILE
    *file;

  double
    scale;

  const ChannelStatistics
    *channel_statistics;
} ChannelStatisticsReport;

static void UpdateLocationExtremum(const StatisticType type,
  const Quantum *magick_restrict p,const ssize_t i,
  ChannelStatistics *statistics)
{
  switch (type)
  {
    default:
    {
      if ((double) p[i] > statistics->maxima)
        statistics->maxima=(double) p[i];
      break;
    }
    case MinimumStatistic:
    {
      if ((double) p[i] < statistics->minima)
        statistics->minima=(double) p[i];
      break;
    }
  }
}

static void AccumulateLocationExtrema(const Image *image,
  const StatisticType type,const Quantum *magick_restrict p,
  ChannelStatistics *channel_statistics)
{
  ssize_t
    i;

  for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
  {
    PixelChannel channel = GetPixelChannelChannel(image,i);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    if (traits == UndefinedPixelTrait)
      continue;
    UpdateLocationExtremum(type,p,i,&channel_statistics[channel]);
  }
}

static void InitializeLocationExtrema(const StatisticType type,
  ChannelStatistics *channel_statistics)
{
  ssize_t
    i;

  for (i=0; i <= (ssize_t) MaxPixelChannels; i++)
  {
    switch (type)
    {
      default:
      {
        channel_statistics[i].maxima=(-MagickMaximumValue);
        break;
      }
      case MinimumStatistic:
      {
        channel_statistics[i].minima=MagickMaximumValue;
        break;
      }
    }
  }
}

static void AccumulateRowExtrema(const Image *image,const StatisticType type,
  const Quantum *magick_restrict p,ChannelStatistics *channel_statistics)
{
  ssize_t
    x;

  for (x=0; x < (ssize_t) image->columns; x++)
  {
    if (GetPixelReadMask(image,p) <= (QuantumRange/2))
      {
        p+=(ptrdiff_t) GetPixelChannels(image);
        continue;
      }
    AccumulateLocationExtrema(image,type,p,channel_statistics);
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static ChannelStatistics *GetLocationStatistics(const Image *image,
  const StatisticType type,ExceptionInfo *exception)
{
  ChannelStatistics
    *channel_statistics;

  ssize_t
    y;

  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  if (IsEventLogging() != MagickFalse)
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"%s",image->filename);
  channel_statistics=(ChannelStatistics *) AcquireQuantumMemory(
    MaxPixelChannels+1,sizeof(*channel_statistics));
  if (channel_statistics == (ChannelStatistics *) NULL)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),
        ResourceLimitError,"MemoryAllocationFailed","`%s'",image->filename);
      return(channel_statistics);
    }
  (void) memset(channel_statistics,0,(MaxPixelChannels+1)*
    sizeof(*channel_statistics));
  InitializeLocationExtrema(type,channel_statistics);
  for (y=0; y < (ssize_t) image->rows; y++)
  {
    const Quantum
      *magick_restrict p;

    p=GetVirtualPixels(image,0,y,image->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    AccumulateRowExtrema(image,type,p,channel_statistics);
  }
  return(channel_statistics);
}

static ssize_t PrintChannelFeatures(FILE *file,const PixelChannel channel,
  const char *name,const ChannelFeatures *channel_features)
{
#define PrintFeature(feature) \
  GetMagickPrecision(),(feature)[0], \
  GetMagickPrecision(),(feature)[1], \
  GetMagickPrecision(),(feature)[2], \
  GetMagickPrecision(),(feature)[3], \
  GetMagickPrecision(),((feature)[0]+(feature)[1]+(feature)[2]+(feature)[3])/4.0 \

#define FeaturesFormat "    %s:\n" \
  "      Angular Second Moment:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Contrast:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Correlation:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Sum of Squares Variance:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Inverse Difference Moment:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Sum Average:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Sum Variance:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Sum Entropy:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Entropy:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Difference Variance:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Difference Entropy:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Information Measure of Correlation 1:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Information Measure of Correlation 2:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n" \
  "      Maximum Correlation Coefficient:\n" \
  "        %.*g, %.*g, %.*g, %.*g, %.*g\n"

  ssize_t
    n;

  n=FormatLocaleFile(file,FeaturesFormat,name,
    PrintFeature(channel_features[channel].angular_second_moment),
    PrintFeature(channel_features[channel].contrast),
    PrintFeature(channel_features[channel].correlation),
    PrintFeature(channel_features[channel].variance_sum_of_squares),
    PrintFeature(channel_features[channel].inverse_difference_moment),
    PrintFeature(channel_features[channel].sum_average),
    PrintFeature(channel_features[channel].sum_variance),
    PrintFeature(channel_features[channel].sum_entropy),
    PrintFeature(channel_features[channel].entropy),
    PrintFeature(channel_features[channel].difference_variance),
    PrintFeature(channel_features[channel].difference_entropy),
    PrintFeature(channel_features[channel].measure_of_correlation_1),
    PrintFeature(channel_features[channel].measure_of_correlation_2),
    PrintFeature(channel_features[channel].maximum_correlation_coefficient));
  return(n);
}

static double GetLocationTarget(const ChannelLocationsReport *report,
  const PixelChannel channel)
{
  double
    target;

  switch (report->type)
  {
    default:
    {
      target=report->channel_statistics[channel].maxima;
      break;
    }
    case MinimumStatistic:
    {
      target=report->channel_statistics[channel].minima;
      break;
    }
  }
  return(target);
}

typedef struct _LocationRowScan
{
  const ChannelLocationsReport
    *report;

  FILE
    *file;

  const Image
    *image;

  PixelChannel
    channel;

  double
    target;

  ssize_t
    y;
} LocationRowScan;

static MagickBooleanType PrintLocationMatch(const LocationRowScan *scan,
  const ssize_t *x,ssize_t *n,const Quantum **p)
{
  const ChannelLocationsReport
    *report = scan->report;

  FILE
    *file = scan->file;

  const Image
    *image = scan->image;

  const PixelChannel
    channel = scan->channel;

  const double
    target = scan->target;

  const ssize_t
    y = scan->y;

  MagickBooleanType
    match;

  ssize_t
    offset;

  PixelTrait traits = GetPixelChannelTraits(image,channel);
  if (traits == UndefinedPixelTrait)
    return(MagickFalse);
  offset=GetPixelChannelOffset(image,channel);
  match=(MagickBooleanType) (fabs((double) (*p)[offset]-target) < MagickEpsilon);
  if (match != MagickFalse)
    {
      if ((report->locations != 0) &&
          (*n >= (ssize_t) report->locations))
        return(MagickTrue);
      (void) FormatLocaleFile(file," %.17g,%.17g",(double) *x,(double) y);
      (*n)++;
    }
  *p+=(ptrdiff_t) GetPixelChannels(image);
  return(MagickFalse);
}

static void PrintRowLocations(const LocationRowScan *scan,ssize_t *x,
  ssize_t *n,const Quantum **p)
{
  const Image
    *image = scan->image;

  for (*x=0; *x < (ssize_t) image->columns; (*x)++)
  {
    if (PrintLocationMatch(scan,x,n,p) != MagickFalse)
      break;
  }
}

static ssize_t PrintChannelLocations(const ChannelLocationsReport *report,
  const PixelChannel channel,const char *name)
{
  FILE
    *file = report->file;

  const Image
    *image = report->image;

  double
    target;

  ExceptionInfo
    *exception;

  ssize_t
    n,
    y;

  target=GetLocationTarget(report,channel);
  (void) FormatLocaleFile(file,"  %s: %.*g (%.*g)",name,GetMagickPrecision(),
    target,GetMagickPrecision(),QuantumScale*target);
  exception=AcquireExceptionInfo();
  n=0;
  for (y=0; y < (ssize_t) image->rows; y++)
  {
    const Quantum
      *p;

    LocationRowScan
      scan;

    ssize_t
      x;

    p=GetVirtualPixels(image,0,y,image->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    scan.report=report;
    scan.file=file;
    scan.image=image;
    scan.channel=channel;
    scan.target=target;
    scan.y=y;
    PrintRowLocations(&scan,&x,&n,&p);
    if (x < (ssize_t) image->columns)
      break;
  }
  (void) FormatLocaleFile(file,"\n");
  return(n);
}

static ssize_t PrintChannelMoments(const ChannelMomentsReport *report,
  const PixelChannel channel,const char *name)
{
  FILE
    *file = report->file;

  const double
    scale = report->scale;

  const ChannelMoments
    *channel_moments = report->channel_moments;

  double
    powers[MaximumNumberOfImageMoments] =
      { 1.0, 2.0, 3.0, 3.0, 6.0, 4.0, 6.0, 4.0 };

  ssize_t
    i;

  ssize_t
    n;

  n=FormatLocaleFile(file,"    %s:\n",name);
  n+=FormatLocaleFile(file,"      Centroid: %.*g,%.*g\n",
    GetMagickPrecision(),channel_moments[channel].centroid.x,
    GetMagickPrecision(),channel_moments[channel].centroid.y);
  n+=FormatLocaleFile(file,"      Ellipse Semi-Major/Minor axis: %.*g,%.*g\n",
    GetMagickPrecision(),channel_moments[channel].ellipse_axis.x,
    GetMagickPrecision(),channel_moments[channel].ellipse_axis.y);
  n+=FormatLocaleFile(file,"      Ellipse angle: %.*g\n",
    GetMagickPrecision(),channel_moments[channel].ellipse_angle);
  n+=FormatLocaleFile(file,"      Ellipse eccentricity: %.*g\n",
    GetMagickPrecision(),channel_moments[channel].ellipse_eccentricity);
  n+=FormatLocaleFile(file,"      Ellipse intensity: %.*g (%.*g)\n",
    GetMagickPrecision(),pow(scale,powers[0])*
    channel_moments[channel].ellipse_intensity,GetMagickPrecision(),
    channel_moments[channel].ellipse_intensity);
  for (i=0; i < MaximumNumberOfImageMoments; i++)
    n+=FormatLocaleFile(file,"      I%.17g: %.*g (%.*g)\n",i+1.0,
      GetMagickPrecision(),channel_moments[channel].invariant[i]/pow(scale,
      powers[i]),GetMagickPrecision(),channel_moments[channel].invariant[i]);
  return(n);
}

static ssize_t PrintPerceptualHashRows(FILE *file,
  const ChannelPerceptualHash *channel_phash,const PixelChannel channel)
{
  ssize_t
    j,
    n;

  n=0;
  for (j=0; j < MaximumNumberOfPerceptualHashes; j++)
  {
    ssize_t
      k;

    n+=FormatLocaleFile(file,"      PH%.17g: ",(double) j+1);
    for (k=0; k < (ssize_t) channel_phash[0].number_colorspaces; k++)
    {
      n+=FormatLocaleFile(file,"%.*g",GetMagickPrecision(),
        channel_phash[channel].phash[k][j]);
      if (k < (ssize_t) (channel_phash[0].number_colorspaces-1))
        n+=FormatLocaleFile(file,", ");
    }
    n+=FormatLocaleFile(file,"\n");
  }
  return(n);
}

static void PrintPerceptualHashColorspaces(FILE *file,
  const ChannelPerceptualHash *channel_phash)
{
  ssize_t
    i;

  (void) FormatLocaleFile(file,"  Channel perceptual hash: ");
  for (i=0; i < (ssize_t) channel_phash[0].number_colorspaces; i++)
  {
    (void) FormatLocaleFile(file,"%s",CommandOptionToMnemonic(
      MagickColorspaceOptions,(ssize_t) channel_phash[0].colorspace[i]));
    if (i < (ssize_t) (channel_phash[0].number_colorspaces-1))
      (void) FormatLocaleFile(file,", ");
  }
  (void) FormatLocaleFile(file,"\n");
}

static ssize_t PrintChannelPerceptualHash(Image *image,FILE *file,
  const ChannelPerceptualHash *channel_phash)
{
  ssize_t
    i;

  ssize_t
    n;

  PrintPerceptualHashColorspaces(file,channel_phash);
  n=0;
  for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
  {
    PixelChannel
      channel;

    PixelTrait
      traits;

    channel=GetPixelChannelChannel(image,i);
    if (channel == IndexPixelChannel)
      continue;
    traits=GetPixelChannelTraits(image,channel);
    if (traits == UndefinedPixelTrait)
      continue;
    n=FormatLocaleFile(file,"    Channel %.17g:\n",(double) channel);
    n+=PrintPerceptualHashRows(file,channel_phash,channel);
  }
  return(n);
}

static ssize_t PrintChannelStatistics(const ChannelStatisticsReport *report,
  const PixelChannel channel,const char *name)
{
#define StatisticsFormat "    %s:\n      min: %.*g  (%.*g)\n      " \
  "max: %.*g (%.*g)\n      mean: %.*g (%.*g)\n      median: %.*g (%.*g)\n      " \
  "standard deviation: %.*g (%.*g)\n      kurtosis: %.*g\n      " \
  "skewness: %.*g\n      entropy: %.*g\n"

  FILE
    *file = report->file;

  const double
    scale = report->scale;

  const ChannelStatistics
    *channel_statistics = report->channel_statistics;

  ssize_t
    n;

  n=FormatLocaleFile(file,StatisticsFormat,name,GetMagickPrecision(),
    (double) ClampToQuantum((MagickRealType) (scale*
    channel_statistics[channel].minima)),GetMagickPrecision(),
    channel_statistics[channel].minima/(double) QuantumRange,
    GetMagickPrecision(),(double) ClampToQuantum((MagickRealType) (scale*
    channel_statistics[channel].maxima)),GetMagickPrecision(),
    channel_statistics[channel].maxima/(double) QuantumRange,
    GetMagickPrecision(),scale*channel_statistics[channel].mean,
    GetMagickPrecision(),channel_statistics[channel].mean/(double) QuantumRange,
    GetMagickPrecision(),scale*channel_statistics[channel].median,
    GetMagickPrecision(),channel_statistics[channel].median/(double) QuantumRange,
    GetMagickPrecision(),scale*channel_statistics[channel].standard_deviation,
    GetMagickPrecision(),channel_statistics[channel].standard_deviation/
    (double) QuantumRange,GetMagickPrecision(),
    channel_statistics[channel].kurtosis,GetMagickPrecision(),
    channel_statistics[channel].skewness,GetMagickPrecision(),
    channel_statistics[channel].entropy);
  return(n);
}

static inline MagickBooleanType HasPageGeometry(const Image *image)
{
  return(((image->page.width != 0) || (image->page.height != 0) ||
    (image->page.x != 0) || (image->page.y != 0)) ? MagickTrue : MagickFalse);
}

static inline MagickBooleanType IsSingleUnnumberedImage(const Image *image)
{
  return(((GetPreviousImageInList(image) == (Image *) NULL) &&
    (GetNextImageInList(image) == (Image *) NULL) && (image->scene == 0)) ?
    MagickTrue : MagickFalse);
}

static inline MagickBooleanType HasChromaticity(const Image *image)
{
  return(((image->chromaticity.red_primary.x != 0.0) ||
    (image->chromaticity.green_primary.x != 0.0) ||
    (image->chromaticity.blue_primary.x != 0.0) ||
    (image->chromaticity.white_point.x != 0.0)) ? MagickTrue : MagickFalse);
}

static inline MagickBooleanType IsDirectoryNameCharacter(const char *q,
  const char *d,const ImageInfo *image_info)
{
  return(((*q != '\xff') && (*q != '\0') &&
    ((size_t) (q-d+1) < sizeof(image_info->filename))) ? MagickTrue :
    MagickFalse);
}

static void PrintRGBChannelDepths(FILE *file,const Image *image,
  const ChannelStatistics *channel_statistics)
{
  if ((GetPixelRedTraits(image) & UpdatePixelTrait) != 0)
    (void) FormatLocaleFile(file,"    Red: %.17g-bit\n",(double)
      channel_statistics[RedPixelChannel].depth);
  if ((GetPixelGreenTraits(image) & UpdatePixelTrait) != 0)
    (void) FormatLocaleFile(file,"    Green: %.17g-bit\n",(double)
      channel_statistics[GreenPixelChannel].depth);
  if ((GetPixelBlueTraits(image) & UpdatePixelTrait) != 0)
    (void) FormatLocaleFile(file,"    Blue: %.17g-bit\n",(double)
      channel_statistics[BluePixelChannel].depth);
}

static void PrintCMYKChannelDepths(FILE *file,const Image *image,
  const ChannelStatistics *channel_statistics)
{
  if ((GetPixelCyanTraits(image) & UpdatePixelTrait) != 0)
    (void) FormatLocaleFile(file,"    Cyan: %.17g-bit\n",(double)
      channel_statistics[CyanPixelChannel].depth);
  if ((GetPixelMagentaTraits(image) & UpdatePixelTrait) != 0)
    (void) FormatLocaleFile(file,"    Magenta: %.17g-bit\n",(double)
      channel_statistics[MagentaPixelChannel].depth);
  if ((GetPixelYellowTraits(image) & UpdatePixelTrait) != 0)
    (void) FormatLocaleFile(file,"    Yellow: %.17g-bit\n",(double)
      channel_statistics[YellowPixelChannel].depth);
  if ((GetPixelBlackTraits(image) & UpdatePixelTrait) != 0)
    (void) FormatLocaleFile(file,"    Black: %.17g-bit\n",(double)
      channel_statistics[BlackPixelChannel].depth);
}

static void PrintAllChannelDepths(FILE *file,const Image *image,
  const ChannelStatistics *channel_statistics)
{
  ssize_t
    i;

  for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
  {
    PixelChannel channel = GetPixelChannelChannel(image,i);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    if ((traits & UpdatePixelTrait) != 0)
      (void) FormatLocaleFile(file,"    Channel %.17g: %.17g-bit\n",
        (double) i,(double) channel_statistics[channel].depth);
  }
}

static void PrintMaskChannelDepths(FILE *file,const Image *image,
  const ChannelStatistics *channel_statistics)
{
  if (image->alpha_trait != UndefinedPixelTrait)
    (void) FormatLocaleFile(file,"    Alpha: %.17g-bit\n",(double)
      channel_statistics[AlphaPixelChannel].depth);
  if ((image->channels & ReadMaskChannel) != 0)
    (void) FormatLocaleFile(file,"    Read mask: %.17g-bit\n",(double)
      channel_statistics[ReadMaskPixelChannel].depth);
  if ((image->channels & WriteMaskChannel) != 0)
    (void) FormatLocaleFile(file,"    Write mask: %.17g-bit\n",(double)
      channel_statistics[WriteMaskPixelChannel].depth);
  if ((image->channels & CompositeMaskChannel) != 0)
    (void) FormatLocaleFile(file,"    Composite mask: %.17g-bit\n",
      (double) channel_statistics[CompositeMaskPixelChannel].depth);
}

static void PrintMetaChannelDepths(FILE *file,const Image *image,
  const ChannelStatistics *channel_statistics)
{
  ssize_t
    i;

  if (image->number_meta_channels != 0)
    for (i=0; i < (ssize_t) image->number_meta_channels; i++)
    {
      PixelChannel
        channel = (PixelChannel) (MetaPixelChannels+i);

      (void) FormatLocaleFile(file,"    Meta channel[%.17g]: %.17g-bit\n",
        (double) i,(double) channel_statistics[channel].depth);
    }
}

static void PrintChannelDepths(FILE *file,const Image *image,
  const ColorspaceType colorspace,const ChannelStatistics *channel_statistics)
{
  (void) FormatLocaleFile(file,"  Channel depth:\n");
  switch (colorspace)
  {
    case RGBColorspace:
    case sRGBColorspace:
    {
      PrintRGBChannelDepths(file,image,channel_statistics);
      break;
    }
    case CMYKColorspace:
    {
      PrintCMYKChannelDepths(file,image,channel_statistics);
      break;
    }
    case LinearGRAYColorspace:
    case GRAYColorspace:
    {
      if ((GetPixelGrayTraits(image) & UpdatePixelTrait) != 0)
        (void) FormatLocaleFile(file,"    Gray: %.17g-bit\n",(double)
          channel_statistics[GrayPixelChannel].depth);
      break;
    }
    default:
    {
      PrintAllChannelDepths(file,image,channel_statistics);
      break;
    }
  }
  PrintMaskChannelDepths(file,image,channel_statistics);
  PrintMetaChannelDepths(file,image,channel_statistics);
}

#endif
