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

  MagickCore private methods of xwindow-image.c: the LSB pixel row packers,
  from XPackGammaRedHighRow to XPackContinuousMultiByteRowLSB; included by
  that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_LSB_RGBA_ROWS_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_LSB_RGBA_ROWS_PRIVATE_H

static magick_attribute((__always_inline__)) inline unsigned char
  *XPackGammaRedHighRow(const Image *canvas,
  const XPackBitOrder side,const Quantum *p,unsigned char *q)
{
  int
    x;

  for (x=(int) canvas->columns-1; x >= 0; x--)
  {
    *q++=((side == XPackLSBFirst) ?
      ScaleQuantumToChar(XBlueGamma(
        GetPixelBlue(canvas,p))) :
      0);
    *q++=((side == XPackLSBFirst) ?
      ScaleQuantumToChar(XGreenGamma(
        GetPixelGreen(canvas,p))) :
      ScaleQuantumToChar(XRedGamma(
        GetPixelRed(canvas,p))));
    *q++=((side == XPackLSBFirst) ?
      ScaleQuantumToChar(XRedGamma(
        GetPixelRed(canvas,p))) :
      ScaleQuantumToChar(XGreenGamma(
        GetPixelGreen(canvas,p))));
    *q++=((side == XPackLSBFirst) ?
      0 :
      ScaleQuantumToChar(XBlueGamma(
        GetPixelBlue(canvas,p))));
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static inline unsigned char *XPackRedHighRow(const Image *canvas,
  const XPackBitOrder side,const Quantum *p,unsigned char *q)
{
  int
    x;

  for (x=(int) canvas->columns-1; x >= 0; x--)
  {
    *q++=((side == XPackLSBFirst) ?
      ScaleQuantumToChar((Quantum) GetPixelBlue(canvas,p)) :
      0);
    *q++=((side == XPackLSBFirst) ?
      ScaleQuantumToChar((Quantum) GetPixelGreen(canvas,p)) :
      ScaleQuantumToChar((Quantum) GetPixelRed(canvas,p)));
    *q++=((side == XPackLSBFirst) ?
      ScaleQuantumToChar((Quantum) GetPixelRed(canvas,p)) :
      ScaleQuantumToChar((Quantum) GetPixelGreen(canvas,p)));
    *q++=((side == XPackLSBFirst) ?
      0 :
      ScaleQuantumToChar((Quantum) GetPixelBlue(canvas,p)));
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackGammaRGBARowLSB(const Image *canvas,const Quantum *p,
  unsigned char *q)
{
  int
    x;

  for (x=(int) canvas->columns-1; x >= 0; x--)
  {
    *q++=ScaleQuantumToChar(XRedGamma(
      GetPixelRed(canvas,p)));
    *q++=ScaleQuantumToChar(XGreenGamma(
      GetPixelGreen(canvas,p)));
    *q++=ScaleQuantumToChar(XBlueGamma(
      GetPixelBlue(canvas,p)));
    *q++=0;
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackRGBARowLSB(const Image *canvas,const Quantum *p,
  unsigned char *q)
{
  int
    x;

  for (x=(int) canvas->columns-1; x >= 0; x--)
  {
    *q++=ScaleQuantumToChar((Quantum) GetPixelRed(canvas,p));
    *q++=ScaleQuantumToChar((Quantum) GetPixelGreen(canvas,p));
    *q++=ScaleQuantumToChar((Quantum) GetPixelBlue(canvas,p));
    *q++=0;
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackContinuousMultiByteRowLSB(
  const XImageRowSource *source,const unsigned int bytes_per_pixel,
  const Quantum *p,unsigned char *q)
{
  Image
    *const canvas = source->canvas;

  XStandardColormap
    *const map_info = source->map_info;

  int
    k;

  int
    x;

  unsigned long
    pixel;

  for (x=0; x < (int) canvas->columns; x++)
  {
    pixel=XGammaPixel(canvas,map_info,p);
    for (k=0; k < (int) bytes_per_pixel; k++)
    {
      *q++=(unsigned char) (pixel & 0xff);
      pixel>>=8;
    }
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

#endif
