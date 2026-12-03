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

static MagickBooleanType ExportMapQuantumOPR(const char *map,const ssize_t i,
  QuantumType *quantum_map,ExceptionInfo *exception)
{
  switch (map[i])
  {
    case 'o':
    case 'O':
    {
      quantum_map[i]=OpacityQuantum;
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

static MagickBooleanType ExportMapQuantumGI(const char *map,const ssize_t i,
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
    case 'I':
    case 'i':
    {
      quantum_map[i]=IndexQuantum;
      break;
    }
    default:
    {
      if (ExportMapQuantumOPR(map,i,quantum_map,exception) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
}

static MagickBooleanType ExportMapQuantumAB(const char *map,const ssize_t i,
  QuantumType *quantum_map,ExceptionInfo *exception)
{
  switch (map[i])
  {
    case 'A':
    case 'a':
    {
      quantum_map[i]=AlphaQuantum;
      break;
    }
    case 'B':
    case 'b':
    {
      quantum_map[i]=BlueQuantum;
      break;
    }
    default:
    {
      if (ExportMapQuantumGI(map,i,quantum_map,exception) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
}

typedef struct _ExportMapRequest
{
  const Image
    *image;

  const char
    *map;

  ssize_t
    i;

  ExceptionInfo
    *exception;
} ExportMapRequest;

static MagickBooleanType ExportMapQuantumY(const ExportMapRequest *request,
  QuantumType *quantum_map)
{
  const Image
    *image = request->image;

  const char
    *map = request->map;

  const ssize_t
    i = request->i;

  ExceptionInfo
    *exception = request->exception;

  switch (map[i])
  {
    case 'Y':
    case 'y':
    {
      quantum_map[i]=YellowQuantum;
      if (image->colorspace == CMYKColorspace)
        break;
      quantum_map=(QuantumType *) RelinquishMagickMemory(quantum_map);
      (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
        "ColorSeparatedImageRequired","`%s'",map);
      return(MagickFalse);
    }
    default:
    {
      if (ExportMapQuantumAB(map,i,quantum_map,exception) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
}

static MagickBooleanType ExportMapQuantumM(const ExportMapRequest *request,
  QuantumType *quantum_map)
{
  const Image
    *image = request->image;

  const char
    *map = request->map;

  const ssize_t
    i = request->i;

  ExceptionInfo
    *exception = request->exception;

  switch (map[i])
  {
    case 'M':
    case 'm':
    {
      quantum_map[i]=MagentaQuantum;
      if (image->colorspace == CMYKColorspace)
        break;
      quantum_map=(QuantumType *) RelinquishMagickMemory(quantum_map);
      (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
        "ColorSeparatedImageRequired","`%s'",map);
      return(MagickFalse);
    }
    default:
    {
      if (ExportMapQuantumY(request,quantum_map) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
}

static MagickBooleanType ExportMapQuantumK(const ExportMapRequest *request,
  QuantumType *quantum_map)
{
  const Image
    *image = request->image;

  const char
    *map = request->map;

  const ssize_t
    i = request->i;

  ExceptionInfo
    *exception = request->exception;

  switch (map[i])
  {
    case 'K':
    case 'k':
    {
      quantum_map[i]=BlackQuantum;
      if (image->colorspace == CMYKColorspace)
        break;
      quantum_map=(QuantumType *) RelinquishMagickMemory(quantum_map);
      (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
        "ColorSeparatedImageRequired","`%s'",map);
      return(MagickFalse);
    }
    default:
    {
      if (ExportMapQuantumM(request,quantum_map) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
}

static MagickBooleanType ExportMapQuantumC(const ExportMapRequest *request,
  QuantumType *quantum_map)
{
  const Image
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
      if (image->colorspace == CMYKColorspace)
        break;
      quantum_map=(QuantumType *) RelinquishMagickMemory(quantum_map);
      (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
        "ColorSeparatedImageRequired","`%s'",map);
      return(MagickFalse);
    }
    default:
    {
      if (ExportMapQuantumK(request,quantum_map) == MagickFalse)
        return(MagickFalse);
      break;
    }
  }
  return(MagickTrue);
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
    ExportMapRequest
      request;

    request.image=image;
    request.map=map;
    request.i=i;
    request.exception=exception;
    if (ExportMapQuantumC(&request,quantum_map) == MagickFalse)
      return(MagickFalse);
  }
  return(MagickTrue);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
