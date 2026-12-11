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

  MagickCore private composite channel color methods, part of the pivot tree
  of CompositeChannelColor: CompositeChannelColorCopyRed,
  CompositeChannelNodeCopyRed, CompositeChannelNodeCopyAlpha.
  composite-image.c includes this header only, directly after
  composite-channel-copy-black-to-copy-yellow-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_COPY_RED_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_COPY_RED_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorCopyRed(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  Image
    *const source_image = row->source_image;

  const Quantum
    *const p = authentic->p;

  const PixelChannel
    channel = tile->channel;

  if (channel == RedPixelChannel)
    (*pixel)=(MagickRealType) GetPixelRed(source_image,p);
}

static void CompositeChannelNodeCopyRed(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose > CopyRedCompositeOp)
    {
      CompositeChannelColorCopyYellow(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorCopyRed(row,authentic,tile,pixel);
}

static void CompositeChannelNodeCopyAlpha(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == CopyAlphaCompositeOp)
    {
      (*pixel)=tile->Dc;
      return;
    }
  if (compose > CopyAlphaCompositeOp)
    {
      CompositeChannelNodeCopyRed(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorCopyGreenToCopyMagenta(row,authentic,tile,pixel);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
