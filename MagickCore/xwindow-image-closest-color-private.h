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

  MagickCore private methods of xwindow-image.c: the XBestPixel helpers
  XClosestColor and XQueryColormap; included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_CLOSEST_COLOR_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_CLOSEST_COLOR_PRIVATE_H

static int XClosestColor(const XColor *colors,const unsigned int number_colors,
  XColor *color)
{
  double
    distance,
    min_distance;

  int
    i,
    j;

  PixelInfo
    pixel;

  min_distance=3.0*((double) QuantumRange+1.0)*((double)
    QuantumRange+1.0);
  j=0;
  for (i=0; i < (int) number_colors; i++)
  {
    pixel.red=colors[i].red-(double) color->red;
    distance=pixel.red*pixel.red;
    if (distance > min_distance)
      continue;
    pixel.green=colors[i].green-(double) color->green;
    distance+=pixel.green*pixel.green;
    if (distance > min_distance)
      continue;
    pixel.blue=colors[i].blue-(double) color->blue;
    distance+=pixel.blue*pixel.blue;
    if (distance > min_distance)
      continue;
    min_distance=distance;
    color->pixel=colors[i].pixel;
    j=i;
  }
  return(j);
}

static unsigned int XQueryColormap(Display *display,const Colormap colormap,
  XColor *colors,unsigned int number_colors)
{
  int
    i;

  for (i=0; i < (int) number_colors; i++)
    colors[i].pixel=(size_t) i;
  if (number_colors > 256)
    number_colors=256;
  (void) XQueryColors(display,colormap,colors,(int) number_colors);
  return(number_colors);
}

#endif
