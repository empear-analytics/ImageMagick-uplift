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

  MagickCore private quantum import methods: ImportAnyDepthBGRQuantum to
  Import10BitBGRAQuantum; included by quantum-import.c only.
*/
#ifndef MAGICKCORE_QUANTUM_IMPORT_BGR_ANYDEPTH_PRIVATE_H
#define MAGICKCORE_QUANTUM_IMPORT_BGR_ANYDEPTH_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void ImportAnyDepthBGRQuantum(const Image *image,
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
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void ImportOtherDepthBGRQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span)
{
  switch (quantum_info->depth)
  {
    case 24:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import24BitFloatBGRQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    case 64:
    {
      if (quantum_info->format == FloatingPointQuantumFormat)
        {
          Import64BitFloatBGRQuantum(image,quantum_info,span);
          break;
        }
      magick_fallthrough;
    }
    default:
    {
      ImportAnyDepthBGRQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void ImportBGRQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
{
  assert(image != (Image *) NULL);
  assert(image->signature == MagickCoreSignature);
  switch (quantum_info->depth)
  {
    case 8:
    {
      Import8BitBGRQuantum(image,quantum_info,span);
      break;
    }
    case 10:
    {
      Import10BitBGRQuantum(image,quantum_info,span);
      break;
    }
    case 12:
    {
      Import12BitBGRQuantum(image,quantum_info,span);
      break;
    }
    case 16:
    {
      Import16BitBGRQuantum(image,quantum_info,span);
      break;
    }
    case 32:
    {
      Import32BitBGRQuantum(image,quantum_info,span);
      break;
    }
    default:
    {
      ImportOtherDepthBGRQuantum(image,quantum_info,span);
      break;
    }
  }
}

static void StoreUnpacked10BitBGRASample(const Image *image,const ssize_t i,
  const size_t quantum,Quantum *magick_restrict q)
{
  switch (i)
  {
    case 0: SetPixelRed(image,(Quantum) quantum,q); break;
    case 1: SetPixelGreen(image,(Quantum) quantum,q); break;
    case 2: SetPixelBlue(image,(Quantum) quantum,q); break;
    case 3: SetPixelAlpha(image,(Quantum) quantum,q); break;
  }
}

static void ImportUnpacked10BitBGRAQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,unsigned int pixel)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const unsigned char
    *magick_restrict p = span->p;

  Quantum
    *magick_restrict q = span->q;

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
  for (x=0; x < (ssize_t) number_pixels; x++)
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
      StoreUnpacked10BitBGRASample(image,i,quantum,q);
      n++;
    }
    p+=(ptrdiff_t) quantum_info->pad;
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static void Import10BitBGRAQuantum(const Image *image,QuantumInfo *quantum_info,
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

  unsigned int
    pixel;

  pixel=0;
  if (quantum_info->pack == MagickFalse)
    {
      ImportUnpacked10BitBGRAQuantum(image,quantum_info,span,pixel);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelRed(image,ScaleShortToQuantum((unsigned short) (pixel << 6)),q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelGreen(image,ScaleShortToQuantum((unsigned short) (pixel << 6)),
      q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelBlue(image,ScaleShortToQuantum((unsigned short) (pixel << 6)),
      q);
    p=PushQuantumPixel(quantum_info,p,&pixel);
    SetPixelAlpha(image,ScaleShortToQuantum((unsigned short) (pixel << 6)),
      q);
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
