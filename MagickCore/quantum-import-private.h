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

  MagickCore private quantum import methods.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_PRIVATE_H

#include "MagickCore/quantum-import-rgb-8bit-private.h"
#include "MagickCore/quantum-import-rgba-unpacked10bit-private.h"
#include "MagickCore/quantum-import-rgba-32bit-private.h"
#include "MagickCore/quantum-import-rgbo-unpacked10bit-private.h"
#include "MagickCore/quantum-import-rgbo-integer32bit-private.h"
#include "MagickCore/quantum-import-rgbo-anydepth-private.h"

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif


static void ImportBGRGrayFamilyQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumType quantum_type,
  QuantumPixelSpan span)
{
  switch (quantum_type)
  {
    case BGRAQuantum:
    {
      ImportBGRAQuantum(image,quantum_info,&span);
      break;
    }
    case BGROQuantum:
    {
      ImportBGROQuantum(image,quantum_info,&span);
      break;
    }
    case GrayQuantum:
    {
      ImportGrayQuantum(image,quantum_info,&span);
      break;
    }
    case GrayAlphaQuantum:
    {
      ImportGrayAlphaQuantum(image,quantum_info,&span);
      break;
    }
    case RedQuantum:
    case CyanQuantum:
    {
      ImportPixelChannel(image,quantum_info,&span,RedPixelChannel);
      break;
    }
    default:
    {
      ImportRGBFamilyQuantum(image,quantum_info,quantum_type,span);
      break;
    }
  }
}

static void ImportChannelFamilyQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumType quantum_type,
  QuantumPixelSpan span)
{
  switch (quantum_type)
  {
    case BlueQuantum:
    case YellowQuantum:
    {
      ImportPixelChannel(image,quantum_info,&span,BluePixelChannel);
      break;
    }
    case CbYCrYQuantum:
    {
      ImportCbYCrYQuantum(image,quantum_info,&span);
      break;
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      ImportPixelChannel(image,quantum_info,&span,GreenPixelChannel);
      break;
    }
    default:
    {
      ImportBGRGrayFamilyQuantum(image,quantum_info,quantum_type,span);
      break;
    }
  }
}

static void ImportCMYKFamilyQuantum(const QuantumImporter *importer,
  const QuantumType quantum_type,QuantumPixelSpan span,
  ExceptionInfo *exception)
{
  const Image
    *image = importer->image;

  QuantumInfo
    *const quantum_info = importer->quantum_info;

  switch (quantum_type)
  {
    case BlackQuantum:
    {
      ImportBlackQuantum(image,quantum_info,&span,exception);
      break;
    }
    case CMYKQuantum:
    {
      ImportCMYKQuantum(image,quantum_info,&span,exception);
      break;
    }
    case CMYKAQuantum:
    {
      ImportCMYKAQuantum(image,quantum_info,&span,exception);
      break;
    }
    case MultispectralQuantum:
    {
      ImportMultispectralQuantum(image,quantum_info,&span,exception);
      break;
    }
    case CMYKOQuantum:
    {
      ImportCMYKOQuantum(image,quantum_info,&span,exception);
      break;
    }
    case OpacityQuantum:
    {
      ImportOpacityQuantum(image,quantum_info,&span,exception);
      break;
    }
    default:
    {
      ImportChannelFamilyQuantum(image,quantum_info,quantum_type,span);
      break;
    }
  }
}

static void ImportIndexFamilyQuantum(const QuantumImporter *importer,
  const QuantumType quantum_type,QuantumPixelSpan span,
  ExceptionInfo *exception)
{
  const Image
    *image = importer->image;

  QuantumInfo
    *const quantum_info = importer->quantum_info;

  switch (quantum_type)
  {
    case IndexQuantum:
    {
      ImportIndexQuantum(image,quantum_info,&span,exception);
      break;
    }
    case IndexAlphaQuantum:
    {
      ImportIndexAlphaQuantum(image,quantum_info,&span,exception);
      break;
    }
    default:
    {
      ImportCMYKFamilyQuantum(importer,quantum_type,span,exception);
      break;
    }
  }
}

static void SwapCbYCrPixels(const Image *image,CacheView *image_view,
  const MagickSizeType number_pixels,ssize_t *x)
{
  Quantum
    quantum;

  Quantum
    *magick_restrict q;

  q=GetAuthenticPixelQueue(image);
  if (image_view != (CacheView *) NULL)
    q=GetCacheViewAuthenticPixelQueue(image_view);
  for ((*x)=0; (*x) < (ssize_t) number_pixels; (*x)++)
  {
    quantum=GetPixelRed(image,q);
    SetPixelRed(image,GetPixelGreen(image,q),q);
    SetPixelGreen(image,quantum,q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void GetImportPixelQueue(const Image *image,CacheView *image_view,
  MagickSizeType *number_pixels,Quantum *magick_restrict *q)
{
  if (image_view == (CacheView *) NULL)
    {
      *number_pixels=GetImageExtent(image);
      *q=GetAuthenticPixelQueue(image);
    }
  else
    {
      *number_pixels=GetCacheViewExtent(image_view);
      *q=GetCacheViewAuthenticPixelQueue(image_view);
    }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
