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

  MagickCore private methods of stream.c: the row writers for the RGB, BGR
  and intensity maps of each storage type, from StreamRowInfo to
  StreamFloatRGBPPixels; included by that file only.
*/
#ifndef MAGICKCORE_STREAM_ROW_PRIVATE_H
#define MAGICKCORE_STREAM_ROW_PRIVATE_H

typedef struct _StreamRowInfo
{
  const Image
    *image;

  const QuantumInfo
    *quantum_info;

  const QuantumType
    *quantum_map;

  size_t
    length;
} StreamRowInfo;

typedef void
  (*StreamRowMethod)(const StreamRowInfo *,const Quantum *,void *);

static void StreamPixelQueue(const StreamRowInfo *row,
  const StreamRowMethod method,void *pixels)
{
  const Quantum
    *p;

  p=GetAuthenticPixelQueue(row->image);
  if (p == (const Quantum *) NULL)
    return;
  method(row,p,pixels);
}

typedef void
  (*StreamSampleMethod)(const StreamRowInfo *,const MagickRealType,void *,
    const size_t);

typedef void
  (*StreamZeroMethod)(void *,const size_t);

typedef enum
{
  NoStreamExtra,
  AlphaStreamExtra,
  ZeroStreamExtra
} StreamRowExtra;

typedef struct _StreamRowOrder
{
  MagickBooleanType
    bgr;

  StreamRowExtra
    extra;

  StreamSampleMethod
    sample;

  StreamZeroMethod
    zero;
} StreamRowOrder;

static magick_attribute((__always_inline__)) inline void
  StreamOrderPixels(const StreamRowInfo *row,const Quantum *p,void *pixels,
  const StreamRowOrder *order)
{
  const Image
    *image = row->image;

  size_t
    n = 0;

  ssize_t
    x;

  for (x=0; x < (ssize_t) GetImageExtent(image); x++)
  {
    order->sample(row,order->bgr != MagickFalse ? GetPixelBlue(image,p) :
      GetPixelRed(image,p),pixels,n++);
    order->sample(row,GetPixelGreen(image,p),pixels,n++);
    order->sample(row,order->bgr != MagickFalse ? GetPixelRed(image,p) :
      GetPixelBlue(image,p),pixels,n++);
    if (order->extra == AlphaStreamExtra)
      order->sample(row,GetPixelAlpha(image,p),pixels,n++);
    else if (order->extra == ZeroStreamExtra)
      order->zero(pixels,n++);
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
}

typedef struct _StreamIntensityOrder
{
  StreamSampleMethod
    sample;

  MagickBooleanType
    clamp;
} StreamIntensityOrder;

static magick_attribute((__always_inline__)) inline void
  StreamIntensityPixels(const StreamRowInfo *row,const Quantum *p,void *pixels,
  const StreamIntensityOrder *order)
{
  const Image
    *image = row->image;

  MagickRealType
    intensity;

  size_t
    n = 0;

  ssize_t
    x;

  for (x=0; x < (ssize_t) GetImageExtent(image); x++)
  {
    intensity=GetPixelIntensity(image,p);
    if (order->clamp != MagickFalse)
      intensity=(MagickRealType) ClampToQuantum(intensity);
    order->sample(row,intensity,pixels,n++);
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static inline void StreamCharSample(const StreamRowInfo *magick_unused(row),
  const MagickRealType value,void *pixels,const size_t n)
{
  magick_unreferenced(row);
  ((unsigned char *) pixels)[n]=ScaleQuantumToChar((Quantum) value);
}

static inline void StreamCharZero(void *pixels,const size_t n)
{
  ((unsigned char *) pixels)[n]=ScaleQuantumToChar((Quantum) 0);
}

static void StreamCharBGRPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, NoStreamExtra, StreamCharSample, StreamCharZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamCharBGRAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, AlphaStreamExtra, StreamCharSample, StreamCharZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamCharBGRPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, ZeroStreamExtra, StreamCharSample, StreamCharZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamCharIPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamIntensityOrder
    order = { StreamCharSample, MagickTrue };

  StreamIntensityPixels(row,p,pixels,&order);
}

static void StreamCharRGBPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, NoStreamExtra, StreamCharSample, StreamCharZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamCharRGBAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, AlphaStreamExtra, StreamCharSample, StreamCharZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamCharRGBPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, ZeroStreamExtra, StreamCharSample, StreamCharZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static inline void StreamLongSample(const StreamRowInfo *magick_unused(row),
  const MagickRealType value,void *pixels,const size_t n)
{
  magick_unreferenced(row);
  ((unsigned int *) pixels)[n]=ScaleQuantumToLong((Quantum) value);
}

static inline void StreamLongZero(void *pixels,const size_t n)
{
  ((unsigned int *) pixels)[n]=0;
}

static void StreamLongBGRPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, NoStreamExtra, StreamLongSample, StreamLongZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamLongBGRAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, AlphaStreamExtra, StreamLongSample, StreamLongZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamLongBGRPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, ZeroStreamExtra, StreamLongSample, StreamLongZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamLongIPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamIntensityOrder
    order = { StreamLongSample, MagickTrue };

  StreamIntensityPixels(row,p,pixels,&order);
}

static void StreamLongRGBPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, NoStreamExtra, StreamLongSample, StreamLongZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamLongRGBAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, AlphaStreamExtra, StreamLongSample, StreamLongZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamLongRGBPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, ZeroStreamExtra, StreamLongSample, StreamLongZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static inline void StreamLongLongSample(const StreamRowInfo *magick_unused(row),
  const MagickRealType value,void *pixels,const size_t n)
{
  magick_unreferenced(row);
  ((MagickSizeType *) pixels)[n]=ScaleQuantumToLongLong((Quantum) value);
}

static inline void StreamLongLongZero(void *pixels,const size_t n)
{
  ((MagickSizeType *) pixels)[n]=0U;
}

static void StreamLongLongBGRPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, NoStreamExtra, StreamLongLongSample,
      StreamLongLongZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamLongLongBGRAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, AlphaStreamExtra, StreamLongLongSample,
      StreamLongLongZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamLongLongBGRPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, ZeroStreamExtra, StreamLongLongSample,
      StreamLongLongZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamLongLongRGBPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, NoStreamExtra, StreamLongLongSample,
      StreamLongLongZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamLongLongRGBAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, AlphaStreamExtra, StreamLongLongSample,
      StreamLongLongZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamLongLongRGBPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, ZeroStreamExtra, StreamLongLongSample,
      StreamLongLongZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static inline void StreamQuantumSample(const StreamRowInfo *magick_unused(row),
  const MagickRealType value,void *pixels,const size_t n)
{
  magick_unreferenced(row);
  ((Quantum *) pixels)[n]=(Quantum) value;
}

static inline void StreamQuantumZero(void *pixels,const size_t n)
{
  ((Quantum *) pixels)[n]=(Quantum) 0;
}

static void StreamQuantumBGRPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, NoStreamExtra, StreamQuantumSample,
      StreamQuantumZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamQuantumBGRAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, AlphaStreamExtra, StreamQuantumSample,
      StreamQuantumZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamQuantumBGRPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, ZeroStreamExtra, StreamQuantumSample,
      StreamQuantumZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamQuantumRGBPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, NoStreamExtra, StreamQuantumSample,
      StreamQuantumZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamQuantumRGBAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, AlphaStreamExtra, StreamQuantumSample,
      StreamQuantumZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamQuantumRGBPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, ZeroStreamExtra, StreamQuantumSample,
      StreamQuantumZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static inline void StreamShortSample(const StreamRowInfo *magick_unused(row),
  const MagickRealType value,void *pixels,const size_t n)
{
  magick_unreferenced(row);
  ((unsigned short *) pixels)[n]=ScaleQuantumToShort((Quantum) value);
}

static inline void StreamShortZero(void *pixels,const size_t n)
{
  ((unsigned short *) pixels)[n]=0;
}

static void StreamShortBGRPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, NoStreamExtra, StreamShortSample, StreamShortZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamShortBGRAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, AlphaStreamExtra, StreamShortSample,
      StreamShortZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamShortBGRPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, ZeroStreamExtra, StreamShortSample, StreamShortZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamShortIPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamIntensityOrder
    order = { StreamShortSample, MagickTrue };

  StreamIntensityPixels(row,p,pixels,&order);
}

static void StreamShortRGBPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, NoStreamExtra, StreamShortSample, StreamShortZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamShortRGBAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, AlphaStreamExtra, StreamShortSample,
      StreamShortZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamShortRGBPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, ZeroStreamExtra, StreamShortSample,
      StreamShortZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamLongLongIPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamIntensityOrder
    order = { StreamLongLongSample, MagickTrue };

  StreamIntensityPixels(row,p,pixels,&order);
}

static void StreamQuantumIPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamIntensityOrder
    order = { StreamQuantumSample, MagickTrue };

  StreamIntensityPixels(row,p,pixels,&order);
}

static inline void StreamDoubleSample(const StreamRowInfo *row,
  const MagickRealType value,void *pixels,const size_t n)
{
  const QuantumInfo
    *quantum_info = row->quantum_info;

  ((double *) pixels)[n]=(double) ((QuantumScale*(double) value)*
    quantum_info->scale+quantum_info->minimum);
}

static inline void StreamDoubleZero(void *pixels,const size_t n)
{
  ((double *) pixels)[n]=0.0;
}

static void StreamDoubleBGRPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, NoStreamExtra, StreamDoubleSample, StreamDoubleZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamDoubleBGRAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, AlphaStreamExtra, StreamDoubleSample,
      StreamDoubleZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamDoubleBGRPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, ZeroStreamExtra, StreamDoubleSample,
      StreamDoubleZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamDoubleIPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamIntensityOrder
    order = { StreamDoubleSample, MagickFalse };

  StreamIntensityPixels(row,p,pixels,&order);
}

static void StreamDoubleRGBPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, NoStreamExtra, StreamDoubleSample,
      StreamDoubleZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamDoubleRGBAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, AlphaStreamExtra, StreamDoubleSample,
      StreamDoubleZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamDoubleRGBPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, ZeroStreamExtra, StreamDoubleSample,
      StreamDoubleZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static inline void StreamFloatSample(const StreamRowInfo *row,
  const MagickRealType value,void *pixels,const size_t n)
{
  const QuantumInfo
    *quantum_info = row->quantum_info;

  ((float *) pixels)[n]=(float) ((QuantumScale*(double) value)*
    quantum_info->scale+quantum_info->minimum);
}

static inline void StreamFloatZero(void *pixels,const size_t n)
{
  ((float *) pixels)[n]=0.0;
}

static void StreamFloatBGRPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, NoStreamExtra, StreamFloatSample, StreamFloatZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamFloatBGRAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, AlphaStreamExtra, StreamFloatSample,
      StreamFloatZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamFloatBGRPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickTrue, ZeroStreamExtra, StreamFloatSample, StreamFloatZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamFloatIPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamIntensityOrder
    order = { StreamFloatSample, MagickFalse };

  StreamIntensityPixels(row,p,pixels,&order);
}

static void StreamFloatRGBPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, NoStreamExtra, StreamFloatSample, StreamFloatZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamFloatRGBAPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, AlphaStreamExtra, StreamFloatSample,
      StreamFloatZero };

  StreamOrderPixels(row,p,pixels,&order);
}

static void StreamFloatRGBPPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamRowOrder
    order = { MagickFalse, ZeroStreamExtra, StreamFloatSample,
      StreamFloatZero };

  StreamOrderPixels(row,p,pixels,&order);
}

#endif
