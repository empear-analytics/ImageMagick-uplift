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

  MagickCore private image pixel import methods.
*/
#ifndef MAGICKCORE_PIXEL_IMPORT_PRIVATE_H
#define MAGICKCORE_PIXEL_IMPORT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

typedef struct _ImportMapInfo
{
  char
    key;

  QuantumType
    quantum;

  MagickBooleanType
    alpha;

  ColorspaceType
    colorspace;
} ImportMapInfo;

static const ImportMapInfo *GetImportMapInfo(const char key)
{
  static const ImportMapInfo
    map_info[] =
    {
      { 'A', AlphaQuantum, MagickTrue, UndefinedColorspace },
      { 'a', AlphaQuantum, MagickTrue, UndefinedColorspace },
      { 'B', BlueQuantum, MagickFalse, UndefinedColorspace },
      { 'b', BlueQuantum, MagickFalse, UndefinedColorspace },
      { 'C', CyanQuantum, MagickFalse, CMYKColorspace },
      { 'c', CyanQuantum, MagickFalse, CMYKColorspace },
      { 'G', GreenQuantum, MagickFalse, UndefinedColorspace },
      { 'g', GreenQuantum, MagickFalse, UndefinedColorspace },
      { 'I', IndexQuantum, MagickFalse, GRAYColorspace },
      { 'i', IndexQuantum, MagickFalse, GRAYColorspace },
      { 'K', BlackQuantum, MagickFalse, CMYKColorspace },
      { 'k', BlackQuantum, MagickFalse, CMYKColorspace },
      { 'M', MagentaQuantum, MagickFalse, CMYKColorspace },
      { 'm', MagentaQuantum, MagickFalse, CMYKColorspace },
      { 'O', OpacityQuantum, MagickTrue, UndefinedColorspace },
      { 'o', OpacityQuantum, MagickTrue, UndefinedColorspace },
      { 'P', UndefinedQuantum, MagickFalse, UndefinedColorspace },
      { 'p', UndefinedQuantum, MagickFalse, UndefinedColorspace },
      { 'R', RedQuantum, MagickFalse, UndefinedColorspace },
      { 'r', RedQuantum, MagickFalse, UndefinedColorspace },
      { 'Y', YellowQuantum, MagickFalse, CMYKColorspace },
      { 'y', YellowQuantum, MagickFalse, CMYKColorspace }
    };

  ssize_t
    i;

  for (i=0; i < (ssize_t) (sizeof(map_info)/sizeof(*map_info)); i++)
    if (map_info[i].key == key)
      return(map_info+i);
  return((const ImportMapInfo *) NULL);
}

typedef struct _ImportTypeRequest
{
  Image
    *image;

  RectangleInfo
    roi;

  ImportPixelBuffer
    buffer;

  StorageType
    type;

  ExceptionInfo
    *exception;
} ImportTypeRequest;

static void ImportPixelsOfType(const ImportTypeRequest *request,
  MagickBooleanType *status)
{
  Image
    *image = request->image;

  const RectangleInfo
    roi = request->roi;

  const ImportPixelBuffer
    buffer = request->buffer;

  const StorageType
    type = request->type;

  ExceptionInfo
    *exception = request->exception;

  switch (type)
  {
    case DoublePixel:
    {
      (*status)=ImportDoublePixel(image,&roi,&buffer,exception);
      break;
    }
    case FloatPixel:
    {
      (*status)=ImportFloatPixel(image,&roi,&buffer,exception);
      break;
    }
    case LongPixel:
    {
      (*status)=ImportLongPixel(image,&roi,&buffer,exception);
      break;
    }
    case LongLongPixel:
    {
      (*status)=ImportLongLongPixel(image,&roi,&buffer,exception);
      break;
    }
    case QuantumPixel:
    {
      (*status)=ImportQuantumPixel(image,&roi,&buffer,exception);
      break;
    }
    case ShortPixel:
    {
      (*status)=ImportShortPixel(image,&roi,&buffer,exception);
      break;
    }
    default:
    {
      (void) ThrowMagickException(exception,GetMagickModule(),OptionError,
        "UnrecognizedStorageType","`%d'",type);
      (*status)=MagickFalse;
    }
  }
}

typedef struct _ImportMapParse
{
  Image
    *image;

  const char
    *map;

  size_t
    length;

  QuantumType
    *quantum_map;

  ExceptionInfo
    *exception;
} ImportMapParse;

static MagickBooleanType ImportMapQuantums(const ImportMapParse *parse)
{
  Image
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
    const ImportMapInfo
      *map_info;

    map_info=GetImportMapInfo(map[i]);
    if (map_info == (const ImportMapInfo *) NULL)
      {
        quantum_map=(QuantumType *) RelinquishMagickMemory(quantum_map);
        (void) ThrowMagickException(exception,GetMagickModule(),OptionError,
          "UnrecognizedPixelMap","`%s'",map);
        return(MagickFalse);
      }
    quantum_map[i]=map_info->quantum;
    if (map_info->alpha != MagickFalse)
      image->alpha_trait=BlendPixelTrait;
    if (map_info->colorspace != UndefinedColorspace)
      (void) SetImageColorspace(image,map_info->colorspace,exception);
  }
  return(MagickTrue);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
