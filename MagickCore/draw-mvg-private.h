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

  MagickCore private declarations of draw.c: its define, typedef and method
  prototype blocks, shared by the files that include the MVG renderer.
*/
#ifndef MAGICKCORE_DRAW_MVG_PRIVATE_H
#define MAGICKCORE_DRAW_MVG_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

/*
  Define declarations.
*/
#define PrimitiveExtentPad  4296.0
#define MacroExpansionLimit  262144
#define ThrowPointExpectedException(token,exception) \
{ \
  (void) ThrowMagickException(exception,GetMagickModule(),DrawError, \
    "NonconformingDrawingPrimitiveDefinition","`%s'",token); \
  status=MagickFalse; \
  break; \
}

typedef struct _ElementInfo
{
  double
    cx,
    cy,
    major,
    minor,
    angle;
} ElementInfo;

typedef struct _MVGInfo
{
  PrimitiveInfo
    **primitive_info;

  size_t
    *extent;

  ssize_t
    offset;

  PointInfo
    point;

  ExceptionInfo
    *exception;
} MVGInfo;

typedef struct _ArcPathShape
{
  PointInfo
    arc;

  double
    angle;

  MagickBooleanType
    large_arc,
    sweep;
} ArcPathShape;

typedef struct _CompositeMaskPath
{
  const char
    *id,
    *mask_path;
} CompositeMaskPath;

typedef struct _ClippingMaskPath
{
  const char
    *id,
    *clip_path;
} ClippingMaskPath;


/*
  Forward declarations.
*/
static Image
  *DrawClippingMask(Image *,const DrawInfo *,const ClippingMaskPath *,
    ExceptionInfo *);

static MagickBooleanType
  RenderMVGContent(Image *,const DrawInfo *,const size_t,ExceptionInfo *),
  TraceArc(MVGInfo *,const PointInfo,const PointInfo,const PointInfo),
  TraceArcPath(MVGInfo *,const PointInfo,const PointInfo,const ArcPathShape *),
  TraceBezier(MVGInfo *,const size_t),
  TraceCircle(MVGInfo *,const PointInfo,const PointInfo),
  TraceEllipse(MVGInfo *,const PointInfo,const PointInfo,const PointInfo),
  TraceLine(PrimitiveInfo *,const PointInfo,const PointInfo),
  TraceRoundRectangle(MVGInfo *,const PointInfo,const PointInfo,PointInfo);

static ssize_t
  TracePath(MVGInfo *,const char *,ExceptionInfo *);

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#include "MagickCore/draw-mvg-prepare-private.h"
#include "MagickCore/draw-mvg-trace-private.h"
#include "MagickCore/draw-mvg-push-private.h"
#include "MagickCore/draw-mvg-attribute-private.h"
#include "MagickCore/draw-mvg-keyword-private.h"
#include "MagickCore/draw-mvg-render-private.h"
#include "MagickCore/draw-arc-trace-private.h"
#include "MagickCore/draw-path-trace-private.h"

#endif
