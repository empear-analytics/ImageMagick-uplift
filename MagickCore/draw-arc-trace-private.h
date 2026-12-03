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

  MagickCore private methods of draw.c: the arc tracers, Permutate to
  TraceArcPath; included by that file only.
*/
#ifndef MAGICKCORE_DRAW_ARC_TRACE_PRIVATE_H
#define MAGICKCORE_DRAW_ARC_TRACE_PRIVATE_H

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   P e r m u t a t e                                                         %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  Permutate() returns the permutation of the (n,k).
%
%  The format of the Permutate method is:
%
%      void Permutate(ssize_t n,ssize_t k)
%
%  A description of each parameter follows:
%
%    o n:
%
%    o k:
%
%
*/
static inline double Permutate(const ssize_t n,const ssize_t k)
{
  double
    r;

  ssize_t
    i;

  r=1.0;
  for (i=k+1; i <= n; i++)
    r*=i;
  for (i=1; i <= (n-k); i++)
    r/=i;
  return(r);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
+   T r a c e P r i m i t i v e                                               %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%  TracePrimitive is a collection of methods for generating graphic
%  primitives such as arcs, ellipses, paths, etc.
%
*/

static MagickBooleanType TraceArc(MVGInfo *mvg_info,const PointInfo start,
  const PointInfo end,const PointInfo degrees)
{
  PointInfo
    center,
    radius;

  center.x=0.5*(end.x+start.x);
  center.y=0.5*(end.y+start.y);
  radius.x=fabs(center.x-start.x);
  radius.y=fabs(center.y-start.y);
  return(TraceEllipse(mvg_info,center,radius,degrees));
}

static double GetArcSweepTheta(double theta,const MagickBooleanType sweep)
{
  if ((theta < 0.0) && (sweep != MagickFalse))
    theta+=2.0*MagickPI;
  else
    if ((theta > 0.0) && (sweep == MagickFalse))
      theta-=2.0*MagickPI;
  return(theta);
}

static double GetArcCenterFactor(const double alpha,const double beta,
  const MagickBooleanType large_arc,const MagickBooleanType sweep)
{
  double
    factor;

  factor=MagickSafeReciprocal(alpha*alpha+beta*beta)-0.25;
  if (factor <= 0.0)
    factor=0.0;
  else
    {
      factor=sqrt((double) factor);
      if (sweep == large_arc)
        factor=(-factor);
    }
  return(factor);
}

static MagickBooleanType FinishArcPath(MVGInfo *mvg_info,
  const MagickStatusType status,const ssize_t offset,PrimitiveInfo *p)
{
  PrimitiveInfo
    *primitive_info;

  if (status == 0)
    return(MagickFalse);
  mvg_info->offset=offset;
  primitive_info=(*mvg_info->primitive_info)+mvg_info->offset;
  primitive_info->coordinates=(size_t) (p-primitive_info);
  primitive_info->closed_subpath=MagickFalse;
  SetTracedPrimitiveType(primitive_info,p);
  return(MagickTrue);
}

typedef struct _ArcSegmentInput
{
  double
    alpha,
    theta;

  size_t
    arc_segments;

  PointInfo
    center;

  double
    cosine,
    sine;

  PointInfo
    radii,
    start,
    end;

  PrimitiveInfo
    *primitive_info;
} ArcSegmentInput;

static void TraceArcSegmentPoints(const ArcSegmentInput *segment,
  const ssize_t i,PrimitiveInfo *p,PointInfo *points)
{
  const double
    alpha = segment->alpha,
    theta = segment->theta;

  const size_t
    arc_segments = segment->arc_segments;

  const PointInfo
    center = segment->center;

  const double
    cosine = segment->cosine,
    sine = segment->sine;

  const PointInfo
    radii = segment->radii,
    start = segment->start,
    end = segment->end;

  PrimitiveInfo
    *const primitive_info = segment->primitive_info;

  double
    beta,
    gamma;

  beta=0.5*((alpha+(i+1)*theta/arc_segments)-(alpha+i*theta/arc_segments));
  gamma=(8.0/3.0)*sin(fmod((double) (0.5*beta),DegreesToRadians(360.0)))*
    sin(fmod((double) (0.5*beta),DegreesToRadians(360.0)))/
    sin(fmod((double) beta,DegreesToRadians(360.0)));
  points[0].x=(double) (center.x+cos(fmod((double) (alpha+(double) i*theta/
    arc_segments),DegreesToRadians(360.0)))-gamma*sin(fmod((double) (alpha+
    (double) i*theta/arc_segments),DegreesToRadians(360.0))));
  points[0].y=(double) (center.y+sin(fmod((double) (alpha+(double) i*theta/
    arc_segments),DegreesToRadians(360.0)))+gamma*cos(fmod((double) (alpha+
    (double) i*theta/arc_segments),DegreesToRadians(360.0))));
  points[2].x=(double) (center.x+cos(fmod((double) (alpha+(double) (i+1)*
    theta/arc_segments),DegreesToRadians(360.0))));
  points[2].y=(double) (center.y+sin(fmod((double) (alpha+(double) (i+1)*
    theta/arc_segments),DegreesToRadians(360.0))));
  points[1].x=(double) (points[2].x+gamma*sin(fmod((double) (alpha+(double)
    (i+1)*theta/arc_segments),DegreesToRadians(360.0))));
  points[1].y=(double) (points[2].y-gamma*cos(fmod((double) (alpha+(double)
    (i+1)*theta/arc_segments),DegreesToRadians(360.0))));
  p->point.x=(p == primitive_info) ? start.x : (p-1)->point.x;
  p->point.y=(p == primitive_info) ? start.y : (p-1)->point.y;
  (p+1)->point.x=(double) (cosine*radii.x*points[0].x-sine*radii.y*
    points[0].y);
  (p+1)->point.y=(double) (sine*radii.x*points[0].x+cosine*radii.y*
    points[0].y);
  (p+2)->point.x=(double) (cosine*radii.x*points[1].x-sine*radii.y*
    points[1].y);
  (p+2)->point.y=(double) (sine*radii.x*points[1].x+cosine*radii.y*
    points[1].y);
  (p+3)->point.x=(double) (cosine*radii.x*points[2].x-sine*radii.y*
    points[2].y);
  (p+3)->point.y=(double) (sine*radii.x*points[2].x+cosine*radii.y*
    points[2].y);
  if (i == (ssize_t) (arc_segments-1))
    (p+3)->point=end;
}

static PointInfo GetArcMidpointOffset(const PointInfo start,
  const PointInfo end,const double cosine,const double sine)
{
  PointInfo
    center;

  center.x=(double) (cosine*(end.x-start.x)/2+sine*(end.y-start.y)/2);
  center.y=(double) (cosine*(end.y-start.y)/2-sine*(end.x-start.x)/2);
  return(center);
}

static double GetArcRadiiDelta(const PointInfo center,const PointInfo radii)
{
  double
    delta;

  delta=(center.x*center.x)/(radii.x*radii.x)+(center.y*center.y)/
    (radii.y*radii.y);
  return(delta);
}

static PointInfo GetArcUnitPoint(const PointInfo point,const double cosine,
  const double sine,const PointInfo radii)
{
  PointInfo
    unit_point;

  unit_point.x=(double) (cosine*point.x/radii.x+sine*point.y/radii.x);
  unit_point.y=(double) (cosine*point.y/radii.y-sine*point.x/radii.y);
  return(unit_point);
}

static PointInfo GetArcCenter(const PointInfo *points,const double factor,
  const double alpha,const double beta)
{
  PointInfo
    center;

  center.x=(double) ((points[0].x+points[1].x)/2-factor*beta);
  center.y=(double) ((points[0].y+points[1].y)/2+factor*alpha);
  return(center);
}

static size_t GetArcSegmentCount(const double theta)
{
  size_t
    arc_segments;

  arc_segments=(size_t) CastDoubleToSsizeT(ceil(fabs((double) (theta/(0.5*
    MagickPI+MagickEpsilon)))));
  return(arc_segments);
}

static PointInfo ScaleArcRadii(PointInfo radii,const double delta)
{
  if (delta > 1.0)
    {
      radii.x*=sqrt((double) delta);
      radii.y*=sqrt((double) delta);
    }
  return(radii);
}

static MagickStatusType TraceArcSegments(MVGInfo *mvg_info,
  const ArcSegmentInput *segment,PointInfo *points,PrimitiveInfo **p)
{
  const size_t
    arc_segments = segment->arc_segments;

  MagickStatusType
    status;

  ssize_t
    i;

  status=MagickTrue;
  for (i=0; i < (ssize_t) arc_segments; i++)
  {
    TraceArcSegmentPoints(segment,i,(*p),points);
    status&=(MagickStatusType) TraceBezier(mvg_info,4);
    if (status == 0)
      break;
    (*p)=(*mvg_info->primitive_info)+(ptrdiff_t) mvg_info->offset;
    mvg_info->offset+=(ssize_t) (*p)->coordinates;
    (*p)+=(ptrdiff_t) (*p)->coordinates;
  }
  return(status);
}

static MagickBooleanType TraceArcPath(MVGInfo *mvg_info,const PointInfo start,
  const PointInfo end,const ArcPathShape *shape)
{
  const PointInfo
    arc = shape->arc;

  const double
    angle = shape->angle;

  const MagickBooleanType
    large_arc = shape->large_arc,
    sweep = shape->sweep;

  double
    alpha,
    beta,
    delta,
    factor,
    theta,
    cosine,
    sine;

  MagickStatusType
    status;

  PointInfo
    center,
    points[3],
    radii;

  PrimitiveInfo
    *primitive_info,
    *p;

  size_t
    arc_segments;

  ssize_t
    offset;

  offset=mvg_info->offset;
  primitive_info=(*mvg_info->primitive_info)+mvg_info->offset;
  primitive_info->coordinates=0;
  if ((fabs(start.x-end.x) < MagickEpsilon) &&
      (fabs(start.y-end.y) < MagickEpsilon))
    return(TracePoint(primitive_info,end));
  radii.x=fabs(arc.x);
  radii.y=fabs(arc.y);
  if ((radii.x < MagickEpsilon) || (radii.y < MagickEpsilon))
    return(TraceLine(primitive_info,start,end));
  cosine=cos(DegreesToRadians(fmod((double) angle,360.0)));
  sine=sin(DegreesToRadians(fmod((double) angle,360.0)));
  center=GetArcMidpointOffset(start,end,cosine,sine);
  delta=GetArcRadiiDelta(center,radii);
  if (delta < MagickEpsilon)
    return(TraceLine(primitive_info,start,end));
  radii=ScaleArcRadii(radii,delta);
  points[0]=GetArcUnitPoint(start,cosine,sine,radii);
  points[1]=GetArcUnitPoint(end,cosine,sine,radii);
  alpha=points[1].x-points[0].x;
  beta=points[1].y-points[0].y;
  if (fabs(alpha*alpha+beta*beta) < MagickEpsilon)
    return(TraceLine(primitive_info,start,end));
  factor=GetArcCenterFactor(alpha,beta,large_arc,sweep);
  center=GetArcCenter(points,factor,alpha,beta);
  alpha=atan2(points[0].y-center.y,points[0].x-center.x);
  theta=atan2(points[1].y-center.y,points[1].x-center.x)-alpha;
  theta=GetArcSweepTheta(theta,sweep);
  arc_segments=GetArcSegmentCount(theta);
  p=primitive_info;
  {
    const ArcSegmentInput
      segment = { alpha, theta, arc_segments, center, cosine, sine, radii,
        start, end, primitive_info };

    status=TraceArcSegments(mvg_info,&segment,points,&p);
  }
  return(FinishArcPath(mvg_info,status,offset,p));
}

#endif
