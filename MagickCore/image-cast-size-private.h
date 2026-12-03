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

  MagickCore image private methods, CastDoubleToPtrdiffT to
  CastDoubleToSsizeT. Only image-private.h includes it.
*/
#ifndef MAGICKCORE_IMAGE_CAST_SIZE_PRIVATE_H
#define MAGICKCORE_IMAGE_CAST_SIZE_PRIVATE_H

static inline ptrdiff_t CastDoubleToPtrdiffT(const double x)
{
  double
    value;

  if (IsNaN(x) != 0)
    {
      errno=ERANGE;
      return(0);
    }
  value=(x < 0.0) ? ceil(x) : floor(x);
  if (value < ((double) MAGICK_PTRDIFF_MIN))
    {
      errno=ERANGE;
      return(MAGICK_PTRDIFF_MIN);
    }
  if (value >= ((double) MAGICK_PTRDIFF_MAX))
    {
      errno=ERANGE;
      return(MAGICK_PTRDIFF_MAX);
    }
  return((ptrdiff_t) value);
}

static inline size_t CastDoubleToSizeT(const double x)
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
  if (value >= ((double) MAGICK_SIZE_MAX))
    {
      errno=ERANGE;
      return(MAGICK_SIZE_MAX);
    }
  return((size_t) value);
}

static inline ssize_t CastDoubleToSsizeT(const double x)
{
  double
    value;

  if (IsNaN(x) != 0)
    {
      errno=ERANGE;
      return(0);
    }
  value=(x < 0.0) ? ceil(x) : floor(x);
  if (value < ((double) MAGICK_SSIZE_MIN))
    {
      errno=ERANGE;
      return((ssize_t) MAGICK_SSIZE_MIN);
    }
  if (value >= ((double) MAGICK_SSIZE_MAX))
    {
      errno=ERANGE;
      return((ssize_t) MAGICK_SSIZE_MAX);
    }
  return((ssize_t) value);
}

#endif
