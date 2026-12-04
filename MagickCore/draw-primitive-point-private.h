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

  MagickCore private draw primitive polygon point methods.
*/
#ifndef MAGICKCORE_DRAW_PRIMITIVE_POINT_PRIVATE_H
#define MAGICKCORE_DRAW_PRIMITIVE_POINT_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

typedef struct _ExtentInfo
{
  ssize_t
    x1,
    y1,
    x2,
    y2;
} ExtentInfo;

typedef struct _PolygonPointRow
{
  Image
    *image;

  const DrawInfo
    *draw_info;

  const PrimitiveInfo
    *primitive_info;

  ExtentInfo
    poly_extent;

  ssize_t
    y;

  ExceptionInfo
    *exception;
} PolygonPointRow;

static void DrawPolygonPointRow(const PolygonPointRow *row,ssize_t x,
  Quantum *magick_restrict q)
{
  Image
    *const image = row->image;

  const DrawInfo
    *const draw_info = row->draw_info;

  const PrimitiveInfo
    *const primitive_info = row->primitive_info;

  const ExtentInfo
    poly_extent = row->poly_extent;

  const ssize_t
    y = row->y;

  ExceptionInfo
    *const exception = row->exception;

  PixelInfo
    pixel;

  GetPixelInfo(image,&pixel);
  for ( ; x <= poly_extent.x2; x++)
  {
    if ((x == CastDoubleToSsizeT(ceil(primitive_info->point.x-0.5))) &&
        (y == CastDoubleToSsizeT(ceil(primitive_info->point.y-0.5))))
      {
        const OffsetInfo
          offset = { x-poly_extent.x1, y-poly_extent.y1 };

        GetFillColor(draw_info,&offset,&pixel,exception);
        SetPixelViaPixelInfo(image,&pixel,q);
      }
    q+=(ptrdiff_t) GetPixelChannels(image);
  }
}

typedef struct _PolygonPointFill
{
  Image
    *image;

  const DrawInfo
    *draw_info;

  const PrimitiveInfo
    *primitive_info;

  ExtentInfo
    poly_extent;

  size_t
    number_threads;

  ExceptionInfo
    *exception;
} PolygonPointFill;

static MagickBooleanType DrawPolygonPoints(const PolygonPointFill *point_fill,
  CacheView *image_view,PolygonInfo **magick_restrict polygon_info,
  MagickBooleanType status)
{
  Image
    *const image = point_fill->image;

  const DrawInfo
    *const draw_info = point_fill->draw_info;

  const PrimitiveInfo
    *const primitive_info = point_fill->primitive_info;

  const ExtentInfo
    poly_extent = point_fill->poly_extent;

  const size_t
    number_threads = point_fill->number_threads;

  ExceptionInfo
    *const exception = point_fill->exception;

  ssize_t
    y;

  (void) number_threads;
  /*
    Draw point.
  */
#if defined(MAGICKCORE_OPENMP_SUPPORT)
  #pragma omp parallel for schedule(static) shared(status) \
    num_threads((int) number_threads)
#endif
  for (y=poly_extent.y1; y <= poly_extent.y2; y++)
  {
    ssize_t
      x;

    Quantum
      *magick_restrict q;

    if (status == MagickFalse)
      continue;
    x=poly_extent.x1;
    q=GetCacheViewAuthenticPixels(image_view,x,y,(size_t) (poly_extent.x2-
      x+1),1,exception);
    if (q == (Quantum *) NULL)
      {
        status=MagickFalse;
        continue;
      }
    {
      const PolygonPointRow
        row = { image, draw_info, primitive_info, poly_extent, y,
          exception };

      DrawPolygonPointRow(&row,x,q);
    }
    if (SyncCacheViewAuthenticPixels(image_view,exception) == MagickFalse)
      status=MagickFalse;
  }
  image_view=DestroyCacheView(image_view);
  polygon_info=DestroyPolygonTLS(polygon_info);
  if (draw_info->debug != MagickFalse)
    (void) LogMagickEvent(DrawEvent,GetMagickModule(),
      "    end draw-polygon");
  return(status);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
