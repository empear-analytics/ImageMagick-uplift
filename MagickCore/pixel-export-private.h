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

  MagickCore private image pixel export methods.
*/
#ifndef MAGICKCORE_PIXEL_EXPORT_PRIVATE_H
#define MAGICKCORE_PIXEL_EXPORT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

typedef struct _ExportMapInfo
{
  char
    key;

  QuantumType
    quantum;

  MagickBooleanType
    separation;
} ExportMapInfo;

static const ExportMapInfo *GetExportMapInfo(const char key)
{
  static const ExportMapInfo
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
  return((const ExportMapInfo *) NULL);
}

typedef struct _ExportTypeRequest
{
  const Image
    *image;

  RectangleInfo
    roi;

  ExportPixelBuffer
    buffer;

  StorageType
    type;

  const char
    *map;

  ExceptionInfo
    *exception;
} ExportTypeRequest;

static void ExportPixelsOfType(const ExportTypeRequest *request,
  MagickBooleanType *status)
{
  const Image
    *image = request->image;

  const RectangleInfo
    roi = request->roi;

  const ExportPixelBuffer
    buffer = request->buffer;

  const StorageType
    type = request->type;

  const char
    *map = request->map;

  ExceptionInfo
    *exception = request->exception;

  switch (type)
  {
    case DoublePixel:
    {
      (*status)=ExportDoublePixel(image,&roi,&buffer,exception);
      break;
    }
    case FloatPixel:
    {
      (*status)=ExportFloatPixel(image,&roi,&buffer,exception);
      break;
    }
    case LongPixel:
    {
      (*status)=ExportLongPixel(image,&roi,&buffer,exception);
      break;
    }
    case LongLongPixel:
    {
      (*status)=ExportLongLongPixel(image,&roi,&buffer,exception);
      break;
    }
    case QuantumPixel:
    {
      (*status)=ExportQuantumPixel(image,&roi,&buffer,exception);
      break;
    }
    case ShortPixel:
    {
      (*status)=ExportShortPixel(image,&roi,&buffer,exception);
      break;
    }
    default:
    {
      (void) ThrowMagickException(exception,GetMagickModule(),OptionError,
        "UnrecognizedPixelMap","`%s'",map);
      (*status)=MagickFalse;
    }
  }
}

typedef struct _ExportMapParse
{
  const Image
    *image;

  const char
    *map;

  size_t
    length;

  QuantumType
    *quantum_map;

  ExceptionInfo
    *exception;
} ExportMapParse;

static MagickBooleanType ExportMapQuantums(const ExportMapParse *parse)
{
  const Image
    *image = parse->image;

  const char
    *map = parse->map;

  const size_t
    length = parse->length;

  QuantumType
    *quantum_map = parse->quantum_map;

  ExceptionInfo
    *exception = parse->exception;

  ssize_t
    i;

  for (i=0; i < (ssize_t) length; i++)
  {
    const ExportMapInfo
      *map_info;

    map_info=GetExportMapInfo(map[i]);
    if (map_info == (const ExportMapInfo *) NULL)
      {
        quantum_map=(QuantumType *) RelinquishMagickMemory(quantum_map);
        (void) ThrowMagickException(exception,GetMagickModule(),OptionError,
          "UnrecognizedPixelMap","`%s'",map);
        return(MagickFalse);
      }
    quantum_map[i]=map_info->quantum;
    if ((map_info->separation == MagickFalse) ||
        (image->colorspace == CMYKColorspace))
      continue;
    quantum_map=(QuantumType *) RelinquishMagickMemory(quantum_map);
    (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
      "ColorSeparatedImageRequired","`%s'",map);
    return(MagickFalse);
  }
  return(MagickTrue);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
