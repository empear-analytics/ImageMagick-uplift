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

  MagickCore private quantum export methods: ExportFloat32BitGrayQuantum to
  ExportGrayQuantum; included by quantum-export.c only.
*/
#ifndef MAGICKCORE_QUANTUM_EXPORT_GRAY_FLOAT32BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_EXPORT_GRAY_FLOAT32BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void ExportFloat32BitGrayQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const Quantum
    *magick_restrict p = span->p;

  unsigned char
    *magick_restrict q = span->q;

  ssize_t
    x;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    float
      float_pixel;

    float_pixel=(float) GetPixelLuma(image,p);
    q=PopQuantumFloatPixel(quantum_info,float_pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void Export32BitGrayQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const Quantum
    *magick_restrict p = span->p;

  unsigned char
    *magick_restrict q = span->q;

  ssize_t
    x;

  unsigned int
    pixel;

  if (quantum_info->format == FloatingPointQuantumFormat)
    {
      ExportFloat32BitGrayQuantum(image,quantum_info,span);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=ScaleQuantumToLong(ClampToQuantum(GetPixelLuma(image,p)));
    q=PopLongPixel(quantum_info->endian,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void Export64BitFloatGrayQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const Quantum
    *magick_restrict p = span->p;

  unsigned char
    *magick_restrict q = span->q;

  ssize_t
    x;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    double
      pixel;

    pixel=GetPixelLuma(image,p);
    q=PopQuantumDoublePixel(quantum_info,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportAnyDepthGrayQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const Quantum
    *magick_restrict p = span->p;

  unsigned char
    *magick_restrict q = span->q;

  QuantumAny
    range;

  ssize_t
    x;

  range=GetQuantumRange(quantum_info->depth);
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    q=PopQuantumPixel(quantum_info,ScaleQuantumToAny(ClampToQuantum(
      GetPixelLuma(image,p)),range),q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportOtherDepthGrayQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  switch (quantum_info->depth)
  {
    case 32:
    {
      Export32BitGrayQuantum(image,quantum_info,span);
      break;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Export64BitFloatGrayQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ExportAnyDepthGrayQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void ExportGrayQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  switch (quantum_info->depth)
  {
    case 1:
    {
      Export1BitGrayQuantum(image,quantum_info,span);
      break;
    }
    case 4:
    {
      Export4BitGrayQuantum(image,span);
      break;
    }
    case 8:
    {
      Export8BitGrayQuantum(image,quantum_info,span);
      break;
    }
    case 10:
    {
      Export10BitGrayQuantum(image,quantum_info,span);
      break;
    }
    case 12:
    {
      Export12BitGrayQuantum(image,quantum_info,span);
      break;
    }
    case 16:
    {
      Export16BitGrayQuantum(image,quantum_info,span);
      break;
    }
    default:
    {
      ExportOtherDepthGrayQuantum(image,quantum_info,span);
      break;
    }
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
