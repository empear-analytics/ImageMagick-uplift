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

  MagickCore private methods of xwindow-image.c: the MSB row packers, from
  IsImmutableAlphaImage to XPackColormapped8BitRowMSB; included by that file
  only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_MSB_RGBA_ROWS_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_MSB_RGBA_ROWS_PRIVATE_H

static inline MagickBooleanType IsImmutableAlphaImage(const XWindowInfo *window,
  const Image *image)
{
  return(((window->immutable != MagickFalse) &&
    (image->storage_class == DirectClass) &&
    (image->alpha_trait != UndefinedPixelTrait)) ? MagickTrue : MagickFalse);
}

static unsigned char *XPackGammaABGRRowMSB(const Image *canvas,const Quantum *p,
  unsigned char *q)
{
  int
    x;

  for (x=(int) canvas->columns-1; x >= 0; x--)
  {
    *q++=0;
    *q++=ScaleQuantumToChar(XBlueGamma(
      GetPixelBlue(canvas,p)));
    *q++=ScaleQuantumToChar(XGreenGamma(
      GetPixelGreen(canvas,p)));
    *q++=ScaleQuantumToChar(XRedGamma(
      GetPixelRed(canvas,p)));
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackABGRRowMSB(const Image *canvas,const Quantum *p,
  unsigned char *q)
{
  int
    x;

  for (x=(int) canvas->columns-1; x >= 0; x--)
  {
    *q++=0;
    *q++=ScaleQuantumToChar((Quantum) GetPixelBlue(canvas,p));
    *q++=ScaleQuantumToChar((Quantum) GetPixelGreen(canvas,p));
    *q++=ScaleQuantumToChar((Quantum) GetPixelRed(canvas,p));
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackColormapped2BitRowMSB(const Image *canvas,
  const unsigned long *pixels,const Quantum *p,unsigned char *q)
{
  int
    x;

  unsigned int
    nibble;

  unsigned long
    pixel;

  nibble=0;
  for (x=0; x < (int) canvas->columns; x++)
  {
    pixel=pixels[(ssize_t)
      GetPixelIndex(canvas,p)] & 0xf;
    switch (nibble)
    {
      case 0:
      {
        *q=(unsigned char) (pixel << 6);
        nibble++;
        break;
      }
      case 1:
      {
        *q|=(unsigned char) (pixel << 4);
        nibble++;
        break;
      }
      case 2:
      {
        *q|=(unsigned char) (pixel << 2);
        nibble++;
        break;
      }
      case 3:
      {
        *q|=(unsigned char) pixel;
        q++;
        nibble=0;
        break;
      }
    }
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

static unsigned char *XPackColormapped8BitRowMSB(const Image *canvas,
  const unsigned long *pixels,const Quantum *p,unsigned char *q)
{
  int
    x;

  unsigned long
    pixel;

  for (x=0; x < (int) canvas->columns; x++)
  {
    pixel=pixels[(ssize_t) GetPixelIndex(canvas,p)];
    *q++=(unsigned char) pixel;
    p+=(ptrdiff_t) GetPixelChannels(canvas);
  }
  return(q);
}

#endif
