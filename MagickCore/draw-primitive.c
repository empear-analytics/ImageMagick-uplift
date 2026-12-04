/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%                         DDDD   RRRR    AAA   W   W                          %
%                         D   D  R   R  A   A  W   W                          %
%                         D   D  RRRR   AAAAA  W W W                          %
%                         D   D  R R    A   A  WW WW                          %
%                         DDDD   R  R   A   A  W   W                          %
%                                                                             %
%        PPPP   RRRR   IIIII  M   M  IIIII  TTTTT  IIIII  V   V  EEEEE        %
%        P   P  R   R    I    MM MM    I      T      I    V   V  E            %
%        PPPP   RRRR     I    M M M    I      T      I    V   V  EEE          %
%        P      R R      I    M   M    I      T      I     V V   E            %
%        P      R  R   IIIII  M   M  IIIII    T    IIIII    V    EEEEE        %
%                                                                             %
%                                                                             %
%                    MagickCore Primitive Drawing Methods                     %
%                                                                             %
%                                                                             %
%                              Software Design                                %
%                                   Cristy                                    %
%                                 July 1998                                   %
%                                                                             %
%                                                                             %
%  Copyright @ 1999 ImageMagick Studio LLC, a non-profit organization         %
%  dedicated to making software imaging solutions freely available.           %
%                                                                             %
%  You may not use this file except in compliance with the License.  You may  %
%  obtain a copy of the License at                                            %
%                                                                             %
%    https://imagemagick.org/license/                                         %
%                                                                             %
%  Unless required by applicable law or agreed to in writing, software        %
%  distributed under the License is distributed on an "AS IS" BASIS,          %
%  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.   %
%  See the License for the specific language governing permissions and        %
%  limitations under the License.                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% Bill Radcliffe of Corbis (www.corbis.com) contributed the polygon
% rendering code based on Paul Heckbert's "Concave Polygon Scan Conversion",
% Graphics Gems, 1990.  Leonard Rosenthal and David Harr of Appligent
% (www.appligent.com) contributed the dash pattern, linecap stroking
% algorithm, and minor rendering improvements.
%
*/

/*
  Include declarations.
*/
#include "MagickCore/studio.h"
#include "MagickCore/annotate.h"
#include "MagickCore/artifact.h"
#include "MagickCore/blob.h"
#include "MagickCore/cache.h"
#include "MagickCore/cache-private.h"
#include "MagickCore/cache-view.h"
#include "MagickCore/channel.h"
#include "MagickCore/color.h"
#include "MagickCore/colorspace-private.h"
#include "MagickCore/composite.h"
#include "MagickCore/composite-private.h"
#include "MagickCore/constitute.h"
#include "MagickCore/constitute-private.h"
#include "MagickCore/draw.h"
#include "MagickCore/draw-private.h"
#include "MagickCore/enhance.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/gem.h"
#include "MagickCore/geometry.h"
#include "MagickCore/image-private.h"
#include "MagickCore/list.h"
#include "MagickCore/log.h"
#include "MagickCore/magick.h"
#include "MagickCore/memory-private.h"
#include "MagickCore/monitor.h"
#include "MagickCore/monitor-private.h"
#include "MagickCore/option.h"
#include "MagickCore/paint.h"
#include "MagickCore/pixel-accessor.h"
#include "MagickCore/property.h"
#include "MagickCore/resample.h"
#include "MagickCore/resample-private.h"
#include "MagickCore/resource_.h"
#include "MagickCore/splay-tree.h"
#include "MagickCore/string_.h"
#include "MagickCore/string-private.h"
#include "MagickCore/thread-private.h"
#include "MagickCore/token.h"
#include "MagickCore/transform-private.h"
#include "MagickCore/utility.h"
#include "MagickCore/draw-core-private.h"
#include "MagickCore/draw-primitive-convert-private.h"
#include "MagickCore/draw-primitive-path-private.h"
#include "MagickCore/draw-primitive-alpha-private.h"
#include "MagickCore/draw-primitive-point-private.h"
#include "MagickCore/draw-primitive-fill-private.h"
#include "MagickCore/draw-primitive-log-private.h"
#include "MagickCore/draw-primitive-render-private.h"

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%   D r a w P r i m i t i v e                                                 %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  DrawPrimitive() draws a primitive (line, rectangle, ellipse) on the image.
%
%  The format of the DrawPrimitive method is:
%
%      MagickBooleanType DrawPrimitive(Image *image,const DrawInfo *draw_info,
%        PrimitiveInfo *primitive_info,ExceptionInfo *exception)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o draw_info: the draw info.
%
%    o primitive_info: Specifies a pointer to a PrimitiveInfo structure.
%
%    o exception: return any errors or warnings in this structure.
%
*/
MagickExport MagickBooleanType DrawPrimitive(Image *image,
  const DrawInfo *draw_info,const PrimitiveInfo *primitive_info,
  ExceptionInfo *exception)
{
  CacheView
    *image_view;

  DrawPrimitiveContext
    context;

  MagickStatusType
    status;

  ssize_t
    x;

  ssize_t
    y;

  if (draw_info->debug != MagickFalse)
    {
      (void) LogMagickEvent(DrawEvent,GetMagickModule(),
        "  begin draw-primitive");
      (void) LogMagickEvent(DrawEvent,GetMagickModule(),
        "    affine: %g,%g,%g,%g,%g,%g",draw_info->affine.sx,
        draw_info->affine.rx,draw_info->affine.ry,draw_info->affine.sy,
        draw_info->affine.tx,draw_info->affine.ty);
    }
  status=MagickTrue;
  if (IsGrayImageWithColor(image,draw_info) != MagickFalse)
    status&=(MagickStatusType) SetImageColorspace(image,sRGBColorspace,
      exception);
  if (draw_info->compliance == SVGCompliance)
    {
      status&=(MagickStatusType) SetImageMask(image,WritePixelMask,
        draw_info->clipping_mask,exception);
      status&=(MagickStatusType) SetImageMask(image,CompositePixelMask,
        draw_info->composite_mask,exception);
    }
  x=CastDoubleToSsizeT(ceil(primitive_info->point.x-0.5));
  y=CastDoubleToSsizeT(ceil(primitive_info->point.y-0.5));
  image_view=AcquireAuthenticCacheView(image,exception);
  context.image=image;
  context.draw_info=draw_info;
  context.primitive_info=primitive_info;
  context.image_view=image_view;
  context.x=x;
  context.y=y;
  context.exception=exception;
  status=DrawPrimitiveByType(&context,status);
  image_view=DestroyCacheView(image_view);
  if (draw_info->compliance == SVGCompliance)
    {
      status&=(MagickStatusType) SetImageMask(image,WritePixelMask,
        (Image *) NULL,exception);
      status&=(MagickStatusType) SetImageMask(image,CompositePixelMask,
        (Image *) NULL,exception);
    }
  if (draw_info->debug != MagickFalse)
    (void) LogMagickEvent(DrawEvent,GetMagickModule(),"  end draw-primitive");
  return(status != 0 ? MagickTrue : MagickFalse);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   D r a w S t r o k e P o l y g o n                                         %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  DrawStrokePolygon() draws a stroked polygon (line, rectangle, ellipse) on
%  the image while respecting the line cap and join attributes.
%
%  The format of the DrawStrokePolygon method is:
%
%      MagickBooleanType DrawStrokePolygon(Image *image,
%        const DrawInfo *draw_info,const PrimitiveInfo *primitive_info)
%
%  A description of each parameter follows:
%
%    o image: the image.
%
%    o draw_info: the draw info.
%
%    o primitive_info: Specifies a pointer to a PrimitiveInfo structure.
%
%
*/

static MagickBooleanType DrawRoundLinecap(Image *image,
  const DrawInfo *draw_info,const PrimitiveInfo *primitive_info,
  ExceptionInfo *exception)
{
  PrimitiveInfo
    linecap[5];

  ssize_t
    i;

  if (primitive_info->coordinates < 1)
    return(MagickFalse);
  for (i=0; i < 4; i++)
    linecap[i]=(*primitive_info);
  linecap[0].coordinates=4;
  linecap[1].point.x+=2.0*MagickEpsilon;
  linecap[2].point.x+=2.0*MagickEpsilon;
  linecap[2].point.y+=2.0*MagickEpsilon;
  linecap[3].point.y+=2.0*MagickEpsilon;
  linecap[4].primitive=UndefinedPrimitive;
  return(DrawPolygonPrimitive(image,draw_info,linecap,exception));
}

typedef struct _StrokeSubpathPaint
{
  Image
    *image;

  const DrawInfo
    *draw_info,
    *clone_info;

  ExceptionInfo
    *exception;
} StrokeSubpathPaint;

static MagickStatusType DrawStrokeSubpathPolygon(
  const StrokeSubpathPaint *paint,const PrimitiveInfo *p)
{
  Image
    *const image = paint->image;

  const DrawInfo
    *const draw_info = paint->draw_info,
    *const clone_info = paint->clone_info;

  ExceptionInfo
    *const exception = paint->exception;

  MagickStatusType
    status;

  PrimitiveInfo
    *stroke_polygon;

  stroke_polygon=TraceStrokePolygon(draw_info,p,exception);
  if (stroke_polygon == (PrimitiveInfo *) NULL)
    return(0);
  status=(MagickStatusType) DrawPolygonPrimitive(image,clone_info,
    stroke_polygon,exception);
  stroke_polygon=(PrimitiveInfo *) RelinquishMagickMemory(stroke_polygon);
  return(status);
}

static MagickStatusType DrawSubpathRoundLinecaps(Image *image,
  const DrawInfo *draw_info,const PrimitiveInfo *p,ExceptionInfo *exception)
{
  MagickBooleanType
    closed_path;

  MagickStatusType
    status;

  const PrimitiveInfo
    *q;

  status=MagickTrue;
  q=p+p->coordinates-1;
  closed_path=p->closed_subpath;
  if ((draw_info->linecap == RoundCap) && (closed_path == MagickFalse))
    {
      status&=(MagickStatusType) DrawRoundLinecap(image,draw_info,p,
        exception);
      status&=(MagickStatusType) DrawRoundLinecap(image,draw_info,q,
        exception);
    }
  return(status);
}

static DrawInfo *CloneStrokeFillInfo(const DrawInfo *draw_info,
  ExceptionInfo *exception)
{
  DrawInfo
    *clone_info;

  clone_info=CloneDrawInfo((ImageInfo *) NULL,draw_info);
  clone_info->fill=draw_info->stroke;
  if (clone_info->fill_pattern != (Image *) NULL)
    clone_info->fill_pattern=DestroyImage(clone_info->fill_pattern);
  if (clone_info->stroke_pattern != (Image *) NULL)
    clone_info->fill_pattern=CloneImage(clone_info->stroke_pattern,0,0,
      MagickTrue,exception);
  clone_info->stroke.alpha=(MagickRealType) TransparentAlpha;
  clone_info->stroke_width=0.0;
  clone_info->fill_rule=NonZeroRule;
  return(clone_info);
}

static MagickBooleanType DrawStrokePolygon(Image *image,
  const DrawInfo *draw_info,const PrimitiveInfo *primitive_info,
  ExceptionInfo *exception)
{
  DrawInfo
    *clone_info;

  MagickStatusType
    status;

  const PrimitiveInfo
    *p;

  StrokeSubpathPaint
    paint;

  /*
    Draw stroked polygon.
  */
  if (draw_info->debug != MagickFalse)
    (void) LogMagickEvent(DrawEvent,GetMagickModule(),
      "    begin draw-stroke-polygon");
  clone_info=CloneStrokeFillInfo(draw_info,exception);
  status=MagickTrue;
  paint.image=image;
  paint.draw_info=draw_info;
  paint.clone_info=clone_info;
  paint.exception=exception;
  for (p=primitive_info; p->primitive != UndefinedPrimitive; p+=(ptrdiff_t) p->coordinates)
  {
    if (p->coordinates == 1)
      continue;
    status&=DrawStrokeSubpathPolygon(&paint,p);
    if (status == 0)
      break;
    status&=DrawSubpathRoundLinecaps(image,draw_info,p,exception);
  }
  clone_info=DestroyDrawInfo(clone_info);
  if (draw_info->debug != MagickFalse)
    (void) LogMagickEvent(DrawEvent,GetMagickModule(),
      "    end draw-stroke-polygon");
  return(status != 0 ? MagickTrue : MagickFalse);
}

#include "MagickCore/draw-primitive-stroke-private.h"

typedef struct _StrokeStartInput
{
  PrimitiveInfo
    *polygon_primitive;

  ssize_t
    n;

  PointInfo
    offset;

  StrokeSegment
    dx,
    dy,
    inverse_slope;
} StrokeStartInput;

static void SetStrokeStartBoxes(const StrokeBoxes *boxes,
  const StrokeStartInput *start)
{
  PointInfo
    *const box_p = boxes->box_p,
    *const box_q = boxes->box_q;

  PrimitiveInfo
    *const polygon_primitive = start->polygon_primitive;

  const ssize_t
    n = start->n;

  const PointInfo
    offset = start->offset;

  const StrokeSegment
    dx = start->dx,
    dy = start->dy,
    inverse_slope = start->inverse_slope;

  if ((dy.p*offset.x-dx.p*offset.y) > 0.0)
    {
      box_p[0].x=polygon_primitive[0].point.x-offset.x;
      box_p[0].y=polygon_primitive[0].point.y-offset.x*inverse_slope.p;
      box_p[1].x=polygon_primitive[n].point.x-offset.x;
      box_p[1].y=polygon_primitive[n].point.y-offset.x*inverse_slope.p;
      box_q[0].x=polygon_primitive[0].point.x+offset.x;
      box_q[0].y=polygon_primitive[0].point.y+offset.x*inverse_slope.p;
      box_q[1].x=polygon_primitive[n].point.x+offset.x;
      box_q[1].y=polygon_primitive[n].point.y+offset.x*inverse_slope.p;
    }
  else
    {
      box_p[0].x=polygon_primitive[0].point.x+offset.x;
      box_p[0].y=polygon_primitive[0].point.y+offset.y;
      box_p[1].x=polygon_primitive[n].point.x+offset.x;
      box_p[1].y=polygon_primitive[n].point.y+offset.y;
      box_q[0].x=polygon_primitive[0].point.x-offset.x;
      box_q[0].y=polygon_primitive[0].point.y-offset.y;
      box_q[1].x=polygon_primitive[n].point.x-offset.x;
      box_q[1].y=polygon_primitive[n].point.y-offset.y;
    }
}

typedef struct _StrokePolygonInput
{
  PrimitiveInfo
    *polygon_primitive;

  PointInfo
    *stroke_p,
    *stroke_q;

  ssize_t
    p,
    q;

  MagickBooleanType
    closed_path;
} StrokePolygonInput;

static void AssembleStrokePolygon(const StrokePolygonInput *assembly,
  PrimitiveInfo *stroke_polygon)
{
  PrimitiveInfo
    *const polygon_primitive = assembly->polygon_primitive;

  PointInfo
    *const stroke_p = assembly->stroke_p,
    *const stroke_q = assembly->stroke_q;

  const ssize_t
    p = assembly->p,
    q = assembly->q;

  const MagickBooleanType
    closed_path = assembly->closed_path;

  ssize_t
    i;

  for (i=0; i < (ssize_t) p; i++)
  {
    stroke_polygon[i]=polygon_primitive[0];
    stroke_polygon[i].point=stroke_p[i];
  }
  if (closed_path != MagickFalse)
    {
      stroke_polygon[i]=polygon_primitive[0];
      stroke_polygon[i].point=stroke_polygon[0].point;
      i++;
    }
  for ( ; i < (ssize_t) (p+q+closed_path); i++)
  {
    stroke_polygon[i]=polygon_primitive[0];
    stroke_polygon[i].point=stroke_q[p+q+closed_path-(i+1)];
  }
  if (closed_path != MagickFalse)
    {
      stroke_polygon[i]=polygon_primitive[0];
      stroke_polygon[i].point=stroke_polygon[p+closed_path].point;
      i++;
    }
  stroke_polygon[i]=polygon_primitive[0];
  stroke_polygon[i].point=stroke_polygon[0].point;
  i++;
  stroke_polygon[i].primitive=UndefinedPrimitive;
  stroke_polygon[0].coordinates=(size_t) (p+q+2*closed_path+1);
}

#define MaxStrokePad  (6*BezierQuantum+360)



static void TraceStrokeJoinQ(const DrawInfo *draw_info,const StrokeBoxes *boxes,
  const StrokeTargets *targets,const double miterlimit)
{
  PointInfo
    *const box_q = boxes->box_q,
    **const stroke_p = targets->stroke_p,
    **const stroke_q = targets->stroke_q;

  ssize_t
    *const p = targets->p,
    *const q = targets->q;

  switch (draw_info->linejoin)
  {
    case BevelJoin:
    {
      (*stroke_q)[(*q)++]=box_q[1];
      (*stroke_q)[(*q)++]=box_q[2];
      (*p)=TraceMiterPointP(boxes,(*stroke_p),(*p),miterlimit);
      break;
    }
    case MiterJoin:
    {
      TraceMiterPoints(boxes,miterlimit,targets);
      break;
    }
    default:
      break;
  }
}

static PrimitiveInfo *ThrowStrokeAllocationFailure(PointInfo *stroke_p,
  PointInfo *stroke_q,PrimitiveInfo *polygon_primitive,
  ExceptionInfo *exception)
{
  stroke_p=(PointInfo *) RelinquishMagickMemory(stroke_p);
  stroke_q=(PointInfo *) RelinquishMagickMemory(stroke_q);
  polygon_primitive=(PrimitiveInfo *)
    RelinquishMagickMemory(polygon_primitive);
  (void) ThrowMagickException(exception,GetMagickModule(),
    ResourceLimitError,"MemoryAllocationFailed","`%s'","");
  return((PrimitiveInfo *) NULL);
}

static PrimitiveInfo *ThrowStrokePathAllocationFailure(
  ExceptionInfo *exception)
{
  (void) ThrowMagickException(exception,GetMagickModule(),
    ResourceLimitError,"MemoryAllocationFailed","`%s'","");
  return((PrimitiveInfo *) NULL);
}

typedef struct _StrokedPolygonInput
{
  PrimitiveInfo
    *polygon_primitive;

  PointInfo
    *stroke_p,
    *stroke_q;

  ssize_t
    p,
    q;

  MagickBooleanType
    closed_path;

  ExceptionInfo
    *exception;
} StrokedPolygonInput;

static PrimitiveInfo *TraceStrokedPolygon(const StrokedPolygonInput *stroked)
{
  PrimitiveInfo
    *polygon_primitive = stroked->polygon_primitive;

  PointInfo
    *stroke_p = stroked->stroke_p,
    *stroke_q = stroked->stroke_q;

  const ssize_t
    p = stroked->p,
    q = stroked->q;

  const MagickBooleanType
    closed_path = stroked->closed_path;

  ExceptionInfo
    *const exception = stroked->exception;

  PrimitiveInfo
    *stroke_polygon;

  /*
    Trace stroked polygon.
  */
  stroke_polygon=(PrimitiveInfo *) AcquireQuantumMemory((size_t)
    (p+q+2L),(size_t) (closed_path+2L)*sizeof(*stroke_polygon));
  if (stroke_polygon == (PrimitiveInfo *) NULL)
    {
      (void) ThrowMagickException(exception,GetMagickModule(),
        ResourceLimitError,"MemoryAllocationFailed","`%s'","");
      stroke_p=(PointInfo *) RelinquishMagickMemory(stroke_p);
      stroke_q=(PointInfo *) RelinquishMagickMemory(stroke_q);
      polygon_primitive=(PrimitiveInfo *) RelinquishMagickMemory(
        polygon_primitive);
      return(stroke_polygon);
    }
  {
    const StrokePolygonInput
      assembly = { polygon_primitive, stroke_p, stroke_q, p, q, closed_path };

    AssembleStrokePolygon(&assembly,stroke_polygon);
  }
  stroke_p=(PointInfo *) RelinquishMagickMemory(stroke_p);
  stroke_q=(PointInfo *) RelinquishMagickMemory(stroke_q);
  polygon_primitive=(PrimitiveInfo *) RelinquishMagickMemory(polygon_primitive);
  return(stroke_polygon);
}

static size_t CopyStrokePath(const DrawInfo *draw_info,
  const PrimitiveInfo *primitive_info,PrimitiveInfo *polygon_primitive,
  size_t number_vertices)
{
  MagickBooleanType
    closed_path;

  PointInfo
    offset;

  (void) memcpy(polygon_primitive,primitive_info,(size_t) number_vertices*
    sizeof(*polygon_primitive));
  offset.x=primitive_info[number_vertices-1].point.x-primitive_info[0].point.x;
  offset.y=primitive_info[number_vertices-1].point.y-primitive_info[0].point.y;
  closed_path=(fabs(offset.x) < MagickEpsilon) &&
    (fabs(offset.y) < MagickEpsilon) ? MagickTrue : MagickFalse;
  if (IsRoundStrokeJoin(draw_info,closed_path) != MagickFalse)
    {
      polygon_primitive[number_vertices]=primitive_info[1];
      number_vertices++;
    }
  polygon_primitive[number_vertices].primitive=UndefinedPrimitive;
  return(number_vertices);
}

static void ShiftStrokeBoxes(const StrokeBoxes *boxes)
{
  PointInfo
    *const box_p = boxes->box_p,
    *const box_q = boxes->box_q;

  box_p[0]=box_p[2];
  box_p[1]=box_p[3];
  box_q[0]=box_q[2];
  box_q[1]=box_q[3];
}

typedef struct _StrokeArcInput
{
  PointInfo
    center;

  StrokeSegment
    theta;

  double
    mid;

  size_t
    arc_segments;
} StrokeArcInput;

static void TraceRoundJoinArcQ(const StrokeBoxes *boxes,
  const StrokeArcInput *round,const StrokeTargets *targets)
{
  PointInfo
    *const box_q = boxes->box_q,
    **const stroke_q = targets->stroke_q;

  ssize_t
    *const q = targets->q;

  const PointInfo
    center = round->center;

  const StrokeSegment
    theta = round->theta;

  const double
    mid = round->mid;

  const size_t
    arc_segments = round->arc_segments;

  StrokeArc
    arc;

  (*stroke_q)[(*q)].x=box_q[1].x;
  (*stroke_q)[(*q)].y=box_q[1].y;
  (*q)++;
  arc.center=center;
  arc.theta=theta;
  arc.mid=mid;
  arc.arc_segments=arc_segments;
  TraceArcPoints(&arc,targets->stroke_q,targets->q);
  (*stroke_q)[(*q)++]=box_q[2];
}

static void AcquireStrokePaths(size_t extent_p,size_t extent_q,
  PointInfo **stroke_p,PointInfo **stroke_q)
{
  *stroke_p=(PointInfo *) AcquireQuantumMemory((size_t) extent_p+MaxStrokePad,
    sizeof(*(*stroke_p)));
  *stroke_q=(PointInfo *) AcquireQuantumMemory((size_t) extent_q+MaxStrokePad,
    sizeof(*(*stroke_q)));
}

typedef struct _StrokeVertexState
{
  StrokeSegment
    *dx,
    *dy,
    *inverse_slope,
    *slope;

  double
    *mid;

  const StrokeBoxes
    *boxes;

  PrimitiveInfo
    **polygon_primitive;

  ssize_t
    *i,
    *n;

  PointInfo
    *center;

  StrokeSegment
    *theta;

  size_t
    *arc_segments;
} StrokeVertexState;

static void ComputeStrokeSegment(const StrokeVertexState *state)
{
  const StrokeSegment
    dx = (*state->dx),
    dy = (*state->dy);

  StrokeSegment
    inverse_slope = (*state->inverse_slope),
    slope = (*state->slope);

  const double
    mid = (*state->mid);

  const StrokeBoxes
    boxes = (*state->boxes);

  PrimitiveInfo
    *const polygon_primitive = (*state->polygon_primitive);

  const ssize_t
    i = (*state->i),
    n = (*state->n);

  PointInfo
    offset;

  GetStrokeSlope(dx.q,dy.q,&slope.q,&inverse_slope.q);
  offset.x=sqrt((double) (mid*mid/(inverse_slope.q*inverse_slope.q+1.0)));
  offset.y=(double) (offset.x*inverse_slope.q);
  {
    const StrokeSegmentInput
      segment = { polygon_primitive, n, i, offset, dx, dy };

    SetStrokeSegmentBoxes(&boxes,&segment);
  }
  SetStrokeIntersections(&boxes,slope);
  (*state->inverse_slope)=inverse_slope;
  (*state->slope)=slope;
}

static void ShiftStrokeSegment(const StrokeVertexState *state)
{
  StrokeSegment
    dx = (*state->dx),
    dy = (*state->dy),
    inverse_slope = (*state->inverse_slope),
    slope = (*state->slope);

  const StrokeBoxes
    boxes = (*state->boxes);

  const ssize_t
    i = (*state->i);

  ssize_t
    n = (*state->n);

  slope.p=slope.q;
  inverse_slope.p=inverse_slope.q;
  ShiftStrokeBoxes(&boxes);
  dx.p=dx.q;
  dy.p=dy.q;
  n=i;
  (*state->dx)=dx;
  (*state->dy)=dy;
  (*state->inverse_slope)=inverse_slope;
  (*state->slope)=slope;
  (*state->n)=n;
}

static void ComputeRoundJoinArcQ(const StrokeVertexState *state)
{
  const double
    mid = (*state->mid);

  PointInfo
    *const box_q = state->boxes->box_q;

  PrimitiveInfo
    *const polygon_primitive = (*state->polygon_primitive);

  const ssize_t
    n = (*state->n);

  PointInfo
    center;

  StrokeSegment
    theta;

  size_t
    arc_segments;

  center=polygon_primitive[n].point;
  theta.p=atan2(box_q[1].y-center.y,box_q[1].x-center.x);
  theta.q=atan2(box_q[2].y-center.y,box_q[2].x-center.x);
  WrapThetaQ(&theta);
  arc_segments=(size_t) CastDoubleToSsizeT(ceil((double) ((theta.q-
    theta.p)/(2.0*sqrt(MagickSafeReciprocal(mid))))));
  (*state->center)=center;
  (*state->theta)=theta;
  (*state->arc_segments)=arc_segments;
}

typedef struct _StrokePathExtent
{
  PointInfo
    **stroke_p,
    **stroke_q;

  ssize_t
    *p,
    *q;

  size_t
    *extent_p,
    *extent_q;

  PrimitiveInfo
    **polygon_primitive;

  ExceptionInfo
    *exception;
} StrokePathExtent;

static void ExtendStrokePath(PointInfo **stroke,size_t *extent,
  const ssize_t n,const size_t pad)
{
  if ((pad) > MaxBezierCoordinates)
    (*stroke)=(PointInfo *) RelinquishMagickMemory((*stroke));
  else
    if ((n+(ptrdiff_t) (pad)) >= (ssize_t) (*extent))
      {
        if (~(*extent) < (pad))
          (*stroke)=(PointInfo *) RelinquishMagickMemory((*stroke));
        else
          {
            (*extent)+=(pad);
            (*stroke)=(PointInfo *) ResizeQuantumMemory((*stroke),(*extent)+
              MaxStrokePad,sizeof(*(*stroke)));
          }
      }
}

static MagickBooleanType ExtendStrokePaths(const StrokePathExtent *paths,
  const size_t pad_p,const size_t pad_q)
{
  ExtendStrokePath(paths->stroke_p,paths->extent_p,(*paths->p),pad_p);
  ExtendStrokePath(paths->stroke_q,paths->extent_q,(*paths->q),pad_q);
  if (((*paths->stroke_p) == (PointInfo *) NULL) ||
      ((*paths->stroke_q) == (PointInfo *) NULL))
    {
      if ((*paths->stroke_p) != (PointInfo *) NULL)
        (*paths->stroke_p)=(PointInfo *) RelinquishMagickMemory(
          (*paths->stroke_p));
      if ((*paths->stroke_q) != (PointInfo *) NULL)
        (*paths->stroke_q)=(PointInfo *) RelinquishMagickMemory(
          (*paths->stroke_q));
      (*paths->polygon_primitive)=(PrimitiveInfo *)
        RelinquishMagickMemory((*paths->polygon_primitive));
      (void) ThrowMagickException(paths->exception,GetMagickModule(),
        ResourceLimitError,"MemoryAllocationFailed","`%s'","");
      return(MagickFalse);
    }
  return(MagickTrue);
}

typedef struct _StrokeJoinStep
{
  const DrawInfo
    *draw_info;

  const StrokeVertexState
    *state;

  const StrokeTargets
    *targets;

  const StrokePathExtent
    *paths;

  double
    miterlimit;
} StrokeJoinStep;

static MagickBooleanType TraceRoundJoinQ(const StrokeJoinStep *step)
{
  const StrokeVertexState
    *const state = step->state;

  const StrokeBoxes
    *const boxes = state->boxes;

  const StrokeTargets
    *const targets = step->targets;

  PointInfo
    **const stroke_p = targets->stroke_p;

  ssize_t
    *const p = targets->p;

  const double
    miterlimit = step->miterlimit;

  (*p)=TraceMiterPointP(boxes,(*stroke_p),(*p),miterlimit);
  ComputeRoundJoinArcQ(state);
  DisableMSCWarning(4127)
  if (ExtendStrokePaths(step->paths,MaxStrokePad,(*state->arc_segments)+
        MaxStrokePad) == MagickFalse)
    return(MagickFalse);
  RestoreMSCWarning
  {
    const StrokeArcInput
      round = { (*state->center), (*state->theta), (*state->mid),
        (*state->arc_segments) };

    TraceRoundJoinArcQ(boxes,&round,targets);
  }
  return(MagickTrue);
}

static MagickBooleanType TraceRoundJoinP(const StrokeJoinStep *step)
{
  const StrokeVertexState
    *const state = step->state;

  const StrokeTargets
    *const targets = step->targets;

  PointInfo
    *const box_p = state->boxes->box_p,
    **const stroke_p = targets->stroke_p,
    **const stroke_q = targets->stroke_q;

  ssize_t
    *const p = targets->p,
    *const q = targets->q;

  const double
    mid = (*state->mid),
    miterlimit = step->miterlimit;

  PointInfo
    center;

  StrokeSegment
    theta;

  size_t
    arc_segments;

  StrokeArc
    arc;

  (*q)=TraceMiterPointQ(state->boxes,(*stroke_q),(*q),miterlimit);
  center=(*state->polygon_primitive)[(*state->n)].point;
  theta.p=atan2(box_p[1].y-center.y,box_p[1].x-center.x);
  theta.q=atan2(box_p[2].y-center.y,box_p[2].x-center.x);
  WrapThetaP(&theta);
  arc_segments=(size_t) CastDoubleToSsizeT(ceil((double) ((theta.p-
    theta.q)/(2.0*sqrt((double) (MagickSafeReciprocal(mid)))))));
  DisableMSCWarning(4127)
  if (ExtendStrokePaths(step->paths,arc_segments+MaxStrokePad,
        MaxStrokePad) == MagickFalse)
    return(MagickFalse);
  RestoreMSCWarning
  (*stroke_p)[(*p)++]=box_p[1];
  arc.center=center;
  arc.theta=theta;
  arc.mid=mid;
  arc.arc_segments=arc_segments;
  TraceArcPoints(&arc,targets->stroke_p,targets->p);
  (*stroke_p)[(*p)++]=box_p[2];
  return(MagickTrue);
}

static MagickBooleanType TraceStrokeTurnQ(const StrokeJoinStep *step)
{
  switch (step->draw_info->linejoin)
  {
    default:
    {
      TraceStrokeJoinQ(step->draw_info,step->state->boxes,step->targets,
        step->miterlimit);
      break;
    }
    case RoundJoin:
      return(TraceRoundJoinQ(step));
  }
  return(MagickTrue);
}

static MagickBooleanType TraceStrokeTurnP(const StrokeJoinStep *step)
{
  const StrokeBoxes
    *const boxes = step->state->boxes;

  const StrokeTargets
    *const targets = step->targets;

  PointInfo
    *const box_p = boxes->box_p,
    **const stroke_p = targets->stroke_p,
    **const stroke_q = targets->stroke_q;

  ssize_t
    *const p = targets->p,
    *const q = targets->q;

  const double
    miterlimit = step->miterlimit;

  switch (step->draw_info->linejoin)
  {
    case BevelJoin:
    {
      (*stroke_p)[(*p)++]=box_p[1];
      (*stroke_p)[(*p)++]=box_p[2];
      (*q)=TraceMiterPointQ(boxes,(*stroke_q),(*q),miterlimit);
      break;
    }
    case MiterJoin:
    {
      TraceMiterPoints(boxes,miterlimit,targets);
      break;
    }
    case RoundJoin:
      return(TraceRoundJoinP(step));
    default:
      break;
  }
  return(MagickTrue);
}

static MagickBooleanType TraceStrokeJoin(const StrokeJoinStep *step)
{
  const StrokeSegment
    dx = (*step->state->dx),
    dy = (*step->state->dy);

  double
    dot_product;

  dot_product=dx.q*dy.p-dx.p*dy.q;
  if (dot_product <= 0.0)
    return(TraceStrokeTurnQ(step));
  return(TraceStrokeTurnP(step));
}

typedef struct _StrokeJoinInput
{
  const DrawInfo
    *draw_info;

  const StrokeBoxes
    *boxes;

  const StrokeTargets
    *targets;

  const StrokePathExtent
    *paths;

  PrimitiveInfo
    *polygon_primitive;

  size_t
    number_vertices;

  ssize_t
    n;

  StrokeSegment
    dx,
    dy,
    inverse_slope,
    slope;

  double
    mid,
    miterlimit;
} StrokeJoinInput;

static MagickBooleanType TraceStrokeJoins(const StrokeJoinInput *joins)
{
  const DrawInfo
    *const draw_info = joins->draw_info;

  const StrokeBoxes
    *const boxes = joins->boxes;

  const StrokeTargets
    *const targets = joins->targets;

  const StrokePathExtent
    *const paths = joins->paths;

  PrimitiveInfo
    *polygon_primitive = joins->polygon_primitive;

  const size_t
    number_vertices = joins->number_vertices;

  double
    dot_product,
    mid = joins->mid;

  const double
    miterlimit = joins->miterlimit;

  PointInfo
    center;

  ssize_t
    i,
    n = joins->n;

  size_t
    arc_segments;

  StrokeSegment
    dx = joins->dx,
    dy = joins->dy,
    inverse_slope = joins->inverse_slope,
    slope = joins->slope,
    theta = {0.0, 0.0};

  const StrokeVertexState
    vertex_state = { &dx, &dy, &inverse_slope, &slope, &mid, boxes,
      &polygon_primitive, &i, &n, &center, &theta, &arc_segments };

  const StrokeJoinStep
    step = { draw_info, &vertex_state, targets, paths, miterlimit };

  /*
    Create strokes for the line join attribute: bevel, miter, round.
  */
  (*targets->p)=0;
  (*targets->q)=0;
  (*targets->stroke_q)[(*targets->p)++]=boxes->box_q[0];
  (*targets->stroke_p)[(*targets->q)++]=boxes->box_p[0];
  for (i=(ssize_t) n+1; i < (ssize_t) number_vertices; i++)
  {
    /*
      Compute the slope for this line segment, q.
    */
    dx.q=polygon_primitive[i].point.x-polygon_primitive[n].point.x;
    dy.q=polygon_primitive[i].point.y-polygon_primitive[n].point.y;
    dot_product=dx.q*dx.q+dy.q*dy.q;
    if (dot_product < 0.25)
      continue;
    ComputeStrokeSegment(&vertex_state);
    DisableMSCWarning(4127)
    if (ExtendStrokePaths(paths,MaxStrokePad,MaxStrokePad) == MagickFalse)
      return(MagickFalse);
    RestoreMSCWarning
    if (TraceStrokeJoin(&step) == MagickFalse)
      return(MagickFalse);
    ShiftStrokeSegment(&vertex_state);
  }
  (*targets->stroke_p)[(*targets->p)++]=boxes->box_p[1];
  (*targets->stroke_q)[(*targets->q)++]=boxes->box_q[1];
  return(MagickTrue);
}

typedef struct _StrokeOutlineInput
{
  const DrawInfo
    *draw_info;

  PrimitiveInfo
    *polygon_primitive;

  size_t
    number_vertices;

  MagickBooleanType
    closed_path;

  ssize_t
    n;

  StrokeSegment
    dx,
    dy;

  ExceptionInfo
    *exception;
} StrokeOutlineInput;

static PrimitiveInfo *TraceStrokeOutline(const StrokeOutlineInput *outline)
{
  const DrawInfo
    *const draw_info = outline->draw_info;

  PrimitiveInfo
    *polygon_primitive = outline->polygon_primitive;

  const size_t
    number_vertices = outline->number_vertices;

  const MagickBooleanType
    closed_path = outline->closed_path;

  ExceptionInfo
    *const exception = outline->exception;

  const ssize_t
    n = outline->n;

  double
    mid,
    miterlimit;

  PointInfo
    box_p[5],
    box_q[5],
    offset,
    *stroke_p,
    *stroke_q;

  const StrokeBoxes
    boxes = { box_p, box_q };

  size_t
    extent_p,
    extent_q;

  ssize_t
    p,
    q;

  const StrokeSegment
    dx = outline->dx,
    dy = outline->dy;

  StrokeSegment
    inverse_slope = {0.0, 0.0},
    slope = {0.0, 0.0};

  const StrokeTargets
    targets = { &stroke_p, &stroke_q, &p, &q };

  const StrokePathExtent
    paths = { &stroke_p, &stroke_q, &p, &q, &extent_p, &extent_q,
      &polygon_primitive, exception };

  extent_p=2*number_vertices;
  extent_q=2*number_vertices;
  AcquireStrokePaths(extent_p,extent_q,&stroke_p,&stroke_q);
  if ((stroke_p == (PointInfo *) NULL) || (stroke_q == (PointInfo *) NULL))
    return(ThrowStrokeAllocationFailure(stroke_p,stroke_q,polygon_primitive,
      exception));
  GetStrokeSlope(dx.p,dy.p,&slope.p,&inverse_slope.p);
  mid=ExpandAffine(&draw_info->affine)*draw_info->stroke_width/2.0;
  miterlimit=(double) (draw_info->miterlimit*draw_info->miterlimit*mid*mid);
  if ((draw_info->linecap == SquareCap) && (closed_path == MagickFalse))
    (void) TraceSquareLinecap(polygon_primitive,number_vertices,mid);
  offset.x=sqrt((double) (mid*mid/(inverse_slope.p*inverse_slope.p+1.0)));
  offset.y=(double) (offset.x*inverse_slope.p);
  {
    const StrokeStartInput
      start = { polygon_primitive, n, offset, dx, dy, inverse_slope };

    SetStrokeStartBoxes(&boxes,&start);
  }
  {
    const StrokeJoinInput
      joins = { draw_info, &boxes, &targets, &paths, polygon_primitive,
        number_vertices, n, dx, dy, inverse_slope, slope, mid, miterlimit };

    if (TraceStrokeJoins(&joins) == MagickFalse)
      return((PrimitiveInfo *) NULL);
  }
  {
    const StrokedPolygonInput
      stroked = { polygon_primitive, stroke_p, stroke_q, p, q, closed_path,
        exception };

    return(TraceStrokedPolygon(&stroked));
  }
}

static PrimitiveInfo *TraceStrokePolygon(const DrawInfo *draw_info,
  const PrimitiveInfo *primitive_info,ExceptionInfo *exception)
{
  MagickBooleanType
    closed_path;

  PrimitiveInfo
    *polygon_primitive,
    *returned;

  size_t
    number_vertices;

  ssize_t
    n;

  StrokeSegment
    dx = {0.0, 0.0},
    dy = {0.0, 0.0};

  /*
    Allocate paths.
  */
  number_vertices=primitive_info->coordinates;
  polygon_primitive=(PrimitiveInfo *) AcquireQuantumMemory((size_t)
    number_vertices+2UL,sizeof(*polygon_primitive));
  if (polygon_primitive == (PrimitiveInfo *) NULL)
    return(ThrowStrokePathAllocationFailure(exception));
  number_vertices=CopyStrokePath(draw_info,primitive_info,polygon_primitive,
    number_vertices);
  /*
    Compute the slope for the first line segment, p.
  */
  closed_path=primitive_info[0].closed_subpath;
  {
    const StrokeFirstInput
      first = { polygon_primitive, number_vertices };

    FindStrokeFirstSegment(&first,&dx,&dy,&n);
  }
  {
    const StrokeSubpathInput
      subpath = { draw_info, polygon_primitive, number_vertices, closed_path };

    if (TraceZeroLengthSubpath(&subpath,&n,&returned) != MagickFalse)
      return(returned);
  }
  {
    const StrokeOutlineInput
      outline = { draw_info, polygon_primitive, number_vertices, closed_path,
        n, dx, dy, exception };

    return(TraceStrokeOutline(&outline));
  }
}
