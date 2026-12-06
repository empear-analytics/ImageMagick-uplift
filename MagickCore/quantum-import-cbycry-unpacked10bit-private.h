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

  MagickCore private quantum import methods: ImportBlackQuantum to
  ImportFloat32BitCMYKQuantum; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_CBYCRY_UNPACKED10BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_CBYCRY_UNPACKED10BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void ImportBlackQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span,ExceptionInfo *exception)
{
  if (image->colorspace != CMYKColorspace)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),ImageError,
        "ColorSeparatedImageRequired","`%s'",image->filename);
      return;
    }
  ImportPixelChannel(image,quantum_info,span,BlackPixelChannel);
}

static void ImportUnpacked10BitCbYCrYQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,unsigned int pixel)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

  Quantum
    cbcr[4];

  ssize_t
    x;

  ssize_t
    i;

  size_t
    quantum;

  ssize_t
    n;

  n=0;
  quantum=0;
  for (x=0; x < ((ssize_t) number_pixels-3); x+=4)
  {
    for (i=0; i < 4; i++)
    {
      switch (n % 3)
      {
        case 0:
        {
          p=PushLongPixel(quantum_info->endian,p,&pixel);
          quantum=(size_t) (ScaleShortToQuantum((unsigned short)
            (((pixel >> 22) & 0x3ff) << 6)));
          break;
        }
        case 1:
        {
          quantum=(size_t) (ScaleShortToQuantum((unsigned short)
            (((pixel >> 12) & 0x3ff) << 6)));
          break;
        }
        case 2:
        {
          quantum=(size_t) (ScaleShortToQuantum((unsigned short)
            (((pixel >> 2) & 0x3ff) << 6)));
          break;
        }
      }
      cbcr[i]=(Quantum) (quantum);
      n++;
    }
    p+=(ptrdiff_t) quantum_info->pad;
    SetPixelRed(image,cbcr[1],q);
    SetPixelGreen(image,cbcr[0],q);
    SetPixelBlue(image,cbcr[2],q);
    q+=(ptrdiff_t) GetPixelChannels(image);
    SetPixelRed(image,cbcr[3],q);
    SetPixelGreen(image,cbcr[0],q);
    SetPixelBlue(image,cbcr[2],q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportCbYCrYQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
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

  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  switch (quantum_info->depth)
  {
    case 10:
    {
      pixel=0;
      if (quantum_info->pack == MagickFalse)
        {
          ImportUnpacked10BitCbYCrYQuantum(image,quantum_info,span,pixel);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      range=GetQuantumRange(quantum_info->depth);
      for (x=0; x < (ssize_t) number_pixels; x++)
      {
        p=PushQuantumPixel(quantum_info,p,&pixel);
        SetPixelRed(image,ScaleAnyToQuantum(pixel,range),q);
        p=PushQuantumPixel(quantum_info,p,&pixel);
        SetPixelGreen(image,ScaleAnyToQuantum(pixel,range),q);
        q+=(ptrdiff_t) GetPixelChannels(image);
      }
      break;
    }
  }
}

static void ImportFloat16BitCMYKQuantum(const Image *image,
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

  unsigned short
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelRed(image,ClampToQuantum((double) QuantumRange*(double)
      HalfToSinglePrecision(pixel)),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelGreen(image,ClampToQuantum((double) QuantumRange*(double)
      HalfToSinglePrecision(pixel)),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelBlue(image,ClampToQuantum((double) QuantumRange*(double)
      HalfToSinglePrecision(pixel)),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelBlack(image,ClampToQuantum((double) QuantumRange*(double)
      HalfToSinglePrecision(pixel)),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import16BitCMYKQuantum(const Image *image,QuantumInfo *quantum_info,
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

  unsigned short
    pixel;

  if (quantum_info->format == FloatingPointQuantumFormat)
    {
      ImportFloat16BitCMYKQuantum(image,quantum_info,span);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelRed(image,ScaleShortToQuantum(pixel),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelGreen(image,ScaleShortToQuantum(pixel),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelBlue(image,ScaleShortToQuantum(pixel),q);
    p=PushShortPixel(quantum_info->endian,p,&pixel);
    SetPixelBlack(image,ScaleShortToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportFloat32BitCMYKQuantum(const Image *image,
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
    p=PushQuantumFloatPixel(quantum_info,p,&pixel);
    SetPixelRed(image,ClampToQuantum(pixel),q);
    p=PushQuantumFloatPixel(quantum_info,p,&pixel);
    SetPixelGreen(image,ClampToQuantum(pixel),q);
    p=PushQuantumFloatPixel(quantum_info,p,&pixel);
    SetPixelBlue(image,ClampToQuantum(pixel),q);
    p=PushQuantumFloatPixel(quantum_info,p,&pixel);
    SetPixelBlack(image,ClampToQuantum(pixel),q);
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
