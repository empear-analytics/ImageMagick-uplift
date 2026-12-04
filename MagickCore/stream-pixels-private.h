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

  MagickCore private methods of stream.c: StreamImagePixels, with the
  per-storage-type row-method tables and the map and storage tables it
  uses; included by that file only.
*/
#ifndef MAGICKCORE_STREAM_PIXELS_PRIVATE_H
#define MAGICKCORE_STREAM_PIXELS_PRIVATE_H

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   S t r e a m I m a g e P i x e l s                                         %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  StreamImagePixels() extracts pixel data from an image and returns it in the
%  stream_info->pixels structure in the format as defined by
%  stream_info->quantum_info->map and stream_info->quantum_info->storage_type.
%
%  The format of the StreamImagePixels method is:
%
%      MagickBooleanType StreamImagePixels(const StreamInfo *stream_info,
%        const Image *image,ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o stream_info: the stream info.
%
%    o image: the image.
%
%    o exception: return any errors or warnings in this structure.
%
*/
static const char
  *const StreamPixelMaps[] =
  {
    "BGR",
    "BGRA",
    "BGRP",
    "I",
    "RGB",
    "RGBA",
    "RGBP"
  };

static StreamRowMethod GetStreamRowMethod(const char *map,
  const StreamRowMethod *methods)
{
  size_t
    i;

  for (i=0; i < (sizeof(StreamPixelMaps)/sizeof(*StreamPixelMaps)); i++)
    if (LocaleCompare(map,StreamPixelMaps[i]) == 0)
      break;
  return(methods[i]);
}

static const StreamRowMethod
  StreamCharMethods[] =
  {
    StreamCharBGRPixels,
    StreamCharBGRAPixels,
    StreamCharBGRPPixels,
    StreamCharIPixels,
    StreamCharRGBPixels,
    StreamCharRGBAPixels,
    StreamCharRGBPPixels,
    StreamCharMapPixels
  };

static const StreamRowMethod
  StreamDoubleMethods[] =
  {
    StreamDoubleBGRPixels,
    StreamDoubleBGRAPixels,
    StreamDoubleBGRPPixels,
    StreamDoubleIPixels,
    StreamDoubleRGBPixels,
    StreamDoubleRGBAPixels,
    StreamDoubleRGBPPixels,
    StreamDoubleMapPixels
  };

static const StreamRowMethod
  StreamFloatMethods[] =
  {
    StreamFloatBGRPixels,
    StreamFloatBGRAPixels,
    StreamFloatBGRPPixels,
    StreamFloatIPixels,
    StreamFloatRGBPixels,
    StreamFloatRGBAPixels,
    StreamFloatRGBPPixels,
    StreamFloatMapPixels
  };

static const StreamRowMethod
  StreamLongMethods[] =
  {
    StreamLongBGRPixels,
    StreamLongBGRAPixels,
    StreamLongBGRPPixels,
    StreamLongIPixels,
    StreamLongRGBPixels,
    StreamLongRGBAPixels,
    StreamLongRGBPPixels,
    StreamLongMapPixels
  };

static const StreamRowMethod
  StreamLongLongMethods[] =
  {
    StreamLongLongBGRPixels,
    StreamLongLongBGRAPixels,
    StreamLongLongBGRPPixels,
    StreamLongLongIPixels,
    StreamLongLongRGBPixels,
    StreamLongLongRGBAPixels,
    StreamLongLongRGBPPixels,
    StreamLongLongMapPixels
  };

static const StreamRowMethod
  StreamQuantumMethods[] =
  {
    StreamQuantumBGRPixels,
    StreamQuantumBGRAPixels,
    StreamQuantumBGRPPixels,
    StreamQuantumIPixels,
    StreamQuantumRGBPixels,
    StreamQuantumRGBAPixels,
    StreamQuantumRGBPPixels,
    StreamQuantumMapPixels
  };

static const StreamRowMethod
  StreamShortMethods[] =
  {
    StreamShortBGRPixels,
    StreamShortBGRAPixels,
    StreamShortBGRPPixels,
    StreamShortIPixels,
    StreamShortRGBPixels,
    StreamShortRGBAPixels,
    StreamShortRGBPPixels,
    StreamShortMapPixels
  };

typedef struct _StreamMapInfo
{
  char
    key;

  QuantumType
    quantum;

  MagickBooleanType
    separation;
} StreamMapInfo;

static const StreamMapInfo *GetStreamMapInfo(const char key)
{
  static const StreamMapInfo
    map_info[] =
    {
      { 'A', AlphaQuantum, MagickFalse },
      { 'a', AlphaQuantum, MagickFalse },
      { 'B', BlueQuantum, MagickFalse },
      { 'b', BlueQuantum, MagickFalse },
      { 'C', CyanQuantum, MagickTrue },
      { 'c', CyanQuantum, MagickTrue },
      { 'G', GreenQuantum, MagickFalse },
      { 'g', GreenQuantum, MagickFalse },
      { 'I', IndexQuantum, MagickFalse },
      { 'i', IndexQuantum, MagickFalse },
      { 'K', BlackQuantum, MagickTrue },
      { 'k', BlackQuantum, MagickTrue },
      { 'M', MagentaQuantum, MagickTrue },
      { 'm', MagentaQuantum, MagickTrue },
      { 'O', OpacityQuantum, MagickFalse },
      { 'o', OpacityQuantum, MagickFalse },
      { 'P', UndefinedQuantum, MagickFalse },
      { 'p', UndefinedQuantum, MagickFalse },
      { 'R', RedQuantum, MagickFalse },
      { 'r', RedQuantum, MagickFalse },
      { 'Y', YellowQuantum, MagickTrue },
      { 'y', YellowQuantum, MagickTrue }
    };

  ssize_t
    i;

  for (i=0; i < (ssize_t) (sizeof(map_info)/sizeof(*map_info)); i++)
    if (map_info[i].key == key)
      return(map_info+i);
  return((const StreamMapInfo *) NULL);
}

typedef struct _StreamStorageMethod
{
  StorageType
    storage_type;

  const StreamRowMethod
    *methods;
} StreamStorageMethod;

static const StreamStorageMethod
  StreamStorageMethods[] =
  {
    { CharPixel, StreamCharMethods },
    { DoublePixel, StreamDoubleMethods },
    { FloatPixel, StreamFloatMethods },
    { LongPixel, StreamLongMethods },
    { LongLongPixel, StreamLongLongMethods },
    { QuantumPixel, StreamQuantumMethods },
    { ShortPixel, StreamShortMethods }
  };

static const StreamStorageMethod *GetStreamStorageMethod(
  const StorageType storage_type)
{
  ssize_t
    i;

  for (i=0; i < (ssize_t) (sizeof(StreamStorageMethods)/
       sizeof(*StreamStorageMethods)); i++)
    if (StreamStorageMethods[i].storage_type == storage_type)
      return(StreamStorageMethods+i);
  return((const StreamStorageMethod *) NULL);
}

static inline MagickBooleanType IsStreamMapChannelAvailable(
  const StreamMapInfo *map_info,const Image *image)
{
  return(((map_info->separation == MagickFalse) ||
    (image->colorspace == CMYKColorspace)) ? MagickTrue : MagickFalse);
}

static MagickBooleanType StreamImagePixels(const StreamInfo *stream_info,
  const Image *image,ExceptionInfo *exception)
{
  const StreamMapInfo
    *map_info;

  const StreamStorageMethod
    *storage_method;

  QuantumType
    *quantum_map;

  ssize_t
    i;

  size_t
    length;

  StreamRowInfo
    row;

  assert(stream_info != (StreamInfo *) NULL);
  assert(stream_info->signature == MagickCoreSignature);
  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  if (IsEventLogging() != MagickFalse)
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"%s",image->filename);
  length=strlen(stream_info->map);
  quantum_map=(QuantumType *) AcquireQuantumMemory(length,sizeof(*quantum_map));
  if (quantum_map == (QuantumType *) NULL)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),
        ResourceLimitError,"MemoryAllocationFailed","`%s'",image->filename);
      return(MagickFalse);
    }
  (void) memset(quantum_map,0,length*sizeof(*quantum_map));
  for (i=0; i < (ssize_t) length; i++)
  {
    map_info=GetStreamMapInfo(stream_info->map[i]);
    if (map_info == (const StreamMapInfo *) NULL)
      {
        quantum_map=(QuantumType *) RelinquishMagickMemory(quantum_map);
        (void) ThrowMagickException(exception,GetMagickModule(),OptionError,
          "UnrecognizedPixelMap","`%s'",stream_info->map);
        return(MagickFalse);
      }
    quantum_map[i]=map_info->quantum;
    if (IsStreamMapChannelAvailable(map_info,image) != MagickFalse)
      continue;
    quantum_map=(QuantumType *) RelinquishMagickMemory(quantum_map);
    (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
      "ColorSeparatedImageRequired","`%s'",stream_info->map);
    return(MagickFalse);
  }
  storage_method=GetStreamStorageMethod(stream_info->storage_type);
  if (storage_method != (const StreamStorageMethod *) NULL)
    {
      row.image=image;
      row.quantum_info=stream_info->quantum_info;
      row.quantum_map=quantum_map;
      row.length=length;
      StreamPixelQueue(&row,GetStreamRowMethod(stream_info->map,
        storage_method->methods),stream_info->pixels);
    }
  else
    {
      quantum_map=(QuantumType *) RelinquishMagickMemory(quantum_map);
      (void) ThrowMagickException(exception,GetMagickModule(),OptionError,
        "UnrecognizedPixelMap","`%s'",stream_info->map);
    }
  quantum_map=(QuantumType *) RelinquishMagickMemory(quantum_map);
  return(MagickTrue);
}

#endif
