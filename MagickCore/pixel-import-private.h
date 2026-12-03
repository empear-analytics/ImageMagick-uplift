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

static MagickBooleanType ImportMapQuantumGPR(const char *map,const ssize_t i,
  QuantumType *quantum_map,ExceptionInfo *exception)
{
  switch (map[i])
  {
    case 'g':
    case 'G':
    {
      quantum_map[i]=GreenQuantum;
      break;
    }
    case 'P':
    case 'p':
    {
      quantum_map[i]=UndefinedQuantum;
      break;
    }
    case 'R':
    case 'r':
    {
      quantum_map[i]=RedQuantum;
      break;
    }
    default:
    {
      quantum_map=(QuantumType *) RelinquishMagickMemory(quantum_map);
      (void) ThrowMagickException(exception,GetMagickModule(),OptionError,
        "UnrecognizedPixelMap","`%s'",map);
      return(MagickFalse);
    }
  }
  return(MagickTrue);
}

typedef struct _ImportMapRequest
{
  Image
    *image;

  const char
    *map;

  ssize_t
    i;

  ExceptionInfo
    *exception;
} ImportMapRequest;

static MagickBooleanType ImportMapQuantumAO(const ImportMapRequest *request,
  QuantumType *quantum_map)
{
  Image
    *image = request->image;

  const char
    *map = request->map;

  const ssize_t
    i = request->i;

  ExceptionInfo
    *exception = request->exception;

  switch (map[i])
  {
    case 'a':
    case 'A':
    {
      quantum_map[i]=AlphaQuantum;
      image->alpha_trait=BlendPixelTrait;
      break;
    }
    case 'O':
    case 'o':
    {
      quantum_map[i]=OpacityQuantum;
      image->alpha_trait=BlendPixelTrait;
      break;
    }
    default:
    {
      if (ImportMapQuantumGPR(map,i,quantum_map,exception) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
}

static MagickBooleanType ImportMapQuantumBI(const ImportMapRequest *request,
  QuantumType *quantum_map)
{
  Image
    *image = request->image;

  const char
    *map = request->map;

  const ssize_t
    i = request->i;

  ExceptionInfo
    *exception = request->exception;

  switch (map[i])
  {
    case 'B':
    case 'b':
    {
      quantum_map[i]=BlueQuantum;
      break;
    }
    case 'I':
    case 'i':
    {
      quantum_map[i]=IndexQuantum;
      (void) SetImageColorspace(image,GRAYColorspace,exception);
      break;
    }
    default:
    {
      if (ImportMapQuantumAO(request,quantum_map) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
}

static MagickBooleanType ImportMapQuantumCK(const ImportMapRequest *request,
  QuantumType *quantum_map)
{
  Image
    *image = request->image;

  const char
    *map = request->map;

  const ssize_t
    i = request->i;

  ExceptionInfo
    *exception = request->exception;

  switch (map[i])
  {
    case 'C':
    case 'c':
    {
      quantum_map[i]=CyanQuantum;
      (void) SetImageColorspace(image,CMYKColorspace,exception);
      break;
    }
    case 'K':
    case 'k':
    {
      quantum_map[i]=BlackQuantum;
      (void) SetImageColorspace(image,CMYKColorspace,exception);
      break;
    }
    default:
    {
      if (ImportMapQuantumBI(request,quantum_map) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
}

static MagickBooleanType ImportMapQuantumMY(const ImportMapRequest *request,
  QuantumType *quantum_map)
{
  Image
    *image = request->image;

  const char
    *map = request->map;

  const ssize_t
    i = request->i;

  ExceptionInfo
    *exception = request->exception;

  switch (map[i])
  {
    case 'm':
    case 'M':
    {
      quantum_map[i]=MagentaQuantum;
      (void) SetImageColorspace(image,CMYKColorspace,exception);
      break;
    }
    case 'Y':
    case 'y':
    {
      quantum_map[i]=YellowQuantum;
      (void) SetImageColorspace(image,CMYKColorspace,exception);
      break;
    }
    default:
    {
      if (ImportMapQuantumCK(request,quantum_map) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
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
    ImportMapRequest
      request;

    request.image=image;
    request.map=map;
    request.i=i;
    request.exception=exception;
    if (ImportMapQuantumMY(&request,quantum_map) == MagickFalse)
      return(MagickFalse);
  }
  return(MagickTrue);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
