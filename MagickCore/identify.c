/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%           IIIII  DDDD   EEEEE  N   N  TTTTT  IIIII  FFFFF  Y   Y            %
%             I    D   D  E      NN  N    T      I    F       Y Y             %
%             I    D   D  EEE    N N N    T      I    FFF      Y              %
%             I    D   D  E      N  NN    T      I    F        Y              %
%           IIIII  DDDD   EEEEE  N   N    T    IIIII  F        Y              %
%                                                                             %
%                                                                             %
%               Identify an Image Format and Characteristics.                 %
%                                                                             %
%                           Software Design                                   %
%                                Cristy                                       %
%                            September 1994                                   %
%                                                                             %
%                                                                             %
%  Copyright @ 1999 ImageMagick Studio LLC, a non-profit organization         %
%  dedicated to making software imaging solutions freely available.           %
%                                                                             %
%  You may not use this file except in compliance with the License.  You may  %
%  obtain a copy of the License at                                            %
%                                                                             %
%    https://imagemagick.org/license/                                         %
%                                                                             %
%  Unless required by applicable law or agreed to in writing, software        %
%  distributed under the License is distributed on an "AS IS" BASIS,          %
%  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.   %
%  See the License for the specific language governing permissions and        %
%  limitations under the License.                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  Identify describes the format and characteristics of one or more image
%  files.  It will also report if an image is incomplete or corrupt.
%
%
*/

/*
  Include declarations.
*/
#include "MagickCore/studio.h"
#include "MagickCore/annotate.h"
#include "MagickCore/artifact.h"
#include "MagickCore/attribute.h"
#include "MagickCore/blob.h"
#include "MagickCore/blob-private.h"
#include "MagickCore/cache.h"
#include "MagickCore/client.h"
#include "MagickCore/coder.h"
#include "MagickCore/color.h"
#include "MagickCore/configure.h"
#include "MagickCore/constitute.h"
#include "MagickCore/constitute-private.h"
#include "MagickCore/decorate.h"
#include "MagickCore/delegate.h"
#include "MagickCore/draw.h"
#include "MagickCore/effect.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/feature.h"
#include "MagickCore/gem.h"
#include "MagickCore/geometry.h"
#include "MagickCore/histogram.h"
#include "MagickCore/identify.h"
#include "MagickCore/image.h"
#include "MagickCore/image-private.h"
#include "MagickCore/list.h"
#include "MagickCore/locale_.h"
#include "MagickCore/log.h"
#include "MagickCore/magic.h"
#include "MagickCore/magick.h"
#include "MagickCore/memory_.h"
#include "MagickCore/module.h"
#include "MagickCore/monitor.h"
#include "MagickCore/montage.h"
#include "MagickCore/option.h"
#include "MagickCore/pixel-accessor.h"
#include "MagickCore/pixel-private.h"
#include "MagickCore/prepress.h"
#include "MagickCore/profile.h"
#include "MagickCore/property.h"
#include "MagickCore/quantize.h"
#include "MagickCore/quantum.h"
#include "MagickCore/random_.h"
#include "MagickCore/registry.h"
#include "MagickCore/resize.h"
#include "MagickCore/resource_.h"
#include "MagickCore/signature.h"
#include "MagickCore/statistic.h"
#include "MagickCore/string_.h"
#include "MagickCore/string-private.h"
#include "MagickCore/timer.h"
#include "MagickCore/timer-private.h"
#include "MagickCore/token.h"
#include "MagickCore/utility.h"
#include "MagickCore/utility-private.h"
#include "MagickCore/version.h"
#include "MagickCore/identify-channel-private.h"
#include "MagickCore/identify-print-private.h"

static double GetStatisticsScale(const Image *image)
{
  double
    scale;

  scale=1.0;
  if (image->depth <= MAGICKCORE_QUANTUM_DEPTH)
    scale=(double) (QuantumRange/((size_t) QuantumRange >> ((size_t)
      MAGICKCORE_QUANTUM_DEPTH-image->depth)));
  return(scale);
}

static void PrintOverallStatistics(FILE *file,
  const ColorspaceType colorspace,ChannelStatisticsReport report)
{
  if ((colorspace != LinearGRAYColorspace) &&
      (colorspace != GRAYColorspace))
    {
      (void) FormatLocaleFile(file,"  Image statistics:\n");
      (void) PrintChannelStatistics(&report,CompositePixelChannel,
        "Overall");
    }
}

static void PrintImageChannelStatistics(FILE *file,const Image *image,
  const ColorspaceType colorspace,ChannelStatistics *channel_statistics)
{
  double
    scale;

  ChannelStatisticsReport report;

  /*
    Detail channel depth and extrema.
  */
  PrintChannelDepths(file,image,colorspace,channel_statistics);
  scale=GetStatisticsScale(image);
  report.file=file;
  report.scale=1.0/scale;
  report.channel_statistics=channel_statistics;

  (void) FormatLocaleFile(file,"  Channel statistics:\n");
  (void) FormatLocaleFile(file,"    Pixels: %.17g\n",(double)
    image->columns*image->rows);
  switch (colorspace)
  {
    case RGBColorspace:
    case sRGBColorspace:
    {
      if ((GetPixelRedTraits(image) & UpdatePixelTrait) != 0)
        (void) PrintChannelStatistics(&report,RedPixelChannel,"Red");
      if ((GetPixelGreenTraits(image) & UpdatePixelTrait) != 0)
        (void) PrintChannelStatistics(&report,GreenPixelChannel,"Green");
      if ((GetPixelBlueTraits(image) & UpdatePixelTrait) != 0)
        (void) PrintChannelStatistics(&report,BluePixelChannel,"Blue");
      break;
    }
    default:
    {
      PrintCMYKOrOtherStatistics(image,colorspace,report);
      break;
    }
  }
  PrintAuxiliaryChannelStatistics(image,report);
  PrintOverallStatistics(file,colorspace,report);
  channel_statistics=(ChannelStatistics *) RelinquishMagickMemory(
    channel_statistics);
}

static void PrintCMYKFeatures(FILE *file,const Image *image,
  const ChannelFeatures *channel_features)
{
  if ((GetPixelCyanTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelFeatures(file,CyanPixelChannel,"Cyan",
      channel_features);
  if ((GetPixelMagentaTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelFeatures(file,MagentaPixelChannel,"Magenta",
      channel_features);
  if ((GetPixelYellowTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelFeatures(file,YellowPixelChannel,"Yellow",
      channel_features);
  if ((GetPixelBlackTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelFeatures(file,BlackPixelChannel,"Black",
      channel_features);
}

static void PrintRGBFeatures(FILE *file,const Image *image,
  const ChannelFeatures *channel_features)
{
  if ((GetPixelRedTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelFeatures(file,RedPixelChannel,"Red",
      channel_features);
  if ((GetPixelGreenTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelFeatures(file,GreenPixelChannel,"Green",
      channel_features);
  if ((GetPixelBlueTraits(image) & UpdatePixelTrait) != 0)
    (void) PrintChannelFeatures(file,BluePixelChannel,"Blue",
      channel_features);
}

static void PrintImageChannelFeatures(FILE *file,const Image *image,
  const ColorspaceType colorspace,ChannelFeatures *channel_features)
{
  (void) FormatLocaleFile(file,"  Channel features (horizontal, vertical, "
    "left and right diagonals, average):\n");
  switch (colorspace)
  {
    case RGBColorspace:
    case sRGBColorspace:
    {
      PrintRGBFeatures(file,image,channel_features);
      break;
    }
    case CMYKColorspace:
    {
      PrintCMYKFeatures(file,image,channel_features);
      break;
    }
    default:
    {
      PrintGrayOrChannelsFeatures(file,image,colorspace,channel_features);
      break;
    }
  }
  if (image->alpha_trait != UndefinedPixelTrait)
    (void) PrintChannelFeatures(file,AlphaPixelChannel,"Alpha",
      channel_features);
  channel_features=(ChannelFeatures *) RelinquishMagickMemory(
    channel_features);
}

static void PrintImagePixelSummary(FILE *file,Image *image,
  const ColorspaceType colorspace,ExceptionInfo *exception)
{
  ssize_t
    x;

  if (colorspace == CMYKColorspace)
    (void) FormatLocaleFile(file,"  Total ink density: %.*g%%\n",
      GetMagickPrecision(),100.0*GetImageTotalInkDensity(image,exception)/
      (double) QuantumRange);
  x=0;
  if (image->alpha_trait != UndefinedPixelTrait)
    PrintTransparentPixel(file,image,&x,exception);
  PrintImageHistogram(file,image,exception);
}

static void PrintImageErrorAndRendering(FILE *file,const Image *image)
{
  if (image->error.mean_error_per_pixel != 0.0)
    (void) FormatLocaleFile(file,"  Mean error per pixel: %g\n",
      image->error.mean_error_per_pixel);
  if (image->error.normalized_mean_error != 0.0)
    (void) FormatLocaleFile(file,"  Normalized mean error: %g\n",
      image->error.normalized_mean_error);
  if (image->error.normalized_maximum_error != 0.0)
    (void) FormatLocaleFile(file,"  Normalized maximum error: %g\n",
      image->error.normalized_maximum_error);
  (void) FormatLocaleFile(file,"  Rendering intent: %s\n",
    CommandOptionToMnemonic(MagickIntentOptions,(ssize_t)
    image->rendering_intent));
  if (image->gamma != 0.0)
    (void) FormatLocaleFile(file,"  Gamma: %g\n",image->gamma);
  if (HasChromaticity(image) != MagickFalse)
    PrintImageChromaticity(file,image);
  if ((image->extract_info.width*image->extract_info.height) != 0)
    (void) FormatLocaleFile(file,"  Tile geometry: %.17gx%.17g%+.20g%+.20g\n",
      (double) image->extract_info.width,(double) image->extract_info.height,
      (double) image->extract_info.x,(double) image->extract_info.y);
}

static void PrintImageColors(FILE *file,const Image *image,
  ExceptionInfo *exception)
{
  char
    color[MagickPathExtent];

  (void) QueryColorname(image,&image->matte_color,SVGCompliance,color,
    exception);
  (void) FormatLocaleFile(file,"  Matte color: %s\n",color);
  (void) QueryColorname(image,&image->background_color,SVGCompliance,color,
    exception);
  (void) FormatLocaleFile(file,"  Background color: %s\n",color);
  (void) QueryColorname(image,&image->border_color,SVGCompliance,color,
    exception);
  (void) FormatLocaleFile(file,"  Border color: %s\n",color);
  (void) QueryColorname(image,&image->transparent_color,SVGCompliance,color,
    exception);
  (void) FormatLocaleFile(file,"  Transparent color: %s\n",color);
}

static void PrintImageLayout(FILE *file,const Image *image)
{
  (void) FormatLocaleFile(file,"  Interlace: %s\n",CommandOptionToMnemonic(
    MagickInterlaceOptions,(ssize_t) image->interlace));
  (void) FormatLocaleFile(file,"  Intensity: %s\n",CommandOptionToMnemonic(
    MagickPixelIntensityOptions,(ssize_t) image->intensity));
  (void) FormatLocaleFile(file,"  Compose: %s\n",CommandOptionToMnemonic(
    MagickComposeOptions,(ssize_t) image->compose));
  if (HasPageGeometry(image) != MagickFalse)
    (void) FormatLocaleFile(file,"  Page geometry: %.17gx%.17g%+.20g%+.20g\n",
      (double) image->page.width,(double) image->page.height,(double)
      image->page.x,(double) image->page.y);
  if ((image->page.x != 0) || (image->page.y != 0))
    (void) FormatLocaleFile(file,"  Origin geometry: %+.20g%+.20g\n",(double)
      image->page.x,(double) image->page.y);
  (void) FormatLocaleFile(file,"  Dispose: %s\n",CommandOptionToMnemonic(
    MagickDisposeOptions,(ssize_t) image->dispose));
}

static void PrintImageAnimation(FILE *file,const Image *image)
{
  if (image->delay != 0)
    (void) FormatLocaleFile(file,"  Delay: %.17gx%.17g\n",(double) image->delay,
      (double) image->ticks_per_second);
  if (image->iterations != 1)
    (void) FormatLocaleFile(file,"  Iterations: %.17g\n",(double)
      image->iterations);
  if (image->duration != 0)
    (void) FormatLocaleFile(file,"  Duration: %.17g\n",(double)
      image->duration);
  if ((image->next != (Image *) NULL) || (image->previous != (Image *) NULL))
    (void) FormatLocaleFile(file,"  Scene: %.17g of %.17g\n",(double)
      image->scene,(double) GetImageListLength(image));
  else
    if (image->scene != 0)
      (void) FormatLocaleFile(file,"  Scene: %.17g\n",(double) image->scene);
}

static void PrintImageStorageDetails(FILE *file,Image *image,
  ExceptionInfo *exception)
{
  const char
    *artifact;

  (void) FormatLocaleFile(file,"  Compression: %s\n",CommandOptionToMnemonic(
    MagickCompressOptions,(ssize_t) image->compression));
  if (image->quality != UndefinedCompressionQuality)
    (void) FormatLocaleFile(file,"  Quality: %.17g\n",(double) image->quality);
  (void) FormatLocaleFile(file,"  Orientation: %s\n",CommandOptionToMnemonic(
    MagickOrientationOptions,(ssize_t) image->orientation));
  if (image->montage != (char *) NULL)
    (void) FormatLocaleFile(file,"  Montage: %s\n",image->montage);
  if (image->directory != (char *) NULL)
    PrintImageDirectory(file,image,exception);
  PrintImageClippingPath(file,image,exception);
  artifact=GetImageArtifact(image,"identify:convex-hull");
  if (IsStringTrue(artifact) != MagickFalse)
    PrintConvexHullAndBoundingBox(file,image,exception);
}

static void PrintImageSizes(FILE *file,const Image *image)
{
  char
    buffer[MagickPathExtent];

  (void) FormatLocaleFile(file,"  Tainted: %s\n",CommandOptionToMnemonic(
    MagickBooleanOptions,(ssize_t) image->taint));
  (void) FormatMagickSize(image->extent,MagickTrue,"B",MagickPathExtent,buffer);
  (void) FormatLocaleFile(file,"  Filesize: %s\n",buffer);
  (void) FormatMagickSize((MagickSizeType) image->columns*image->rows,
    MagickFalse,"P",MagickPathExtent,buffer);
  if (strlen(buffer) > 1)
    buffer[strlen(buffer)-1]='\0';
  (void) FormatLocaleFile(file,"  Number pixels: %s\n",buffer);
  (void) FormatLocaleString(buffer,MagickPathExtent,"%s",
    CommandOptionToMnemonic(MagickCacheOptions,(ssize_t)
    GetImagePixelCacheType(image)));
  (void) FormatLocaleFile(file,"  Pixel cache type: %s\n",buffer);
}

static void PrintImageTimes(FILE *file,const Image *image,
  const double elapsed_time,const double user_time)
{
  char
    buffer[MagickPathExtent];

  if (elapsed_time > MagickEpsilon)
    {
      (void) FormatMagickSize((MagickSizeType) ((double) image->columns*
        image->rows/elapsed_time+0.5),MagickFalse,"P",MagickPathExtent,buffer);
      (void) FormatLocaleFile(file,"  Pixels per second: %s\n",buffer);
    }
  PrintImageTimeToLive(file,image);
  (void) FormatLocaleFile(file,"  User time: %0.3fu\n",user_time);
  (void) FormatLocaleFile(file,"  Elapsed time: %lu:%02lu.%03lu\n",
    (unsigned long) (elapsed_time/60.0),(unsigned long) ceil(fmod(elapsed_time,
    60.0)),(unsigned long) (1000.0*(elapsed_time-floor(elapsed_time))));
  (void) FormatLocaleFile(file,"  Version: %s\n",GetMagickVersion((size_t *)
    NULL));
}

static void GetRequestedFeatures(const Image *image,
  ChannelFeatures **channel_features,ExceptionInfo *exception)
{
  const char
    *artifact;

  size_t
    distance;

  artifact=GetImageArtifact(image,"identify:features");
  if (artifact != (const char *) NULL)
    {
      distance=StringToUnsignedLong(artifact);
      *channel_features=GetImageFeatures(image,distance,exception);
    }
}

static void GetRequestedMoments(const Image *image,
  ChannelMoments **channel_moments,ChannelPerceptualHash **channel_phash,
  ExceptionInfo *exception)
{
  const char
    *artifact;

  artifact=GetImageArtifact(image,"identify:moments");
  if (artifact != (const char *) NULL)
    {
      *channel_moments=GetImageMoments(image,exception);
      *channel_phash=GetImagePerceptualHash(image,exception);
    }
}

static void PrintImagePermissions(FILE *file,const struct stat *properties)
{
  if (properties->st_mode != 0)
    {
      static const char *rwx[] =
        { "---", "--x", "-w-", "-wx", "r--", "r-x", "rw-", "rwx"};
      (void) FormatLocaleFile(file,"  Permissions: %s%s%s\n",
        rwx[(properties->st_mode >> 6) & 0x07],
        rwx[(properties->st_mode >> 3) & 0x07],
        rwx[(properties->st_mode >> 0) & 0x07]);
    }
}

static MagickBooleanType PrintImageLocations(Image *image,FILE *file,
  const char *locate,ExceptionInfo *exception)
{
  ChannelLocationsReport report;

  ChannelStatistics
    *channel_statistics;

  ColorspaceType
    colorspace;

  size_t
    locations;

  StatisticType
    statistic_type;

  colorspace=image->colorspace;
  /*
    Display minimum, maximum, or mean pixel locations.
  */
  statistic_type=(StatisticType) ParseCommandOption(MagickStatisticOptions,
    MagickFalse,locate);
  locations=GetLocationsLimit(image);
  channel_statistics=GetLocationStatistics(image,statistic_type,exception);
  if (channel_statistics == (ChannelStatistics *) NULL)
    return(MagickFalse);
  report.file=file;
  report.image=image;
  report.type=statistic_type;
  report.locations=locations;
  report.channel_statistics=channel_statistics;

  (void) FormatLocaleFile(file,"Channel %s locations:\n",locate);
  PrintColorspaceLocations(image,colorspace,report);
  if (image->alpha_trait != UndefinedPixelTrait)
    (void) PrintChannelLocations(&report,AlphaPixelChannel,"Alpha");
  channel_statistics=(ChannelStatistics *) RelinquishMagickMemory(
    channel_statistics);
  return(ferror(file) != 0 ? MagickFalse : MagickTrue);
}

static MagickBooleanType PrintImageSummary(Image *image,FILE *file,
  const double elapsed_time,const double user_time)
{
  ColorspaceType
    colorspace;

  colorspace=image->colorspace;
  /*
    Display summary info about the image.
  */
  PrintImageSummaryHeader(file,image);
  PrintImageSummaryAttributes(file,image,colorspace);
  (void) FormatLocaleFile(file,"%0.3fu %lu:%02lu.%03lu",user_time,
    (unsigned long) (elapsed_time/60.0),(unsigned long) floor(fmod(
    elapsed_time,60.0)),(unsigned long) (1000.0*(elapsed_time-
    floor(elapsed_time))));
  (void) FormatLocaleFile(file,"\n");
  (void) fflush(file);
  return(ferror(file) != 0 ? MagickFalse : MagickTrue);
}

static void PrintImageHeader(FILE *file,const Image *image,
  ExceptionInfo *exception)
{
  struct stat
    properties;

  (void) FormatLocaleFile(file,"Image:\n  Filename: %s\n",image->filename);
  PrintImageBaseFilename(file,image);
  properties=(*GetBlobProperties(image));
  PrintImagePermissions(file,&properties);
  PrintImageFormat(file,image,exception);
}

static void PrintImageClassToEndianness(FILE *file,Image *image,
  const ColorspaceType colorspace,ExceptionInfo *exception)
{
  (void) FormatLocaleFile(file,"  Class: %s\n",CommandOptionToMnemonic(
    MagickClassOptions,(ssize_t) image->storage_class));
  (void) FormatLocaleFile(file,"  Geometry: %.17gx%.17g%+.20g%+.20g\n",(double)
    image->columns,(double) image->rows,(double) image->tile_offset.x,(double)
    image->tile_offset.y);
  PrintImageBaseGeometryAndResolution(file,image);
  (void) FormatLocaleFile(file,"  Units: %s\n",CommandOptionToMnemonic(
    MagickResolutionOptions,(ssize_t) image->units));
  (void) FormatLocaleFile(file,"  Colorspace: %s\n",CommandOptionToMnemonic(
    MagickColorspaceOptions,(ssize_t) colorspace));
  PrintImageType(file,image,exception);
  (void) FormatLocaleFile(file,"  Endianness: %s\n",CommandOptionToMnemonic(
    MagickEndianOptions,(ssize_t) image->endian));
}

static void PrintImageDetails(FILE *file,Image *image,
  ExceptionInfo *exception)
{
  PrintImageColormapEntries(file,image,exception);
  PrintImageErrorAndRendering(file,image);
  PrintImageColors(file,image,exception);
  PrintImageLayout(file,image);
  PrintImageAnimation(file,image);
  PrintImageStorageDetails(file,image,exception);
  PrintImageProfiles(file,image);
  PrintImageProperties(file,image,exception);
  PrintImageArtifacts(file,image);
  PrintImageRegistry(file,exception);
}

typedef struct _ImageChannelReports
{
  ColorspaceType
    colorspace;

  ChannelStatistics
    *channel_statistics;

  ChannelMoments
    *channel_moments;

  ChannelPerceptualHash
    *channel_phash;

  ChannelFeatures
    *channel_features;

  MagickBooleanType
    ping;
} ImageChannelReports;

static void PrintImageChannelReports(FILE *file,Image *image,
  const ImageChannelReports *reports,ExceptionInfo *exception)
{
  const ColorspaceType
    colorspace = reports->colorspace;

  ChannelStatistics
    *const channel_statistics = reports->channel_statistics;

  ChannelMoments
    *channel_moments = reports->channel_moments;

  ChannelPerceptualHash
    *channel_phash = reports->channel_phash;

  ChannelFeatures
    *const channel_features = reports->channel_features;

  const MagickBooleanType
    ping = reports->ping;

  if (channel_statistics != (ChannelStatistics *) NULL)
    {
      PrintImageChannelStatistics(file,image,colorspace,channel_statistics);
    }
  if (channel_moments != (ChannelMoments *) NULL)
    {
      PrintChannelMomentsTable(file,image,colorspace,channel_moments);
      channel_moments=(ChannelMoments *) RelinquishMagickMemory(
        channel_moments);
    }
  if (channel_phash != (ChannelPerceptualHash *) NULL)
    {
      (void) PrintChannelPerceptualHash(image,file,channel_phash);
      channel_phash=(ChannelPerceptualHash *) RelinquishMagickMemory(
        channel_phash);
    }
  if (channel_features != (ChannelFeatures *) NULL)
    {
      PrintImageChannelFeatures(file,image,colorspace,channel_features);
    }
  if (ping == MagickFalse)
    {
      PrintImagePixelSummary(file,image,colorspace,exception);
    }
}

static FILE *OpenIdentifyImage(const Image *image,FILE *file)
{
  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  if (IsEventLogging() != MagickFalse)
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"%s",image->filename);
  if (file == (FILE *) NULL)
    file=stdout;
  return(file);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   I d e n t i f y I m a g e                                                 %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  IdentifyImage() identifies an image by printing its attributes to the file.
%  Attributes include the image width, height, size, and others.
%
%  The format of the IdentifyImage method is:
%
%      MagickBooleanType IdentifyImage(Image *image,FILE *file,
%        const MagickBooleanType verbose,ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o file: the file, typically stdout.
%
%    o verbose: A value other than zero prints more detailed information
%      about the image.
%
%    o exception: return any errors or warnings in this structure.
%
*/

MagickExport MagickBooleanType IdentifyImage(Image *image,FILE *file,
  const MagickBooleanType verbose,ExceptionInfo *exception)
{
  ImageChannelReports
    reports;

  ChannelFeatures
    *channel_features;

  ChannelMoments
    *channel_moments;

  ChannelPerceptualHash
    *channel_phash;

  ChannelStatistics
    *channel_statistics;

  ColorspaceType
    colorspace;

  const char
    *locate;

  const Quantum
    *p;

  double
    elapsed_time,
    user_time;

  MagickBooleanType
    ping;

  size_t
    depth;

  file=OpenIdentifyImage(image,file);
  colorspace=image->colorspace;
  locate=GetImageArtifact(image,"identify:locate");
  if (locate != (const char *) NULL)
    return(PrintImageLocations(image,file,locate,exception));
  elapsed_time=GetElapsedTime(&image->timer);
  user_time=GetUserTime(&image->timer);
  GetTimerInfo(&image->timer);
  if (verbose == MagickFalse)
    return(PrintImageSummary(image,file,elapsed_time,user_time));
  /*
    Display verbose info about the image.
  */
  p=GetVirtualPixels(image,0,0,1,1,exception);
  ping=p == (const Quantum *) NULL ? MagickTrue : MagickFalse;
  (void) SignatureImage(image,exception);
  channel_statistics=(ChannelStatistics *) NULL;
  channel_moments=(ChannelMoments *) NULL;
  channel_phash=(ChannelPerceptualHash *) NULL;
  channel_features=(ChannelFeatures *) NULL;
  depth=0;
  if (ping == MagickFalse)
    {
      depth=GetImageDepth(image,exception);
      channel_statistics=GetImageStatistics(image,exception);
      GetRequestedMoments(image,&channel_moments,&channel_phash,exception);
      GetRequestedFeatures(image,&channel_features,exception);
    }
  PrintImageHeader(file,image,exception);
  PrintImageClassToEndianness(file,image,colorspace,exception);
  PrintImageDepth(file,image,depth);
  (void) FormatLocaleFile(file,"  Channels: %g.%g\n",(double)
    image->number_channels,(double) image->number_meta_channels);
  reports.colorspace=colorspace;
  reports.channel_statistics=channel_statistics;
  reports.channel_moments=channel_moments;
  reports.channel_phash=channel_phash;
  reports.channel_features=channel_features;
  reports.ping=ping;
  PrintImageChannelReports(file,image,&reports,exception);
  PrintImageDetails(file,image,exception);
  PrintImageSizes(file,image);
  PrintImageTimes(file,image,elapsed_time,user_time);
  (void) fflush(file);
  return(ferror(file) != 0 ? MagickFalse : MagickTrue);
}
