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

  MagickCore private text included in place by distribute-cache.c: the body
  of its first #if !defined(MAGICKCORE_HAVE_DISTRIBUTE_CACHE) arm (the
  dpc_receive and dpc_receive_deadline stubs of a build without the
  distributed pixel cache), verbatim. Only builds without it (configure
  --disable-dpc, or no sockets or threads) compile this arm; this is a
  fragment, without an include guard.
*/
static inline MagickOffsetType dpc_receive(SOCKET_TYPE magick_unused(file),
  const MagickSizeType magick_unused(length),
  unsigned char *magick_restrict magick_unused(message))
{
  magick_unreferenced(file);
  magick_unreferenced(length);
  magick_unreferenced(message);
  return(-1);
}

static inline MagickOffsetType dpc_receive_deadline(SOCKET_TYPE
  magick_unused(file),const MagickSizeType magick_unused(length),
  unsigned char *magick_restrict magick_unused(message),
  double magick_unused(deadline))
{
  magick_unreferenced(file);
  magick_unreferenced(length);
  magick_unreferenced(message);
  magick_unreferenced(deadline);
  return(-1);
}
