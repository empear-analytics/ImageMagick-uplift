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
  of CompositeChannelColor: CompositeChannelColorCopyBlack,
  CompositeChannelNodeCopyBlack, CompositeChannelColorCopyGreenToCopyMagenta,
  CompositeChannelColorCopyYellow. composite-image.c includes this header
  only, directly after composite-channel-bumpmap-to-copy-private.h.
*/
#ifndef MAGICKCORE_COMPOSITE_CHANNEL_COPY_BLACK_TO_COPY_YELLOW_PRIVATE_H
#define MAGICKCORE_COMPOSITE_CHANNEL_COPY_BLACK_TO_COPY_YELLOW_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static void CompositeChannelColorCopyBlack(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  Image
    *const source_image = row->source_image;

  const Quantum
    *const p = authentic->p;

  const PixelChannel
    channel = tile->channel;

  if (channel == BlackPixelChannel)
    (*pixel)=(MagickRealType) GetPixelBlack(source_image,p);
}

static void CompositeChannelNodeCopyBlack(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  const CompositeOperator
    compose = row->compose;

  if (compose == CopyBlackCompositeOp)
    {
      CompositeChannelColorCopyBlack(row,authentic,tile,pixel);
      return;
    }
  if (compose > CopyBlackCompositeOp)
    {
      CompositeChannelColorCopyBlueToCopy(row,authentic,tile,pixel);
      return;
    }
  CompositeChannelColorColorize(row,authentic,tile,pixel);
}

static void CompositeChannelColorCopyGreenToCopyMagenta(
  const CompositeRowInputs *row,const CompositePixelInputs *authentic,
  const CompositeChannelInputs *tile,MagickRealType *pixel)
{
  Image
    *const source_image = row->source_image;

  const CompositeOperator
    compose = row->compose;

  const Quantum
    *const p = authentic->p;

  const PixelChannel
    channel = tile->channel;

  const MagickRealType
    Sc = tile->Sc;

  switch (compose)
  {
    case CopyGreenCompositeOp:
    case CopyMagentaCompositeOp:
    {
      if (channel == GreenPixelChannel)
        (*pixel)=(MagickRealType) GetPixelGreen(source_image,p);
      break;
    }
    default:
    {
      (*pixel)=Sc;
      break;
    }
  }
}

static void CompositeChannelColorCopyYellow(const CompositeRowInputs *row,
  const CompositePixelInputs *authentic,const CompositeChannelInputs *tile,
  MagickRealType *pixel)
{
  Image
    *const source_image = row->source_image;

  const Quantum
    *const p = authentic->p;

  const PixelChannel
    channel = tile->channel;

  if (channel == BluePixelChannel)
    (*pixel)=(MagickRealType) GetPixelBlue(source_image,p);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
