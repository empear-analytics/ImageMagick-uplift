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

  MagickCore private methods of stream.c: the row writers for any channel
  map of each storage type, from StreamMapSampleMethod to
  StreamShortMapPixels; included by that file only.
*/
#ifndef MAGICKCORE_STREAM_MAP_PRIVATE_H
#define MAGICKCORE_STREAM_MAP_PRIVATE_H

typedef void
  (*StreamMapSampleMethod)(const StreamRowInfo *,const QuantumType,
    const Quantum *,void *);

typedef struct _StreamMapOrder
{
  size_t
    size;

  StreamMapSampleMethod
    sample;
} StreamMapOrder;

static magick_attribute((__always_inline__)) inline void
  StreamMapPixels(const StreamRowInfo *row,const Quantum *p,void *pixels,
  const StreamMapOrder *order)
{
  const StreamRowInfo
    map_row = *row;

  const Image
    *image = map_row.image;

  const QuantumType
    *quantum_map = map_row.quantum_map;

  const size_t
    length = map_row.length;

  size_t
    n = 0;

  ssize_t
    i,
    x;

  for (x=0; x < (ssize_t) GetImageExtent(image); x++)
  {
    for (i=0; i < (ssize_t) length; i++)
      order->sample(&map_row,quantum_map[i],p,(unsigned char *) pixels+
        order->size*n++);
    p+=(ptrdiff_t) GetPixelChannels(image);
  }
}

static inline void StreamCharMapSample(const StreamRowInfo *row,
  const QuantumType quantum,const Quantum *p,void *pixel)
{
  unsigned char
    *q = (unsigned char *) pixel;

  *q=0;
  StreamCharQuantum(row->image,quantum,p,q);
}

static void StreamCharMapPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamMapOrder
    order = { sizeof(unsigned char), StreamCharMapSample };

  StreamMapPixels(row,p,pixels,&order);
}

static inline void StreamDoubleMapSample(const StreamRowInfo *row,
  const QuantumType quantum,const Quantum *p,void *pixel)
{
  double
    *q = (double *) pixel;

  *q=0;
  StreamDoubleQuantum(row,quantum,p,q);
}

static void StreamDoubleMapPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamMapOrder
    order = { sizeof(double), StreamDoubleMapSample };

  StreamMapPixels(row,p,pixels,&order);
}

static inline void StreamFloatMapSample(const StreamRowInfo *row,
  const QuantumType quantum,const Quantum *p,void *pixel)
{
  float
    *q = (float *) pixel;

  *q=0;
  StreamFloatQuantum(row,quantum,p,q);
}

static void StreamFloatMapPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamMapOrder
    order = { sizeof(float), StreamFloatMapSample };

  StreamMapPixels(row,p,pixels,&order);
}

static inline void StreamLongMapSample(const StreamRowInfo *row,
  const QuantumType quantum,const Quantum *p,void *pixel)
{
  unsigned int
    *q = (unsigned int *) pixel;

  *q=0;
  StreamLongQuantum(row->image,quantum,p,q);
}

static void StreamLongMapPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamMapOrder
    order = { sizeof(unsigned int), StreamLongMapSample };

  StreamMapPixels(row,p,pixels,&order);
}

static inline void StreamLongLongMapSample(const StreamRowInfo *row,
  const QuantumType quantum,const Quantum *p,void *pixel)
{
  MagickSizeType
    *q = (MagickSizeType *) pixel;

  *q=0;
  StreamLongLongQuantum(row->image,quantum,p,q);
}

static void StreamLongLongMapPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamMapOrder
    order = { sizeof(MagickSizeType), StreamLongLongMapSample };

  StreamMapPixels(row,p,pixels,&order);
}

static inline void StreamQuantumMapSample(const StreamRowInfo *row,
  const QuantumType quantum,const Quantum *p,void *pixel)
{
  Quantum
    *q = (Quantum *) pixel;

  *q=(Quantum) 0;
  StreamQuantumQuantum(row->image,quantum,p,q);
}

static void StreamQuantumMapPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamMapOrder
    order = { sizeof(Quantum), StreamQuantumMapSample };

  StreamMapPixels(row,p,pixels,&order);
}

static inline void StreamShortMapSample(const StreamRowInfo *row,
  const QuantumType quantum,const Quantum *p,void *pixel)
{
  unsigned short
    *q = (unsigned short *) pixel;

  *q=0;
  StreamShortQuantum(row->image,quantum,p,q);
}

static void StreamShortMapPixels(const StreamRowInfo *row,const Quantum *p,
  void *pixels)
{
  static const StreamMapOrder
    order = { sizeof(unsigned short), StreamShortMapSample };

  StreamMapPixels(row,p,pixels,&order);
}

#endif
