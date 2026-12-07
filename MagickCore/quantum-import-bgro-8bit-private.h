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

  MagickCore private quantum import methods: Import8BitBGROQuantum to
  ImportBGROQuantum; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_BGRO_8BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_BGRO_8BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void Import8BitBGROQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    x;

  unsigned char
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushCharPixel(p,&pixel);
    SetPixelBlue(image,ScaleCharToQuantum(pixel),q);
    p=PushCharPixel(p,&pixel);
    SetPixelGreen(image,ScaleCharToQuantum(pixel),q);
    p=PushCharPixel(p,&pixel);
    SetPixelRed(image,ScaleCharToQuantum(pixel),q);
    p=PushCharPixel(p,&pixel);
    SetPixelOpacity(image,ScaleCharToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import24BitFloatBGROQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    x;

  float
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushQuantumFloat24Pixel(quantum_info,p,&pixel);
    SetPixelRed(image,ClampToQuantum(pixel),q);
    p=PushQuantumFloat24Pixel(quantum_info,p,&pixel);
    SetPixelGreen(image,ClampToQuantum(pixel),q);
    p=PushQuantumFloat24Pixel(quantum_info,p,&pixel);
    SetPixelBlue(image,ClampToQuantum(pixel),q);
    p=PushQuantumFloat24Pixel(quantum_info,p,&pixel);
    SetPixelOpacity(image,ClampToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import64BitFloatBGROQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  ssize_t
    x;

  double
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushDoublePixel(quantum_info,p,&pixel);
    SetPixelRed(image,ClampToQuantum(pixel),q);
    p=PushDoublePixel(quantum_info,p,&pixel);
    SetPixelGreen(image,ClampToQuantum(pixel),q);
    p=PushDoublePixel(quantum_info,p,&pixel);
    SetPixelBlue(image,ClampToQuantum(pixel),q);
    p=PushDoublePixel(quantum_info,p,&pixel);
    SetPixelOpacity(image,ClampToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportAnyDepthBGROQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  QuantumAny
    range;

  ssize_t
    x;

  unsigned int
    pixel;

  range=GetQuantumRange(quantum_info->depth);
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelBlue(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelGreen(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelRed(image,ScaleAnyToQuantum(pixel,range),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelOpacity(image,ScaleAnyToQuantum(pixel,range),q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportOtherDepthBGROQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  switch (quantum_info->depth)
  {
    case 24:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import24BitFloatBGROQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import64BitFloatBGROQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ImportAnyDepthBGROQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void ImportBGROQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  switch (quantum_info->depth)
  {
    case 8:
    {
      Import8BitBGROQuantum(image,quantum_info,span);
      break;
    }
    case 10:
    {
      Import10BitBGROQuantum(image,quantum_info,span);
      break;
    }
    case 16:
    {
      Import16BitBGROQuantum(image,quantum_info,span);
      break;
    }
    case 32:
    {
      Import32BitBGROQuantum(image,quantum_info,span);
      break;
    }
    default:
    {
      ImportOtherDepthBGROQuantum(image,quantum_info,span);
      break;
    }
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
