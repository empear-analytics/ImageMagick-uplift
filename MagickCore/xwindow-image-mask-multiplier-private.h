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

  MagickCore private methods of xwindow-image.c: the XGetMapInfo helper
  XGetMaskMultiplier; included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_MASK_MULTIPLIER_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_MASK_MULTIPLIER_PRIVATE_H

static void XGetMaskMultiplier(const unsigned long visual_mask,
  unsigned long *max,unsigned long *mult)
{
  (*max)=visual_mask;
  (*mult)=(size_t) ((*max) != 0 ? 1 : 0);
  if ((*max) != 0)
    while (((*max) & 0x01) == 0)
    {
      (*max)>>=1;
      (*mult)<<=1;
    }
}

#endif
