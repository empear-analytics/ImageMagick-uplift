/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%                QQQ   U   U   AAA   N   N  TTTTT  U   U  M   M               %
%               Q   Q  U   U  A   A  NN  N    T    U   U  MM MM               %
%               Q   Q  U   U  AAAAA  N N N    T    U   U  M M M               %
%               Q  QQ  U   U  A   A  N  NN    T    U   U  M   M               %
%                QQQQ   UUU   A   A  N   N    T     UUU   M   M               %
%                                                                             %
%                   EEEEE  X   X  PPPP    OOO   RRRR   TTTTT                  %
%                   E       X X   P   P  O   O  R   R    T                    %
%                   EEE      X    PPPP   O   O  RRRR     T                    %
%                   E       X X   P      O   O  R R      T                    %
%                   EEEEE  X   X  P       OOO   R  R     T                    %
%                                                                             %
%                 MagickCore Methods to Export Quantum Pixels                 %
%                                                                             %
%                             Software Design                                 %
%                                  Cristy                                     %
%                               October 1998                                  %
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
%
*/

/*
  Include declarations.
*/
#include "MagickCore/studio.h"
#include "MagickCore/property.h"
#include "MagickCore/blob.h"
#include "MagickCore/blob-private.h"
#include "MagickCore/color-private.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/cache.h"
#include "MagickCore/constitute.h"
#include "MagickCore/delegate.h"
#include "MagickCore/geometry.h"
#include "MagickCore/list.h"
#include "MagickCore/magick.h"
#include "MagickCore/memory_.h"
#include "MagickCore/monitor.h"
#include "MagickCore/option.h"
#include "MagickCore/pixel.h"
#include "MagickCore/pixel-accessor.h"
#include "MagickCore/quantum.h"
#include "MagickCore/quantum-private.h"
#include "MagickCore/resource_.h"
#include "MagickCore/semaphore.h"
#include "MagickCore/statistic.h"
#include "MagickCore/stream.h"
#include "MagickCore/string_.h"
#include "MagickCore/utility.h"
#include "MagickCore/quantum-export-pop-private.h"
#include "MagickCore/quantum-export-channel-private.h"
#include "MagickCore/quantum-export-bgr-8bit-private.h"
#include "MagickCore/quantum-export-bgr-10bit-private.h"
#include "MagickCore/quantum-export-bgr-16bit-private.h"
#include "MagickCore/quantum-export-bgr-anydepth-private.h"
#include "MagickCore/quantum-export-bgra-long10bit-private.h"
#include "MagickCore/quantum-export-bgra-64bitfloat-private.h"
#include "MagickCore/quantum-export-bgro-long10bit-private.h"
#include "MagickCore/quantum-export-bgro-64bitfloat-private.h"
#include "MagickCore/quantum-export-cmyk-16bit-private.h"
#include "MagickCore/quantum-export-cmyk-anydepth-private.h"
#include "MagickCore/quantum-export-cmyka-32bit-private.h"
#include "MagickCore/quantum-export-cmyko-16bit-private.h"
#include "MagickCore/quantum-export-gray-1bit-private.h"
#include "MagickCore/quantum-export-gray-unpacked12bit-private.h"
#include "MagickCore/quantum-export-gray-float32bit-private.h"
#include "MagickCore/quantum-export-grayalpha-1bit-private.h"
#include "MagickCore/quantum-export-grayalpha-16bit-private.h"
#include "MagickCore/quantum-export-index-1bit-private.h"
#include "MagickCore/quantum-export-index-float32bit-private.h"
#include "MagickCore/quantum-export-indexalpha-1bit-private.h"
#include "MagickCore/quantum-export-indexalpha-float32bit-private.h"
#include "MagickCore/quantum-export-multispectral-8bit-private.h"
#include "MagickCore/quantum-export-multispectral-32bit-private.h"
#include "MagickCore/quantum-export-opacity-float16bit-private.h"
#include "MagickCore/quantum-export-opacity-64bitfloat-private.h"
#include "MagickCore/quantum-export-rgb-long10bit-private.h"
#include "MagickCore/quantum-export-rgb-float16bit-private.h"
#include "MagickCore/quantum-export-rgb-anydepth-private.h"
#include "MagickCore/quantum-export-rgba-10bit-private.h"
#include "MagickCore/quantum-export-rgba-anydepth-private.h"
#include "MagickCore/quantum-export-rgbo-float16bit-private.h"
#include "MagickCore/quantum-export-rgbo-private.h"
#include "MagickCore/quantum-export-private.h"

static inline unsigned char *GetExportPixels(const QuantumInfo *quantum_info,
  unsigned char *magick_restrict pixels)
{
  if (pixels == (unsigned char *) NULL)
    pixels=(unsigned char *) GetQuantumPixels(quantum_info);
  return(pixels);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   E x p o r t Q u a n t u m P i x e l s                                     %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  ExportQuantumPixels() transfers one or more pixel components from the image
%  pixel cache to a user supplied buffer.  The pixels are returned in network
%  byte order.  It returns the number of exported pixels.
%
%  The format of the ExportQuantumPixels method is:
%
%      size_t ExportQuantumPixels(const Image *image,CacheView *image_view,
%        QuantumInfo *quantum_info,const QuantumType quantum_type,
%        unsigned char *magick_restrict pixels,ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o image_view: the image cache view.
%
%    o quantum_info: the quantum info.
%
%    o quantum_type: Declare which pixel components to transfer (RGB, RGBA,
%      etc).
%
%    o pixels:  The components are transferred to this buffer.
%
%    o exception: return any errors or warnings in this structure.
%
*/
MagickExport size_t ExportQuantumPixels(const Image *image,
  CacheView *image_view,QuantumInfo *quantum_info,
  const QuantumType quantum_type,unsigned char *magick_restrict pixels,
  ExceptionInfo *exception)
{
  const Quantum
    *magick_restrict p;

  MagickSizeType
    number_pixels;

  size_t
    extent;

  unsigned char
    *magick_restrict q;

  QuantumPixelSpan span;

  const QuantumExporter
    exporter = { image, quantum_info };

  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  assert(quantum_info != (QuantumInfo *) NULL);
  assert(quantum_info->signature == MagickCoreSignature);
  assert(exception != (ExceptionInfo *) NULL);
  assert(exception->signature == MagickCoreSignature);
  if (IsEventLogging() != MagickFalse)
    (void) LogMagickEvent(TraceEvent,GetMagickModule(),"%s",image->filename);
  pixels=GetExportPixels(quantum_info,pixels);
  GetExportPixelQueue(image,image_view,&number_pixels,&p);
  if (p == (Quantum *) NULL)
    return(0);
  if (quantum_info->alpha_type == AssociatedQuantumAlpha)
    AssociateQuantumAlpha(image,image_view);
  SwapCbYCrRedGreen(image,image_view,quantum_type,number_pixels);
  q=pixels;
  ResetQuantumState(quantum_info);
  extent=GetQuantumExtent(image,quantum_info,quantum_type);
  span.number_pixels=number_pixels;
  span.p=p;
  span.q=q;

  switch (quantum_type)
  {
    case AlphaQuantum:
    {
      ExportAlphaQuantum(image,quantum_info,&span,exception);
      break;
    }
    default:
    {
      ExportIndexFamilyQuantum(&exporter,quantum_type,span,exception);
      break;
    }
  }
  SwapCbYCrRedGreen(image,image_view,quantum_type,number_pixels);
  return(extent);
}
