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

  MagickCore private quantum export methods: Export10BitBGRQuantum to
  ExportFloat16BitBGRQuantum; included by quantum-export.c only.
*/
#ifndef MAGICKCORE_QUANTUM_EXPORT_BGR_10BIT_PRIVATE_H
#define MAGICKCORE_QUANTUM_EXPORT_BGR_10BIT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void Export10BitBGRQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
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

  unsigned int
    pixel;

  range=GetQuantumRange(quantum_info->depth);
  if (quantum_info->pack == MagickFalse)
    {
      ExportUnpacked10BitBGRQuantum(image,quantum_info,span,range);
      return;
    }
  if (quantum_info->quantum == 32UL)
    {
      ExportLong10BitBGRQuantum(image,quantum_info,span,range);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelRed(image,p),range);
    q=PopQuantumPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelGreen(image,p),range);
    q=PopQuantumPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelBlue(image,p),range);
    q=PopQuantumPixel(quantum_info,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportUnpacked12BitSample(const Unpacked12BitScale *scale,
  const ssize_t index,unsigned int *pixel,const Quantum *magick_restrict *p)
{
  const Image
    *image = scale->image;

  const QuantumAny
    range = scale->range;

  switch (index % 3)
  {
    default:
    case 0:
    {
      *pixel=(unsigned int) ScaleQuantumToAny(GetPixelRed(image,*p),
        range);
      break;
    }
    case 1:
    {
      *pixel=(unsigned int) ScaleQuantumToAny(GetPixelGreen(image,*p),
        range);
      break;
    }
    case 2:
    {
      *pixel=(unsigned int) ScaleQuantumToAny(GetPixelBlue(image,*p),
        range);
      *p+=(ptrdiff_t) GetPixelChannels(image);
      break;
    }
  }
}

static void ExportUnpacked12BitBGRQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,QuantumAny range)
{
  const MagickSizeType
    number_pixels = span->number_pixels;

  const Quantum
    *magick_restrict p = span->p;

  unsigned char
    *magick_restrict q = span->q;

  ssize_t
    x;

  ssize_t
    bit;

  unsigned int
    pixel;

  const Unpacked12BitScale
    scale = { image, range };

  for (x=0; x < (3*(ssize_t) number_pixels-1); x+=2)
  {
    ExportUnpacked12BitSample(&scale,x,&pixel,&p);
    q=PopShortPixel(quantum_info->endian,(unsigned short) (pixel << 4),
      q);
    ExportUnpacked12BitSample(&scale,x+1,&pixel,&p);
    q=PopShortPixel(quantum_info->endian,(unsigned short) (pixel << 4),
      q);
    q+=(ptrdiff_t) quantum_info->pad;
  }
  for (bit=0; bit < (ssize_t) (3*number_pixels % 2); bit++)
  {
    ExportUnpacked12BitSample(&scale,x+bit,&pixel,&p);
    q=PopShortPixel(quantum_info->endian,(unsigned short) (pixel << 4),
      q);
    q+=(ptrdiff_t) quantum_info->pad;
  }
  if (bit != 0)
    p+=(ptrdiff_t) GetPixelChannels(image);
}

static void ExportLong12BitBGRQuantum(const Image *image,
  QuantumInfo *quantum_info,const QuantumPixelSpan *span,QuantumAny range)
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

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelRed(image,p),range);
    q=PopQuantumLongPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelGreen(image,p),
      range);
    q=PopQuantumLongPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelBlue(image,p),range);
    q=PopQuantumLongPixel(quantum_info,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void Export12BitBGRQuantum(const Image *image,QuantumInfo *quantum_info,
  const QuantumPixelSpan *span)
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

  unsigned int
    pixel;

  range=GetQuantumRange(quantum_info->depth);
  if (quantum_info->pack == MagickFalse)
    {
      ExportUnpacked12BitBGRQuantum(image,quantum_info,span,range);
      return;
    }
  if (quantum_info->quantum == 32UL)
    {
      ExportLong12BitBGRQuantum(image,quantum_info,span,range);
      return;
    }
  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelRed(image,p),range);
    q=PopQuantumPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelGreen(image,p),range);
    q=PopQuantumPixel(quantum_info,pixel,q);
    pixel=(unsigned int) ScaleQuantumToAny(GetPixelBlue(image,p),range);
    q=PopQuantumPixel(quantum_info,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

static void ExportFloat16BitBGRQuantum(const Image *image,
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

  unsigned short
    pixel;

  for (x=0; x < (ssize_t) number_pixels; x++)
  {
    pixel=SinglePrecisionToHalf(QuantumScale*(double)
      GetPixelBlue(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    pixel=SinglePrecisionToHalf(QuantumScale*(double)
      GetPixelGreen(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    pixel=SinglePrecisionToHalf(QuantumScale*(double)
      GetPixelRed(image,p));
    q=PopShortPixel(quantum_info->endian,pixel,q);
    p+=(ptrdiff_t) GetPixelChannels(image);
    q+=(ptrdiff_t) quantum_info->pad;
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
