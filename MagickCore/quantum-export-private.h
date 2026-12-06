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

  MagickCore private quantum export methods.
*/
#ifndef MAGICKCORE_QUANTUM_EXPORT_PRIVATE_H
#define MAGICKCORE_QUANTUM_EXPORT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif


static void ExportChannelFamilyQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumType quantum_type,
  QuantumPixelSpan span)
{
  switch (quantum_type)
  {
    case BlueQuantum:
    case YellowQuantum:
    {
      ExportPixelChannel(image,quantum_info,&span,BluePixelChannel);
      break;
    }
    case CbYCrYQuantum:
    {
      ExportCbYCrYQuantum(image,quantum_info,&span);
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      ExportPixelChannel(image,quantum_info,&span,
        GreenPixelChannel);
      break;
    }
    default:
    {
      ExportBGRGrayFamilyQuantum(image,quantum_info,quantum_type,span);
      break;
    }
  }
}

static void ExportCMYKFamilyQuantum(const QuantumExporter *exporter,
  const QuantumType quantum_type,QuantumPixelSpan span,
  ExceptionInfo *exception)
{
  const Image
    *image = exporter->image;

  QuantumInfo
    *quantum_info = exporter->quantum_info;

  switch (quantum_type)
  {
    case BlackQuantum:
    {
      ExportBlackQuantum(image,quantum_info,&span,exception);
      break;
    }
    case CMYKQuantum:
    {
      ExportCMYKQuantum(image,quantum_info,&span,exception);
      break;
    }
    case CMYKAQuantum:
    {
      ExportCMYKAQuantum(image,quantum_info,&span,exception);
      break;
    }
    case MultispectralQuantum:
    {
      ExportMultispectralQuantum(image,quantum_info,&span,exception);
      break;
    }
    case CMYKOQuantum:
    {
      ExportCMYKOQuantum(image,quantum_info,&span,exception);
      break;
    }
    case OpacityQuantum:
    {
      ExportOpacityQuantum(image,quantum_info,&span,exception);
      break;
    }
    default:
    {
      ExportChannelFamilyQuantum(image,quantum_info,quantum_type,span);
      break;
    }
  }
}

static void ExportIndexFamilyQuantum(const QuantumExporter *exporter,
  const QuantumType quantum_type,QuantumPixelSpan span,
  ExceptionInfo *exception)
{
  const Image
    *image = exporter->image;

  QuantumInfo
    *quantum_info = exporter->quantum_info;

  switch (quantum_type)
  {
    case IndexQuantum:
    {
      ExportIndexQuantum(image,quantum_info,&span,exception);
      break;
    }
    case IndexAlphaQuantum:
    {
      ExportIndexAlphaQuantum(image,quantum_info,&span,exception);
      break;
    }
    default:
    {
      ExportCMYKFamilyQuantum(exporter,quantum_type,span,exception);
      break;
    }
  }
}

static void GetExportPixelQueue(const Image *image,CacheView *image_view,
  MagickSizeType *number_pixels,const Quantum *magick_restrict *p)
{
  if (image_view == (CacheView *) NULL)
    {
      *number_pixels=GetImageExtent(image);
      *p=GetVirtualPixelQueue(image);
    }
  else
    {
      *number_pixels=GetCacheViewExtent(image_view);
      *p=GetCacheViewVirtualPixelQueue(image_view);
    }
}

static void SwapCbYCrRedGreen(const Image *image,CacheView *image_view,
  const QuantumType quantum_type,const MagickSizeType number_pixels)
{
  if (IsCbYCrQuantumType(quantum_type) != MagickFalse)
    SwapRedGreenQuantum(image,image_view,number_pixels);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
