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

  MagickCore image private methods, CastDoubleToUChar to
  CastDoubleToUShort. Only image-private.h includes it.
*/
#ifndef MAGICKCORE_IMAGE_CAST_NARROW_PRIVATE_H
#define MAGICKCORE_IMAGE_CAST_NARROW_PRIVATE_H

static inline unsigned char CastDoubleToUChar(const double x)
{
  double
    value;

  if (IsNaN(x) != 0)
    {
      errno=ERANGE;
      return(0);
    }
  value=(x < 0.0) ? ceil(x) : floor(x);
  if (value < 0.0)
    {
      errno=ERANGE;
      return(0);
    }
  if (value >= ((double) MAGICK_UCHAR_MAX))
    {
      errno=ERANGE;
      return(MAGICK_UCHAR_MAX);
    }
  return((unsigned char) value);
}

static inline unsigned int CastDoubleToUInt(const double x)
{
  double
    value;

  if (IsNaN(x) != 0)
    {
      errno=ERANGE;
      return(0);
    }
  value=(x < 0.0) ? ceil(x) : floor(x);
  if (value < 0.0)
    {
      errno=ERANGE;
      return(0);
    }
  if (value >= ((double) MAGICK_UINT_MAX))
    {
      errno=ERANGE;
      return(MAGICK_UINT_MAX);
    }
  return((unsigned int) value);
}

static inline unsigned short CastDoubleToUShort(const double x)
{
  double
    value;

  if (IsNaN(x) != 0)
    {
      errno=ERANGE;
      return(0);
    }
  value=(x < 0.0) ? ceil(x) : floor(x);
  if (value < 0.0)
    {
      errno=ERANGE;
      return(0);
    }
  if (value >= ((double) MAGICK_USHORT_MAX))
    {
      errno=ERANGE;
      return(MAGICK_USHORT_MAX);
    }
  return((unsigned short) value);
}

#endif
