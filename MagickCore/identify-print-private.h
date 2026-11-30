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
  printers of IdentifyImage, ChannelMomentsReport to
  PrintAuxiliaryChannelStatistics; included by that file only.
*/
#ifndef MAGICKCORE_IDENTIFY_PRINT_PRIVATE_H
#define MAGICKCORE_IDENTIFY_PRINT_PRIVATE_H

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

static void PrintImageProperties(FILE *file,Image *image,
  ExceptionInfo *exception)
{
  const char
    *property,
    *value;

  ResetImagePropertyIterator(image);
  property=GetNextImageProperty(image);
  if (property != (const char *) NULL)
    {
      /*
        Display image properties.
      */
      (void) FormatLocaleFile(file,"  Properties:\n");
      while (property != (const char *) NULL)
      {
        (void) FormatLocaleFile(file,"    %s: ",property);
        value=GetImageProperty(image,property,exception);
        if (value != (const char *) NULL)
          (void) FormatLocaleFile(file,"%s\n",value);
        property=GetNextImageProperty(image);
      }
    }
}

static void PrintRGBChannelMoments(const Image *image,
  const ChannelMomentsReport *report)
{
  if ((GetPixelRedTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelMoments(report,RedPixelChannel,"Red");
  if ((GetPixelGreenTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelMoments(report,GreenPixelChannel,"Green");
  if ((GetPixelBlueTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelMoments(report,BluePixelChannel,"Blue");
}

static void PrintCMYKChannelMoments(const Image *image,
  const ChannelMomentsReport *report)
{
  if ((GetPixelCyanTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelMoments(report,CyanPixelChannel,"Cyan");
  if ((GetPixelMagentaTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelMoments(report,MagentaPixelChannel,"Magenta");
  if ((GetPixelYellowTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelMoments(report,YellowPixelChannel,"Yellow");
  if ((GetPixelBlackTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelMoments(report,BlackPixelChannel,"Black");
}

static void PrintUpdatedChannelMoments(const ChannelMomentsReport *report,
  const PixelTrait traits,const PixelChannel channel,const char *name)
{
  if ((traits & UpdatePixelTrait) != 0)
    (void) PrintChannelMoments(report,channel,name);
}

static void PrintAlphaAndImageMoments(FILE *file,const Image *image,
  const ColorspaceType colorspace,const ChannelMomentsReport *report)
{
  if (image->alpha_trait != UndefinedPixelTrait)
    (void) PrintChannelMoments(report,AlphaPixelChannel,"Alpha");
  if (colorspace != GRAYColorspace)
    {
      (void) FormatLocaleFile(file,"  Image moments:\n");
      (void) PrintChannelMoments(report,CompositePixelChannel,"Overall");
    }
}

static void PrintChannelMomentsTable(FILE *file,const Image *image,
  const ColorspaceType colorspace,ChannelMoments *channel_moments)
{
  double
    scale;

  ssize_t
    i;

  ChannelMomentsReport report;

  scale=(double) ((1UL << image->depth)-1);
  report.file=file;
  report.scale=scale;
  report.channel_moments=channel_moments;

  (void) FormatLocaleFile(file,"  Channel Hu moments:\n");
  switch (colorspace)
  {
    case RGBColorspace:
    case sRGBColorspace:
    {
      PrintRGBChannelMoments(image,&report);
      break;
    }
    case CMYKColorspace:
    {
      PrintCMYKChannelMoments(image,&report);
      break;
    }
    case GRAYColorspace:
    {
      PrintUpdatedChannelMoments(&report,GetPixelGrayTraits(image),
        GrayPixelChannel,"Gray");
      break;
    }
    default:
    {
      for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
      {
        char
          label[MagickPathExtent];

        PixelChannel channel = GetPixelChannelChannel(image,i);
        PixelTrait traits = GetPixelChannelTraits(image,channel);
        if ((traits & UpdatePixelTrait) != 0)
          {
            (void) FormatLocaleString(label,MagickPathExtent,
              "Channel %.17g",(double) i);
            (void) PrintChannelMoments(&report,channel,label);
          }
      }
      break;
    }
  }
  PrintAlphaAndImageMoments(file,image,colorspace,&report);
}

typedef struct _IPTCTagName
{
  long
    key;

  const char
    *name;
} IPTCTagName;

static const IPTCTagName
  IPTCTagNames[] =
  {
    { 5, "Image Name" },
    { 7, "Edit Status" },
    { 10, "Priority" },
    { 15, "Category" },
    { 20, "Supplemental Category" },
    { 22, "Fixture Identifier" },
    { 25, "Keyword" },
    { 30, "Release Date" },
    { 35, "Release Time" },
    { 40, "Special Instructions" },
    { 45, "Reference Service" },
    { 47, "Reference Date" },
    { 50, "Reference Number" },
    { 55, "Created Date" },
    { 60, "Created Time" },
    { 65, "Originating Program" },
    { 70, "Program Version" },
    { 75, "Object Cycle" },
    { 80, "Byline" },
    { 85, "Byline Title" },
    { 90, "City" },
    { 92, "Sub-Location" },
    { 95, "Province State" },
    { 100, "Country Code" },
    { 101, "Country" },
    { 103, "Original Transmission Reference" },
    { 105, "Headline" },
    { 110, "Credit" },
    { 115, "Src" },
    { 116, "Copyright String" },
    { 120, "Caption" },
    { 121, "Local Caption" },
    { 122, "Caption Writer" },
    { 200, "Custom Field 1" },
    { 201, "Custom Field 2" },
    { 202, "Custom Field 3" },
    { 203, "Custom Field 4" },
    { 204, "Custom Field 5" },
    { 205, "Custom Field 6" },
    { 206, "Custom Field 7" },
    { 207, "Custom Field 8" },
    { 208, "Custom Field 9" },
    { 209, "Custom Field 10" },
    { 210, "Custom Field 11" },
    { 211, "Custom Field 12" },
    { 212, "Custom Field 13" },
    { 213, "Custom Field 14" },
    { 214, "Custom Field 15" },
    { 215, "Custom Field 16" },
    { 216, "Custom Field 17" },
    { 217, "Custom Field 18" },
    { 218, "Custom Field 19" },
    { 219, "Custom Field 20" }
  };

static const char *GetIPTCTagName(const long record)
{
  size_t
    i;

  for (i=0; i < (sizeof(IPTCTagNames)/sizeof(*IPTCTagNames)); i++)
    if (IPTCTagNames[i].key == record)
      return(IPTCTagNames[i].name);
  return("unknown");
}

static void PrintIPTCValue(FILE *file,const StringInfo *profile,
  const ssize_t i,const size_t length)
{
  char
    *attribute,
    **attribute_list;

  ssize_t
    j;

  attribute=(char *) NULL;
  if (~length >= (MagickPathExtent-1))
    attribute=(char *) AcquireQuantumMemory(length+MagickPathExtent,
      sizeof(*attribute));
  if (attribute != (char *) NULL)
    {
      (void) CopyMagickString(attribute,(char *)
        GetStringInfoDatum(profile)+i,length+1);
      attribute_list=StringToList(attribute);
      if (attribute_list != (char **) NULL)
        {
          for (j=0; attribute_list[j] != (char *) NULL; j++)
          {
            (void) fputs(attribute_list[j],file);
            (void) fputs("\n",file);
            attribute_list[j]=(char *) RelinquishMagickMemory(
              attribute_list[j]);
          }
          attribute_list=(char **) RelinquishMagickMemory(
            attribute_list);
        }
      attribute=DestroyString(attribute);
    }
}

static void PrintIPTCProfile(FILE *file,const StringInfo *profile)
{
  ssize_t
    i;

  const char
    *tag;

  long
    dataset,
    record,
    sentinel;

  size_t
    length,
    profile_length;

  profile_length=GetStringInfoLength(profile);
  for (i=0; i < (ssize_t) profile_length-5; i+=(ssize_t) length)
  {
    length=1;
    sentinel=GetStringInfoDatum(profile)[i++];
    if (sentinel != 0x1c)
      continue;
    dataset=GetStringInfoDatum(profile)[i++];
    record=GetStringInfoDatum(profile)[i++];
    tag=GetIPTCTagName(record);
    (void) FormatLocaleFile(file,"      %s[%.17g,%.17g]: ",tag,
      (double) dataset,(double) record);
    length=(size_t) (GetStringInfoDatum(profile)[i++] << 8);
    length|=GetStringInfoDatum(profile)[i++];
    length=MagickMin(length,profile_length-(size_t) i);
    PrintIPTCValue(file,profile,i,length);
  }
}

static void PrintImageProfiles(FILE *file,Image *image)
{
  const char
    *name;

  ResetImageProfileIterator(image);
  name=GetNextImageProfile(image);
  if (name != (char *) NULL)
    {
      const StringInfo
        *profile;

      /*
        Identify image profiles.
      */
      (void) FormatLocaleFile(file,"  Profiles:\n");
      while (name != (char *) NULL)
      {
        profile=GetImageProfile(image,name);
        if (profile == (StringInfo *) NULL)
          continue;
        (void) FormatLocaleFile(file,"    Profile-%s: %.17g bytes\n",name,
          (double) GetStringInfoLength(profile));
        if (LocaleCompare(name,"iptc") == 0)
          PrintIPTCProfile(file,profile);
        if (image->debug != MagickFalse)
          PrintStringInfo(file,name,profile);
        name=GetNextImageProfile(image);
      }
    }
}

static void PrintImageColormap(FILE *file,const Image *image,
  ExceptionInfo *exception)
{
  char
    color[MagickPathExtent];

  ssize_t
    i;

  char
    hex[MagickPathExtent],
    tuple[MagickPathExtent];

  PixelInfo
    pixel;

  PixelInfo
    *magick_restrict c;

  GetPixelInfo(image,&pixel);
  c=image->colormap;
  for (i=0; i < (ssize_t) image->colors; i++)
  {
    pixel=(*c);
    (void) CopyMagickString(tuple,"(",MagickPathExtent);
    ConcatenateColorComponent(&pixel,RedPixelChannel,X11Compliance,
      tuple);
    (void) ConcatenateMagickString(tuple,",",MagickPathExtent);
    ConcatenateColorComponent(&pixel,GreenPixelChannel,X11Compliance,
      tuple);
    (void) ConcatenateMagickString(tuple,",",MagickPathExtent);
    ConcatenateColorComponent(&pixel,BluePixelChannel,X11Compliance,
      tuple);
    if (pixel.colorspace == CMYKColorspace)
      {
        (void) ConcatenateMagickString(tuple,",",MagickPathExtent);
        ConcatenateColorComponent(&pixel,BlackPixelChannel,
          X11Compliance,tuple);
      }
    if (pixel.alpha_trait != UndefinedPixelTrait)
      {
        (void) ConcatenateMagickString(tuple,",",MagickPathExtent);
        ConcatenateColorComponent(&pixel,AlphaPixelChannel,
          X11Compliance,tuple);
      }
    (void) ConcatenateMagickString(tuple,")",MagickPathExtent);
    (void) QueryColorname(image,&pixel,SVGCompliance,color,
      exception);
    GetColorTuple(&pixel,MagickTrue,hex);
    (void) FormatLocaleFile(file,"    %g: %s %s %s\n",(double) i,tuple,
      hex,color);
    c++;
  }
}

static void PrintImageChromaticity(FILE *file,const Image *image)
{
  /*
    Display image chromaticity.
  */
  (void) FormatLocaleFile(file,"  Chromaticity:\n");
  (void) FormatLocaleFile(file,"    red primary: (%g,%g,%g)\n",
    image->chromaticity.red_primary.x,image->chromaticity.red_primary.y,
    image->chromaticity.red_primary.z);
  (void) FormatLocaleFile(file,"    green primary: (%g,%g,%g)\n",
    image->chromaticity.green_primary.x,image->chromaticity.green_primary.y,
    image->chromaticity.green_primary.z);
  (void) FormatLocaleFile(file,"    blue primary: (%g,%g,%g)\n",
    image->chromaticity.blue_primary.x,image->chromaticity.blue_primary.y,
    image->chromaticity.blue_primary.z);
  (void) FormatLocaleFile(file,"    white point: (%g,%g,%g)\n",
    image->chromaticity.white_point.x,image->chromaticity.white_point.y,
    image->chromaticity.white_point.z);
}

static void PrintTileProperties(FILE *file,Image *tile,
  ExceptionInfo *exception)
{
  const char
    *property,
    *value;

  ResetImagePropertyIterator(tile);
  property=GetNextImageProperty(tile);
  while (property != (const char *) NULL)
  {
    (void) FormatLocaleFile(file,"  %s:\n",property);
    value=GetImageProperty(tile,property,exception);
    if (value != (const char *) NULL)
      (void) FormatLocaleFile(file,"%s\n",value);
    property=GetNextImageProperty(tile);
  }
}

static void PrintImageDirectory(FILE *file,const Image *image,
  ExceptionInfo *exception)
{
  Image
    *tile;

  ImageInfo
    *image_info;

  char
    *d,
    *q;

  WarningHandler
    handler;

  /*
    Display visual image directory.
  */
  image_info=AcquireImageInfo();
  (void) CloneString(&image_info->size,"64x64");
  (void) FormatLocaleFile(file,"  Directory:\n");
  for (d=image->directory; *d != '\0'; d++)
  {
    q=d;
    while (IsDirectoryNameCharacter(q,d,image_info) != MagickFalse)
      q++;
    (void) CopyMagickString(image_info->filename,d,(size_t) (q-d+1));
    d=q;
    (void) FormatLocaleFile(file,"    %s",image_info->filename);
    handler=SetWarningHandler((WarningHandler) NULL);
    tile=StrictReadImage(image_info,exception);
    (void) SetWarningHandler(handler);
    if (tile == (Image *) NULL)
      {
        (void) FormatLocaleFile(file,"\n");
        continue;
      }
    (void) FormatLocaleFile(file," %.17gx%.17g %s\n",(double)
      tile->magick_columns,(double) tile->magick_rows,tile->magick);
    (void) SignatureImage(tile,exception);
    PrintTileProperties(file,tile,exception);
    tile=DestroyImage(tile);
  }
  image_info=DestroyImageInfo(image_info);
}

static char *FormatPointList(const PointInfo *point_list,
  const size_t number_points)
{
  char
    buffer[MagickPathExtent];

  char
    *points;

  ssize_t
    n;

  points=AcquireString("");
  for (n=0; n < (ssize_t) number_points; n++)
  {
    (void) FormatLocaleString(buffer,MagickPathExtent,"%g,%g ",
      point_list[n].x,point_list[n].y);
    (void) ConcatenateString(&points,buffer);
  }
  return(points);
}

static void PrintConvexHullAndBoundingBox(FILE *file,Image *image,
  ExceptionInfo *exception)
{
  char
    *points;

  PointInfo
    *bounding_box,
    *convex_hull;

  size_t
    number_points;

  /*
    Display convex hull & minimum bounding box.
  */
  convex_hull=GetImageConvexHull(image,&number_points,exception);
  if (convex_hull != (PointInfo *) NULL)
    {
      points=FormatPointList(convex_hull,number_points);
      convex_hull=(PointInfo *) RelinquishMagickMemory(convex_hull);
      (void) FormatLocaleFile(file,"  Convex hull: ");
      (void) FormatLocaleFile(file,"%s\n",points);
      points=DestroyString(points);
    }
  bounding_box=GetImageMinimumBoundingBox(image,&number_points,exception);
  if (bounding_box != (PointInfo *) NULL)
    {
      points=FormatPointList(bounding_box,number_points);
      bounding_box=(PointInfo *) RelinquishMagickMemory(bounding_box);
      (void) FormatLocaleFile(file,"  Minimum bounding box: ");
      (void) FormatLocaleFile(file,"%s\n",points);
      points=DestroyString(points);
    }
}

static void PrintAlphaColor(FILE *file,const Image *image,
  const Quantum *p,ExceptionInfo *exception)
{
  char
    tuple[MagickPathExtent];

  PixelInfo
    pixel;

  GetPixelInfo(image,&pixel);
  GetPixelInfoPixel(image,p,&pixel);
  (void) QueryColorname(image,&pixel,SVGCompliance,tuple,
    exception);
  (void) FormatLocaleFile(file,"  Alpha: %s ",tuple);
  GetColorTuple(&pixel,MagickTrue,tuple);
  (void) FormatLocaleFile(file,"  %s\n",tuple);
}

static void PrintAllChannelLocations(const Image *image,
  const ChannelLocationsReport *report)
{
  ssize_t
    i;

  for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
  {
    PixelChannel channel = GetPixelChannelChannel(image,i);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    if ((traits & UpdatePixelTrait) != 0)
      (void) PrintChannelLocations(report,channel,"Channel");
  }
}

static void PrintUpdatedChannelLocations(const ChannelLocationsReport *report,
  const PixelTrait traits,const PixelChannel channel,const char *name)
{
  if ((traits & UpdatePixelTrait) != 0)
    (void) PrintChannelLocations(report,channel,name);
}

static void PrintColorspaceLocations(const Image *image,
  const ColorspaceType colorspace,ChannelLocationsReport report)
{
  switch (colorspace)
  {
    case RGBColorspace:
    case sRGBColorspace:
    {
      PrintUpdatedChannelLocations(&report,GetPixelRedTraits(image),
        RedPixelChannel,"Red");
      PrintUpdatedChannelLocations(&report,GetPixelGreenTraits(image),
        GreenPixelChannel,"Green");
      PrintUpdatedChannelLocations(&report,GetPixelBlueTraits(image),
        BluePixelChannel,"Blue");
      break;
    }
    case CMYKColorspace:
    {
      PrintUpdatedChannelLocations(&report,GetPixelCyanTraits(image),
        CyanPixelChannel,"Cyan");
      PrintUpdatedChannelLocations(&report,GetPixelMagentaTraits(image),
        MagentaPixelChannel,"Magenta");
      PrintUpdatedChannelLocations(&report,GetPixelYellowTraits(image),
        YellowPixelChannel,"Yellow");
      PrintUpdatedChannelLocations(&report,GetPixelBlackTraits(image),
        BlackPixelChannel,"Black");
      break;
    }
    case LinearGRAYColorspace:
    case GRAYColorspace:
    {
      PrintUpdatedChannelLocations(&report,GetPixelGrayTraits(image),
        GrayPixelChannel,"Gray");
      break;
    }
    default:
    {
      PrintAllChannelLocations(image,&report);
      break;
    }
  }
}

static void PrintImageArtifacts(FILE *file,Image *image)
{
  const char
    *artifact,
    *value;

  ResetImageArtifactIterator(image);
  artifact=GetNextImageArtifact(image);
  if (artifact != (const char *) NULL)
    {
      /*
        Display image artifacts.
      */
      (void) FormatLocaleFile(file,"  Artifacts:\n");
      while (artifact != (const char *) NULL)
      {
        (void) FormatLocaleFile(file,"    %s: ",artifact);
        value=GetImageArtifact(image,artifact);
        if (value != (const char *) NULL)
          (void) FormatLocaleFile(file,"%s\n",value);
        artifact=GetNextImageArtifact(image);
      }
    }
}

static void PrintImageColormapEntries(FILE *file,Image *image,ExceptionInfo *exception)
{
  if (image->storage_class == PseudoClass)
    {
      (void) FormatLocaleFile(file,"  Colormap entries: %.17g\n",(double)
        image->colors);
      (void) FormatLocaleFile(file,"  Colormap:\n");
      if (image->colors <= 1024)
        PrintImageColormap(file,image,exception);
    }
}

static void PrintImageTimeToLive(FILE *file,const Image *image)
{
  int
    expired;

  if (image->ttl != (time_t) 0)
    {
      char
        iso8601[sizeof("9999-99-99T99:99:99Z")];

      int
        seconds;

      struct tm
        timestamp;

      (void) GetMagickUTCTime(&image->ttl,&timestamp);
      (void) strftime(iso8601,sizeof(iso8601),"%Y-%m-%dT%H:%M:%SZ",&timestamp);
      seconds=MagickMax((int)(image->ttl-GetMagickTime()),0);
      expired=' ';
      if (seconds == 0)
        expired='*';
      (void) FormatLocaleFile(file,"  Time-to-live: %g:%02g:%02g:%02g%c %s\n",
        ceil((double) (seconds/(3600*24))),
        ceil((double) ((seconds % (24*3600))/3600)),
        ceil((double) ((seconds % 3600)/60)),
        ceil((double) ((seconds % 3600) % 60)),expired,iso8601);
    }
}

static void PrintImageRegistry(FILE *file,ExceptionInfo *exception)
{
  const char
    *registry,
    *value;

  ResetImageRegistryIterator();
  registry=GetNextImageRegistry();
  if (registry != (const char *) NULL)
    {
      /*
        Display image registry.
      */
      (void) FormatLocaleFile(file,"  Registry:\n");
      while (registry != (const char *) NULL)
      {
        (void) FormatLocaleFile(file,"    %s: ",registry);
        value=(const char *) GetImageRegistry(StringRegistryType,registry,
          exception);
        if (value != (const char *) NULL)
          (void) FormatLocaleFile(file,"%s\n",value);
        registry=GetNextImageRegistry();
      }
    }
}

static void PrintImageClippingPath(FILE *file,Image *image,
  ExceptionInfo *exception)
{
  char
    key[MagickPathExtent];

  const char
    *value;

  (void) FormatLocaleString(key,MagickPathExtent,"8BIM:1999,2998:#1");
  value=GetImageProperty(image,key,exception);
  if (value != (const char *) NULL)
    {
      /*
        Display clipping path.
      */
      (void) FormatLocaleFile(file,"  Clipping path: ");
      if (strlen(value) > 80)
        (void) fputc('\n',file);
      (void) FormatLocaleFile(file,"%s\n",value);
    }
}

static void PrintImageColorsSummary(FILE *file,const Image *image)
{
  char
    buffer[MagickPathExtent];

  if (image->storage_class == DirectClass)
    {
      if (image->total_colors != 0)
        {
          (void) FormatMagickSize(image->total_colors,MagickFalse,"B",
            MagickPathExtent,buffer);
          (void) FormatLocaleFile(file,"%s ",buffer);
        }
    }
  else
    if (image->total_colors <= image->colors)
      (void) FormatLocaleFile(file,"%.17gc ",(double)
        image->colors);
    else
      (void) FormatLocaleFile(file,"%.17g=>%.17gc ",(double)
        image->total_colors,(double) image->colors);
}

static void PrintImageSummaryHeader(FILE *file,const Image *image)
{
  if ((*image->magick_filename != '\0') &&
      (LocaleCompare(image->magick_filename,image->filename) != 0))
    (void) FormatLocaleFile(file,"%s=>",image->magick_filename);
  if (IsSingleUnnumberedImage(image) != MagickFalse)
    (void) FormatLocaleFile(file,"%s ",image->filename);
  else
    (void) FormatLocaleFile(file,"%s[%.17g] ",image->filename,(double)
      image->scene);
  (void) FormatLocaleFile(file,"%s ",image->magick);
  if ((image->magick_columns != 0) || (image->magick_rows != 0))
    if ((image->magick_columns != image->columns) ||
        (image->magick_rows != image->rows))
      (void) FormatLocaleFile(file,"%.17gx%.17g=>",(double)
        image->magick_columns,(double) image->magick_rows);
  (void) FormatLocaleFile(file,"%.17gx%.17g ",(double) image->columns,
    (double) image->rows);
}

static void PrintImageSummaryAttributes(FILE *file,const Image *image,
  const ColorspaceType colorspace)
{
  char
    buffer[MagickPathExtent];

  if (HasPageGeometry(image) != MagickFalse)
    (void) FormatLocaleFile(file,"%.17gx%.17g%+.20g%+.20g ",(double)
      image->page.width,(double) image->page.height,(double) image->page.x,
      (double) image->page.y);
  (void) FormatLocaleFile(file,"%.17g-bit ",(double) image->depth);
  if (image->type != UndefinedType)
    (void) FormatLocaleFile(file,"%s ",CommandOptionToMnemonic(
      MagickTypeOptions,(ssize_t) image->type));
  if (colorspace != UndefinedColorspace)
    (void) FormatLocaleFile(file,"%s ",CommandOptionToMnemonic(
      MagickColorspaceOptions,(ssize_t) colorspace));
  PrintImageColorsSummary(file,image);
  if (image->error.mean_error_per_pixel != 0.0)
    (void) FormatLocaleFile(file,"%.17g/%f/%fdb ",(double)
      (image->error.mean_error_per_pixel+0.5),
      image->error.normalized_mean_error,
      image->error.normalized_maximum_error);
  if (image->extent != 0)
    {
      (void) FormatMagickSize(image->extent,MagickTrue,"B",
        MagickPathExtent,buffer);
      (void) FormatLocaleFile(file,"%s ",buffer);
    }
}

static size_t GetLocationsLimit(const Image *image)
{
  const char
    *limit;

  size_t
    locations;

  limit=GetImageArtifact(image,"identify:limit");
  locations=0;
  if (limit != (const char *) NULL)
    locations=StringToUnsignedLong(limit);
  return(locations);
}

static void PrintImageHistogram(FILE *file,Image *image,
  ExceptionInfo *exception)
{
  const char
    *artifact;

  if (IsHistogramImage(image,exception) != MagickFalse)
    {
      (void) FormatLocaleFile(file,"  Colors: %.17g\n",(double)
        GetNumberColors(image,(FILE *) NULL,exception));
      (void) FormatLocaleFile(file,"  Histogram:\n");
      (void) GetNumberColors(image,file,exception);
    }
  else
    {
      artifact=GetImageArtifact(image,"identify:unique-colors");
      if (IsStringTrue(artifact) != MagickFalse)
        (void) FormatLocaleFile(file,"  Colors: %.17g\n",(double)
          GetNumberColors(image,(FILE *) NULL,exception));
    }
}

static void FindTransparentPixel(const Image *image,ssize_t *x,
  MagickBooleanType *found,const Quantum **p)
{
  for (*x=0; *x < (ssize_t) image->columns; (*x)++)
  {
    if (GetPixelAlpha(image,(*p)) == (Quantum) TransparentAlpha)
      {
        (*found)=MagickTrue;
        break;
      }
    (*p)+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void PrintTransparentPixel(FILE *file,const Image *image,ssize_t *x,
  ExceptionInfo *exception)
{
  const Quantum
    *p;

  ssize_t
    y;

  MagickBooleanType
    found = MagickFalse;

  p=(const Quantum *) NULL;
  for (y=0; y < (ssize_t) image->rows; y++)
  {
    p=GetVirtualPixels(image,0,y,image->columns,1,exception);
    if (p == (const Quantum *) NULL)
      break;
    FindTransparentPixel(image,x,&found,&p);
    if (found != MagickFalse)
      break;
  }
  if (found != MagickFalse)
    PrintAlphaColor(file,image,p,exception);
}

static void PrintChannelsFeatures(FILE *file,const Image *image,
  const ChannelFeatures *channel_features)
{
  ssize_t
    i;

  for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
  {
    char
      label[MagickPathExtent];

    PixelChannel channel = GetPixelChannelChannel(image,i);
    PixelTrait traits = GetPixelChannelTraits(image,channel);
    if ((traits & UpdatePixelTrait) != 0)
      {
        (void) FormatLocaleString(label,MagickPathExtent,
          "Channel %.17g",(double) i);
        (void) PrintChannelFeatures(file,channel,label,
          channel_features);
      }
  }
}

static void PrintGrayChannelStatistics(const Image *image,
  const ChannelStatisticsReport *report)
{
  if ((GetPixelGrayTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelStatistics(report,GrayPixelChannel,"Gray");
}

static void PrintGrayOrChannelStatistics(const Image *image,
  const ColorspaceType colorspace,ChannelStatisticsReport report)
{
  ssize_t
    i;

  switch (colorspace)
  {
    case LinearGRAYColorspace:
    case GRAYColorspace:
    {
      PrintGrayChannelStatistics(image,&report);
      break;
    }
    default:
    {
      for (i=0; i < (ssize_t) GetPixelChannels(image); i++)
      {
        char
          label[MagickPathExtent];

        PixelChannel channel = GetPixelChannelChannel(image,i);
        PixelTrait traits = GetPixelChannelTraits(image,channel);
        if ((traits & UpdatePixelTrait) != 0)
          {
            (void) FormatLocaleString(label,MagickPathExtent,
              "Channel %.17g",(double) i);
            (void) PrintChannelStatistics(&report,channel,label);
          }
      }
      break;
    }
  }
}

static void PrintCMYKOrOtherStatistics(const Image *image,
  const ColorspaceType colorspace,ChannelStatisticsReport report)
{
  switch (colorspace)
  {
    case CMYKColorspace:
    {
      if ((GetPixelCyanTraits(image) & UpdatePixelTrait) != 0)
        (void) PrintChannelStatistics(&report,CyanPixelChannel,"Cyan");
      if ((GetPixelMagentaTraits(image) & UpdatePixelTrait) != 0)
        (void) PrintChannelStatistics(&report,MagentaPixelChannel,
          "Magenta");
      if ((GetPixelYellowTraits(image) & UpdatePixelTrait) != 0)
        (void) PrintChannelStatistics(&report,YellowPixelChannel,"Yellow");
      if ((GetPixelBlackTraits(image) & UpdatePixelTrait) != 0)
        (void) PrintChannelStatistics(&report,BlackPixelChannel,"Black");
      break;
    }
    default:
    {
      PrintGrayOrChannelStatistics(image,colorspace,report);
      break;
    }
  }
}

static void PrintGrayOrChannelsFeatures(FILE *file,const Image *image,
  const ColorspaceType colorspace,const ChannelFeatures *channel_features)
{
  switch (colorspace)
  {
    case GRAYColorspace:
    {
      if ((GetPixelGrayTraits(image) & UpdatePixelTrait) != 0)
        (void) PrintChannelFeatures(file,GrayPixelChannel,"Gray",
          channel_features);
      break;
    }
    default:
    {
      PrintChannelsFeatures(file,image,channel_features);
      break;
    }
  }
}

static void PrintImageBaseFilename(FILE *file,const Image *image)
{
  if (*image->magick_filename != '\0')
    if (LocaleCompare(image->magick_filename,image->filename) != 0)
      {
        char
          filename[MagickPathExtent];

        GetPathComponent(image->magick_filename,TailPath,filename);
        (void) FormatLocaleFile(file,"  Base filename: %s\n",filename);
      }
}

static void PrintImageFormat(FILE *file,const Image *image,
  ExceptionInfo *exception)
{
  const MagickInfo
    *magick_info;

  magick_info=GetMagickInfo(image->magick,exception);
  if ((magick_info == (const MagickInfo *) NULL) ||
      (GetMagickDescription(magick_info) == (const char *) NULL))
    (void) FormatLocaleFile(file,"  Format: %s\n",image->magick);
  else
    {
      (void) FormatLocaleFile(file,"  Format: %s (%s)\n",image->magick,
        GetMagickDescription(magick_info));
      if (GetMagickMimeType(magick_info) != (const char *) NULL)
        (void) FormatLocaleFile(file,"  Mime type: %s\n",GetMagickMimeType(
          magick_info));
    }
}

static void PrintImageBaseGeometryAndResolution(FILE *file,
  const Image *image)
{
  if ((image->magick_columns != 0) || (image->magick_rows != 0))
    if ((image->magick_columns != image->columns) ||
        (image->magick_rows != image->rows))
      (void) FormatLocaleFile(file,"  Base geometry: %.17gx%.17g\n",(double)
        image->magick_columns,(double) image->magick_rows);
  if ((image->resolution.x != 0.0) && (image->resolution.y != 0.0))
    {
      (void) FormatLocaleFile(file,"  Resolution: %gx%g\n",image->resolution.x,
        image->resolution.y);
      (void) FormatLocaleFile(file,"  Print size: %gx%g\n",(double)
        image->columns/image->resolution.x,(double) image->rows/
        image->resolution.y);
    }
}

static void PrintImageType(FILE *file,const Image *image,
  ExceptionInfo *exception)
{
  ImageType
    type;

  type=IdentifyImageType(image,exception);
  (void) FormatLocaleFile(file,"  Type: %s\n",CommandOptionToMnemonic(
    MagickTypeOptions,(ssize_t) type));
  if (image->type != type)
    (void) FormatLocaleFile(file,"  Base type: %s\n",CommandOptionToMnemonic(
      MagickTypeOptions,(ssize_t) image->type));
}

static void PrintImageDepth(FILE *file,const Image *image,
  const size_t depth)
{
  if (depth != 0)
    {
      if (image->depth == depth)
        (void) FormatLocaleFile(file,"  Depth: %.17g-bit\n",(double)
          image->depth);
      else
        (void) FormatLocaleFile(file,"  Depth: %.17g/%.17g-bit\n",(double)
          image->depth,(double) depth);
    }
}

static void PrintAuxiliaryChannelStatistics(const Image *image,
  ChannelStatisticsReport report)
{
  ssize_t
    i;

  if (image->alpha_trait != UndefinedPixelTrait)
    (void) PrintChannelStatistics(&report,AlphaPixelChannel,"Alpha");
  if ((image->channels & ReadMaskChannel) != 0)
    (void) PrintChannelStatistics(&report,ReadMaskPixelChannel,"Read mask");
  if ((image->channels & WriteMaskChannel) != 0)
    (void) PrintChannelStatistics(&report,WriteMaskPixelChannel,
      "Write mask");
  if ((image->channels & CompositeMaskChannel) != 0)
    (void) PrintChannelStatistics(&report,WriteMaskPixelChannel,
      "Composite mask");
  if (image->number_meta_channels != 0)
    for (i=0; i < (ssize_t) image->number_meta_channels; i++)
    {
      char
        label[MagickPathExtent];

      PixelChannel
        channel = (PixelChannel) (MetaPixelChannels+i);

      (void) FormatLocaleString(label,MagickPathExtent,
        "Meta channel[%.17g]",(double) i);
      (void) PrintChannelStatistics(&report,channel,label);
    }
}

#endif
