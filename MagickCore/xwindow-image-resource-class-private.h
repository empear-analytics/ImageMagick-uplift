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

  MagickCore private methods of xwindow-image.c: the XGetResourceDatabase
  helper XResourceClassCharacter; included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_RESOURCE_CLASS_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_RESOURCE_CLASS_PRIVATE_H

#if defined(X11_APPLICATION_PATH)
static int XResourceClassCharacter(const char *name)
{
  int
    c;

  c=(int) (*name);
  if ((c >= XK_a) && (c <= XK_z))
    c-=(XK_a-XK_A);
  else
    if ((c >= XK_agrave) && (c <= XK_odiaeresis))
      c-=(XK_agrave-XK_Agrave);
    else
      if ((c >= XK_oslash) && (c <= XK_thorn))
        c-=(XK_oslash-XK_Ooblique);
  return(c);
}
#endif

#endif
