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

  MagickCore private draw primitive stroke outline methods.
*/
#ifndef MAGICKCORE_DRAW_PRIMITIVE_STROKE_PRIVATE_H
#define MAGICKCORE_DRAW_PRIMITIVE_STROKE_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static ssize_t FindLinecapStartVertex(const PrimitiveInfo *primitive_info,
  const size_t number_vertices,double *dx,double *dy)
{
  ssize_t
    i;

  for (i=1; i < (ssize_t) number_vertices; i++)
  {
    (*dx)=primitive_info[0].point.x-primitive_info[i].point.x;
    (*dy)=primitive_info[0].point.y-primitive_info[i].point.y;
    if ((fabs((double) (*dx)) >= MagickEpsilon) ||
        (fabs((double) (*dy)) >= MagickEpsilon))
      break;
  }
  return(i);
}

static MagickBooleanType TraceSquareLinecap(PrimitiveInfo *primitive_info,
  const size_t number_vertices,const double offset)
{
  double
    distance;

  double
    dx,
    dy;

  ssize_t
    i;

  ssize_t
    j;

  dx=0.0;
  dy=0.0;
  i=FindLinecapStartVertex(primitive_info,number_vertices,&dx,&dy);
  if (i == (ssize_t) number_vertices)
    i=(ssize_t) number_vertices-1L;
  distance=hypot((double) dx,(double) dy);
  primitive_info[0].point.x=(double) (primitive_info[i].point.x+
    dx*(distance+offset)/distance);
  primitive_info[0].point.y=(double) (primitive_info[i].point.y+
    dy*(distance+offset)/distance);
  for (j=(ssize_t) number_vertices-2; j >= 0;  j--)
  {
    dx=primitive_info[number_vertices-1].point.x-primitive_info[j].point.x;
    dy=primitive_info[number_vertices-1].point.y-primitive_info[j].point.y;
    if ((fabs((double) dx) >= MagickEpsilon) ||
        (fabs((double) dy) >= MagickEpsilon))
      break;
  }
  distance=hypot((double) dx,(double) dy);
  primitive_info[number_vertices-1].point.x=(double) (primitive_info[j].point.x+
    dx*(distance+offset)/distance);
  primitive_info[number_vertices-1].point.y=(double) (primitive_info[j].point.y+
    dy*(distance+offset)/distance);
  return(MagickTrue);
}

static inline MagickBooleanType IsRoundStrokeJoin(const DrawInfo *draw_info,
  const MagickBooleanType closed_path)
{
  return(((draw_info->linejoin == RoundJoin) ||
    ((draw_info->linejoin == MiterJoin) &&
    (closed_path != MagickFalse))) ? MagickTrue : MagickFalse);
}

static void GetEpsilonSlope(const double dx,const double dy,double *slope)
{
  if (dx >= 0.0)
    *slope=dy < 0.0 ? -1.0/MagickEpsilon : 1.0/MagickEpsilon;
  else
    *slope=dy < 0.0 ? 1.0/MagickEpsilon : -1.0/MagickEpsilon;
}

static void GetStrokeSlope(const double dx,const double dy,double *slope,
  double *inverse_slope)
{
  *slope=0.0;
  *inverse_slope=0.0;
  if (fabs(dx) < MagickEpsilon)
    GetEpsilonSlope(dx,dy,slope);
  else
    if (fabs(dy) < MagickEpsilon)
      GetEpsilonSlope(dy,dx,inverse_slope);
    else
      {
        *slope=dy/dx;
        *inverse_slope=(-1.0*MagickSafeReciprocal(*slope));
      }
}

typedef struct _StrokeBoxes
{
  PointInfo
    *box_p,
    *box_q;
} StrokeBoxes;

typedef enum
{
  PMiterPointSide,
  QMiterPointSide
} MiterPointSide;

typedef struct _MiterPoint
{
  const StrokeBoxes
    *boxes;

  MiterPointSide
    side;
} MiterPoint;

static inline ssize_t TraceMiterPoint(const MiterPoint *miter,
  PointInfo *stroke,ssize_t offset,const double miterlimit)
{
  const StrokeBoxes
    *const boxes = miter->boxes;

  const MiterPointSide
    side = miter->side;

  PointInfo
    *const box_p = boxes->box_p,
    *const box_q = boxes->box_q,
    *const box = side == PMiterPointSide ? box_p : box_q;

  double
    dot_product;

  dot_product=(box_q[4].x-box_p[4].x)*(box_q[4].x-box_p[4].x)+
    (box_q[4].y-box_p[4].y)*(box_q[4].y-box_p[4].y);
  if (dot_product <= miterlimit)
    stroke[offset++]=box[4];
  else
    {
      stroke[offset++]=box[1];
      stroke[offset++]=box[2];
    }
  return(offset);
}

static ssize_t TraceMiterPointP(const StrokeBoxes *boxes,PointInfo *stroke_p,
  ssize_t p,const double miterlimit)
{
  const MiterPoint
    miter = { boxes, PMiterPointSide };

  return(TraceMiterPoint(&miter,stroke_p,p,miterlimit));
}

static ssize_t TraceMiterPointQ(const StrokeBoxes *boxes,PointInfo *stroke_q,
  ssize_t q,const double miterlimit)
{
  const MiterPoint
    miter = { boxes, QMiterPointSide };

  return(TraceMiterPoint(&miter,stroke_q,q,miterlimit));
}

typedef struct _StrokeTargets
{
  PointInfo
    **stroke_p,
    **stroke_q;

  ssize_t
    *p,
    *q;
} StrokeTargets;

static void TraceMiterPoints(const StrokeBoxes *boxes,const double miterlimit,
  const StrokeTargets *targets)
{
  PointInfo
    *const box_p = boxes->box_p,
    *const box_q = boxes->box_q,
    **const stroke_p = targets->stroke_p,
    **const stroke_q = targets->stroke_q;

  double
    dot_product;

  ssize_t
    *const p = targets->p,
    *const q = targets->q;

          dot_product=(box_q[4].x-box_p[4].x)*(box_q[4].x-box_p[4].x)+
            (box_q[4].y-box_p[4].y)*(box_q[4].y-box_p[4].y);
          if (dot_product <= miterlimit)
            {
              (*stroke_q)[(*q)++]=box_q[4];
              (*stroke_p)[(*p)++]=box_p[4];
            }
          else
            {
              (*stroke_q)[(*q)++]=box_q[1];
              (*stroke_q)[(*q)++]=box_q[2];
              (*stroke_p)[(*p)++]=box_p[1];
              (*stroke_p)[(*p)++]=box_p[2];
            }
}

typedef struct _StrokeSegment
{
  double
    p,
    q;
} StrokeSegment;

static void WrapThetaQ(StrokeSegment *theta)
{
  if ((*theta).q < (*theta).p)
    (*theta).q+=2.0*MagickPI;
}

static void WrapThetaP(StrokeSegment *theta)
{
  if ((*theta).p < (*theta).q)
    (*theta).p+=2.0*MagickPI;
}

typedef struct _StrokeArc
{
  PointInfo
    center;

  StrokeSegment
    theta;

  double
    mid;

  size_t
    arc_segments;
} StrokeArc;

static void TraceArcPoints(const StrokeArc *arc,PointInfo **const stroke,
  ssize_t *const offset)
{
  const PointInfo
    center = arc->center;

  const StrokeSegment
    theta = arc->theta;

  const double
    mid = arc->mid;

  const size_t
    arc_segments = arc->arc_segments;

  double
    delta_theta;

  ssize_t
    j;

  for (j=1; j < (ssize_t) arc_segments; j++)
  {
    delta_theta=(double) (j*(theta.q-theta.p)/arc_segments);
    (*stroke)[*offset].x=(double) (center.x+mid*cos(fmod((double)
      (theta.p+delta_theta),DegreesToRadians(360.0))));
    (*stroke)[*offset].y=(double) (center.y+mid*sin(fmod((double)
      (theta.p+delta_theta),DegreesToRadians(360.0))));
    (*offset)++;
  }
}

typedef struct _StrokeSubpathInput
{
  const DrawInfo
    *draw_info;

  PrimitiveInfo
    *polygon_primitive;

  size_t
    number_vertices;

  MagickBooleanType
    closed_path;
} StrokeSubpathInput;

static MagickBooleanType TraceZeroLengthSubpath(
  const StrokeSubpathInput *subpath,ssize_t *n,PrimitiveInfo **result)
{
  const DrawInfo
    *draw_info = subpath->draw_info;

  PrimitiveInfo
    *polygon_primitive = subpath->polygon_primitive,
    *stroke_polygon;

  const size_t
    number_vertices = subpath->number_vertices;

  const MagickBooleanType
    closed_path = subpath->closed_path;

  if ((*n) == (ssize_t) number_vertices)
    {
      if ((draw_info->linecap != RoundCap) || (closed_path != MagickFalse))
        {
          /*
            Zero length subpath.
          */
          stroke_polygon=(PrimitiveInfo *) AcquireCriticalMemory(
            sizeof(*stroke_polygon));
          stroke_polygon[0]=polygon_primitive[0];
          stroke_polygon[0].coordinates=0;
          polygon_primitive=(PrimitiveInfo *) RelinquishMagickMemory(
            polygon_primitive);
          (*result)=stroke_polygon;
          return(MagickTrue);
        }
      (*n)=(ssize_t) number_vertices-1L;
    }
  return(MagickFalse);
}

static void SetStrokeIntersections(const StrokeBoxes *boxes,
  const StrokeSegment slope)
{
  PointInfo
    *const box_p = boxes->box_p,
    *const box_q = boxes->box_q;

  if (fabs((double) (slope.p-slope.q)) < MagickEpsilon)
    {
      box_p[4]=box_p[1];
      box_q[4]=box_q[1];
    }
  else
    {
      box_p[4].x=(double) ((slope.p*box_p[0].x-box_p[0].y-slope.q*box_p[3].x+
        box_p[3].y)/(slope.p-slope.q));
      box_p[4].y=(double) (slope.p*(box_p[4].x-box_p[0].x)+box_p[0].y);
      box_q[4].x=(double) ((slope.p*box_q[0].x-box_q[0].y-slope.q*box_q[3].x+
        box_q[3].y)/(slope.p-slope.q));
      box_q[4].y=(double) (slope.p*(box_q[4].x-box_q[0].x)+box_q[0].y);
    }
}

typedef struct _StrokeSegmentInput
{
  PrimitiveInfo
    *polygon_primitive;

  ssize_t
    n,
    i;

  PointInfo
    offset;

  StrokeSegment
    dx,
    dy;
} StrokeSegmentInput;

static void SetStrokeSegmentBoxes(const StrokeBoxes *boxes,
  const StrokeSegmentInput *segment)
{
  PointInfo
    *const box_p = boxes->box_p,
    *const box_q = boxes->box_q;

  PrimitiveInfo
    *const polygon_primitive = segment->polygon_primitive;

  const ssize_t
    n = segment->n,
    i = segment->i;

  const PointInfo
    offset = segment->offset;

  const StrokeSegment
    dx = segment->dx,
    dy = segment->dy;

  double
    dot_product;

  dot_product=dy.q*offset.x-dx.q*offset.y;
  if (dot_product > 0.0)
    {
      box_p[2].x=polygon_primitive[n].point.x-offset.x;
      box_p[2].y=polygon_primitive[n].point.y-offset.y;
      box_p[3].x=polygon_primitive[i].point.x-offset.x;
      box_p[3].y=polygon_primitive[i].point.y-offset.y;
      box_q[2].x=polygon_primitive[n].point.x+offset.x;
      box_q[2].y=polygon_primitive[n].point.y+offset.y;
      box_q[3].x=polygon_primitive[i].point.x+offset.x;
      box_q[3].y=polygon_primitive[i].point.y+offset.y;
    }
  else
    {
      box_p[2].x=polygon_primitive[n].point.x+offset.x;
      box_p[2].y=polygon_primitive[n].point.y+offset.y;
      box_p[3].x=polygon_primitive[i].point.x+offset.x;
      box_p[3].y=polygon_primitive[i].point.y+offset.y;
      box_q[2].x=polygon_primitive[n].point.x-offset.x;
      box_q[2].y=polygon_primitive[n].point.y-offset.y;
      box_q[3].x=polygon_primitive[i].point.x-offset.x;
      box_q[3].y=polygon_primitive[i].point.y-offset.y;
    }
}

typedef struct _StrokeFirstInput
{
  PrimitiveInfo
    *polygon_primitive;

  size_t
    number_vertices;
} StrokeFirstInput;

static void FindStrokeFirstSegment(const StrokeFirstInput *first,
  StrokeSegment *dx,StrokeSegment *dy,ssize_t *n)
{
  PrimitiveInfo
    *const polygon_primitive = first->polygon_primitive;

  const size_t
    number_vertices = first->number_vertices;

  (*dx).p=0.0;
  (*dy).p=0.0;
  for ((*n)=1; (*n) < (ssize_t) number_vertices; (*n)++)
  {
    (*dx).p=polygon_primitive[(*n)].point.x-polygon_primitive[0].point.x;
    (*dy).p=polygon_primitive[(*n)].point.y-polygon_primitive[0].point.y;
    if ((fabs((*dx).p) >= MagickEpsilon) || (fabs((*dy).p) >= MagickEpsilon))
      break;
  }
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
