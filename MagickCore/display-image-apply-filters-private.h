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

  MagickCore private methods of display-image.c: the dialog-command runner and
  the filter, effect and F/X command appliers, from XDialogReply to
  XApplyCharcoalDrawCommand; included by that file only.
*/
#ifndef MAGICKCORE_DISPLAY_IMAGE_APPLY_FILTERS_PRIVATE_H
#define MAGICKCORE_DISPLAY_IMAGE_APPLY_FILTERS_PRIVATE_H

typedef struct _XDialogReply
{
  char
    *text;

  int
    status;

  MagickStatusType
    *flags;
} XDialogReply;

typedef Image
  *(*XDialogApplyMethod)(const XMagickCommandContext *,const XDialogReply *);

typedef struct _XDialogCommand
{
  XDialogRequest
    request;

  XDialogApplyMethod
    apply;

  MagickBooleanType
    apply_first,
    catch_exception,
    resize_window;
} XDialogCommand;

static Image *XReduceNoiseImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  *reply->flags=ParseGeometry(reply->text,&geometry_info);
  return(StatisticImage(*context->image,NonpeakStatistic,(size_t)
    geometry_info.rho,(size_t) geometry_info.rho,context->exception));
}

static void XReplaceImage(Image **image,Image *new_image)
{
  if (new_image != (Image *) NULL)
    {
      *image=DestroyImage(*image);
      *image=new_image;
    }
}

static void XRunDialogCommand(const XMagickCommandContext *context,
  const XDialogCommand *command,MagickStatusType *flags)
{
  Display
    *const display = context->display;

  XResourceInfo
    *const resource_info = context->resource_info;

  XWindows
    *const windows = context->windows;

  Image
    **const image = context->image;

  ExceptionInfo
    *const exception = context->exception;

  XDialogReply
    reply;

  const XImageCacheContext
    command_context = { display, resource_info, windows, image, exception };

  const XImageColormapTarget
    cmap_target = { display, resource_info, windows };

  /*
    Query user for the command's argument, then apply the command.
  */
  reply.text=command->request.reply;
  reply.flags=flags;
  reply.status=XDialogWidget(display,windows,&command->request);
  if (*reply.text == '\0')
    return;
  if (command->apply_first != MagickFalse)
    (void) XMagickCommand(&command_context,ApplyCommand);
  XSetCursorState(display,windows,MagickTrue);
  XCheckRefreshWindows(display,windows);
  XReplaceImage(image,command->apply(context,&reply));
  if (command->catch_exception != MagickFalse)
    CatchException(exception);
  XSetCursorState(display,windows,MagickFalse);
  if (windows->image.orphan != MagickFalse)
    return;
  if (command->resize_window != MagickFalse)
    {
      windows->image.window_changes.width=(int) (*image)->columns;
      windows->image.window_changes.height=(int) (*image)->rows;
    }
  XConfigureImageColormap(&cmap_target,*image,exception);
  (void) XConfigureImage(display,resource_info,windows,*image,exception);
}

static MagickStatusType XParseSigmaGeometry(const char *text,
  GeometryInfo *geometry_info)
{
  MagickStatusType
    flags;

  flags=ParseGeometry(text,geometry_info);
  if ((flags & SigmaValue) == 0)
    geometry_info->sigma=1.0;
  return(flags);
}

static RectangleInfo XReplyPageGeometry(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  RectangleInfo
    page_geometry;

  (void) ParsePageGeometry(*context->image,reply->text,&page_geometry,
    context->exception);
  return(page_geometry);
}

static void XApplyReduceNoiseCommand(const XMagickCommandContext *context,
  MagickStatusType *flags)
{
  static char
    radius[MagickPathExtent] = "0";

  const XDialogCommand
    command = { { "Reduce Noise", "Enter the noise radius:", radius },
      XReduceNoiseImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for noise radius.
    Reduce noise in the image.
  */
  XRunDialogCommand(context,&command,flags);
}

static Image *XSharpenImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  *reply->flags=ParseGeometry(reply->text,&geometry_info);
  return(SharpenImage(*context->image,geometry_info.rho,geometry_info.sigma,
    context->exception));
}

static void XApplySharpenCommand(const XMagickCommandContext *context,
  MagickStatusType *flags)
{
  static char
    radius[MagickPathExtent] = "0.0x1.0";

  const XDialogCommand
    command = { { "Sharpen",
      "Enter the sharpen radius and standard deviation:", radius },
      XSharpenImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for sharpen radius.
    Sharpen image scanlines.
  */
  XRunDialogCommand(context,&command,flags);
}

static Image *XBlurImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  *reply->flags=ParseGeometry(reply->text,&geometry_info);
  return(BlurImage(*context->image,geometry_info.rho,geometry_info.sigma,
    context->exception));
}

static void XApplyBlurCommand(const XMagickCommandContext *context,
  MagickStatusType *flags)
{
  static char
    radius[MagickPathExtent] = "0.0x1.0";

  const XDialogCommand
    command = { { "Blur",
      "Enter the blur radius and standard deviation:", radius },
      XBlurImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for blur radius.
    Blur an image.
  */
  XRunDialogCommand(context,&command,flags);
}

static Image *XThresholdImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  double
    threshold;

  threshold=StringToDoubleInterval(reply->text,(double) QuantumRange+1.0);
  (void) BilevelImage(*context->image,threshold,context->exception);
  return((Image *) NULL);
}

static void XApplyThresholdCommand(const XMagickCommandContext *context)
{
  static char
    factor[MagickPathExtent] = "128";

  const XDialogCommand
    command = { { "Threshold", "Enter threshold value:", factor },
      XThresholdImage, MagickFalse, MagickFalse, MagickFalse };

  /*
    Query user for threshold value.
    Gamma correct image.
  */
  XRunDialogCommand(context,&command,(MagickStatusType *) NULL);
}

static Image *XEdgeDetectImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  *reply->flags=ParseGeometry(reply->text,&geometry_info);
  return(EdgeImage(*context->image,geometry_info.rho,context->exception));
}

static void XApplyEdgeDetectCommand(const XMagickCommandContext *context,
  MagickStatusType *flags)
{
  static char
    radius[MagickPathExtent] = "0";

  const XDialogCommand
    command = { { "Detect Edges", "Enter the edge detect radius:", radius },
      XEdgeDetectImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for edge factor.
    Detect edge in image.
  */
  XRunDialogCommand(context,&command,flags);
}

static Image *XSpreadImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  *reply->flags=ParseGeometry(reply->text,&geometry_info);
  return(EdgeImage(*context->image,geometry_info.rho,context->exception));
}

static void XApplySpreadCommand(const XMagickCommandContext *context,
  MagickStatusType *flags)
{
  static char
    amount[MagickPathExtent] = "2";

  const XDialogCommand
    command = { { "Spread", "Enter the displacement amount:", amount },
      XSpreadImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for spread amount.
    Displace image pixels by a random amount.
  */
  XRunDialogCommand(context,&command,flags);
}

static Image *XShadeImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  (void) XParseSigmaGeometry(reply->text,&geometry_info);
  return(ShadeImage(*context->image,(MagickBooleanType) (reply->status != 0),
    geometry_info.rho,geometry_info.sigma,context->exception));
}

static void XApplyShadeCommand(const XMagickCommandContext *context)
{
  static char
    geometry[MagickPathExtent] = "30x30";

  const XDialogCommand
    command = { { "Shade",
      "Enter the azimuth and elevation of the light source:", geometry },
      XShadeImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for the shade geometry.
    Shade image pixels.
  */
  XRunDialogCommand(context,&command,(MagickStatusType *) NULL);
}

static Image *XRaiseImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  const RectangleInfo
    page_geometry = XReplyPageGeometry(context,reply);

  (void) RaiseImage(*context->image,&page_geometry,MagickTrue,
    context->exception);
  return((Image *) NULL);
}

static void XApplyRaiseCommand(const XMagickCommandContext *context)
{
  static char
    bevel_width[MagickPathExtent] = "10";

  const XDialogCommand
    command = { { "Raise", "Bevel width:", bevel_width },
      XRaiseImage, MagickTrue, MagickFalse, MagickFalse };

  /*
    Query user for bevel width.
    Raise an image.
  */
  XRunDialogCommand(context,&command,(MagickStatusType *) NULL);
}

static Image *XSegmentImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  (void) XParseSigmaGeometry(reply->text,&geometry_info);
  (void) SegmentImage(*context->image,sRGBColorspace,MagickFalse,
    geometry_info.rho,geometry_info.sigma,context->exception);
  return((Image *) NULL);
}

static void XApplySegmentCommand(const XMagickCommandContext *context)
{
  static char
    threshold[MagickPathExtent] = "1.0x1.5";

  const XDialogCommand
    command = { { "Segment", "Smooth threshold:", threshold },
      XSegmentImage, MagickFalse, MagickFalse, MagickFalse };

  /*
    Query user for smoothing threshold.
    Segment an image.
  */
  XRunDialogCommand(context,&command,(MagickStatusType *) NULL);
}

static Image *XSepiaToneImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  double
    threshold;

  threshold=StringToDoubleInterval(reply->text,(double) QuantumRange+1.0);
  return(SepiaToneImage(*context->image,threshold,context->exception));
}

static void XApplySepiaToneCommand(const XMagickCommandContext *context)
{
  static char
    factor[MagickPathExtent] = "80%";

  const XDialogCommand
    command = { { "Sepia Tone",
      "Enter the sepia tone factor (0 - 99.9%):", factor },
      XSepiaToneImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for sepia-tone factor.
    Sepia tone image pixels.
  */
  XRunDialogCommand(context,&command,(MagickStatusType *) NULL);
}

static Image *XSolarizeImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  double
    threshold;

  threshold=StringToDoubleInterval(reply->text,(double) QuantumRange+1.0);
  (void) SolarizeImage(*context->image,threshold,context->exception);
  return((Image *) NULL);
}

static void XApplySolarizeCommand(const XMagickCommandContext *context)
{
  static char
    factor[MagickPathExtent] = "60%";

  const XDialogCommand
    command = { { "Solarize",
      "Enter the solarize factor (0 - 99.9%):", factor },
      XSolarizeImage, MagickFalse, MagickFalse, MagickFalse };

  /*
    Query user for solarize factor.
    Solarize image pixels.
  */
  XRunDialogCommand(context,&command,(MagickStatusType *) NULL);
}

static Image *XSwirlImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  *reply->flags=ParseGeometry(reply->text,&geometry_info);
  return(SwirlImage(*context->image,geometry_info.rho,
    (*context->image)->interpolate,context->exception));
}

static void XApplySwirlCommand(const XMagickCommandContext *context,
  MagickStatusType *flags)
{
  static char
    degrees[MagickPathExtent] = "60";

  const XDialogCommand
    command = { { "Swirl", "Enter the swirl angle:", degrees },
      XSwirlImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for swirl angle.
    Swirl image pixels about the center.
  */
  XRunDialogCommand(context,&command,flags);
}

static Image *XImplodeImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  *reply->flags=ParseGeometry(reply->text,&geometry_info);
  return(ImplodeImage(*context->image,geometry_info.rho,
    (*context->image)->interpolate,context->exception));
}

static void XApplyImplodeCommand(const XMagickCommandContext *context,
  MagickStatusType *flags)
{
  static char
    factor[MagickPathExtent] = "0.3";

  const XDialogCommand
    command = { { "Implode",
      "Enter the implosion/explosion factor (-1.0 - 1.0):", factor },
      XImplodeImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for implode factor.
    Implode image pixels about the center.
  */
  XRunDialogCommand(context,&command,flags);
}

static Image *XVignetteImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  MagickStatusType
    flags;

  flags=XParseSigmaGeometry(reply->text,&geometry_info);
  if ((flags & XiValue) == 0)
    geometry_info.xi=0.1*(*context->image)->columns;
  if ((flags & PsiValue) == 0)
    geometry_info.psi=0.1*(*context->image)->rows;
  return(VignetteImage(*context->image,geometry_info.rho,0.0,(ssize_t)
    ceil(geometry_info.xi-0.5),(ssize_t) ceil(geometry_info.psi-0.5),
    context->exception));
}

static void XApplyVignetteCommand(const XMagickCommandContext *context)
{
  static char
    geometry[MagickPathExtent] = "0x20";

  const XDialogCommand
    command = { { "Vignette",
      "Enter the radius, sigma, and x and y offsets:", geometry },
      XVignetteImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for the vignette geometry.
    Soften the edges of the image in vignette style
  */
  XRunDialogCommand(context,&command,(MagickStatusType *) NULL);
}

static Image *XRollImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  const RectangleInfo
    page_geometry = XReplyPageGeometry(context,reply);

  return(RollImage(*context->image,page_geometry.x,page_geometry.y,
    context->exception));
}

static void XApplyRollCommand(const XMagickCommandContext *context)
{
  static char
    geometry[MagickPathExtent] = "+2+2";

  const XDialogCommand
    command = { { "Roll", "Enter roll geometry:", geometry },
      XRollImage, MagickTrue, MagickTrue, MagickTrue };

  /*
    Query user for the roll geometry.
    Roll image.
  */
  XRunDialogCommand(context,&command,(MagickStatusType *) NULL);
}

static Image *XHueImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  char
    modulate_factors[MagickPathExtent];

  (void) CopyMagickString(modulate_factors,"100.0/100.0/",MagickPathExtent);
  (void) ConcatenateMagickString(modulate_factors,reply->text,
    MagickPathExtent);
  (void) ModulateImage(*context->image,modulate_factors,context->exception);
  return((Image *) NULL);
}

static void XApplyHueCommand(const XMagickCommandContext *context)
{
  static char
    hue_percent[MagickPathExtent] = "110";

  const XDialogCommand
    command = { { "Apply",
      "Enter percent change in image hue (0-200):", hue_percent },
      XHueImage, MagickFalse, MagickFalse, MagickFalse };

  /*
    Query user for percent hue change.
    Vary the image hue.
  */
  XRunDialogCommand(context,&command,(MagickStatusType *) NULL);
}

static Image *XEmbossImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  (void) XParseSigmaGeometry(reply->text,&geometry_info);
  return(EmbossImage(*context->image,geometry_info.rho,geometry_info.sigma,
    context->exception));
}

static void XApplyEmbossCommand(const XMagickCommandContext *context)
{
  static char
    radius[MagickPathExtent] = "0.0x1.0";

  const XDialogCommand
    command = { { "Emboss",
      "Enter the emboss radius and standard deviation:", radius },
      XEmbossImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for emboss radius.
    Reduce noise in the image.
  */
  XRunDialogCommand(context,&command,(MagickStatusType *) NULL);
}

static Image *XWaveImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  (void) XParseSigmaGeometry(reply->text,&geometry_info);
  return(WaveImage(*context->image,geometry_info.rho,geometry_info.sigma,
    (*context->image)->interpolate,context->exception));
}

static void XApplyWaveCommand(const XMagickCommandContext *context)
{
  static char
    geometry[MagickPathExtent] = "25x150";

  const XDialogCommand
    command = { { "Wave",
      "Enter the amplitude and length of the wave:", geometry },
      XWaveImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for the wave geometry.
    Alter an image along a sine wave.
  */
  XRunDialogCommand(context,&command,(MagickStatusType *) NULL);
}

static Image *XOilPaintImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  *reply->flags=ParseGeometry(reply->text,&geometry_info);
  return(OilPaintImage(*context->image,geometry_info.rho,geometry_info.sigma,
    context->exception));
}

static void XApplyOilPaintCommand(const XMagickCommandContext *context,
  MagickStatusType *flags)
{
  static char
    radius[MagickPathExtent] = "0";

  const XDialogCommand
    command = { { "Oil Paint", "Enter the mask radius:", radius },
      XOilPaintImage, MagickFalse, MagickTrue, MagickFalse };

  /*
    Query user for circular neighborhood radius.
    OilPaint image scanlines.
  */
  XRunDialogCommand(context,&command,flags);
}

static Image *XCharcoalDrawImage(const XMagickCommandContext *context,
  const XDialogReply *reply)
{
  GeometryInfo
    geometry_info;

  MagickStatusType
    flags;

  flags=ParseGeometry(reply->text,&geometry_info);
  if ((flags & SigmaValue) == 0)
    geometry_info.sigma=geometry_info.rho;
  return(CharcoalImage(*context->image,geometry_info.rho,geometry_info.sigma,
    context->exception));
}

static void XApplyCharcoalDrawCommand(const XMagickCommandContext *context)
{
  static char
    radius[MagickPathExtent] = "0x1";

  const XDialogCommand
    command = { { "Charcoal Draw",
      "Enter the charcoal radius and sigma:", radius },
      XCharcoalDrawImage, MagickTrue, MagickTrue, MagickFalse };

  /*
    Query user for charcoal radius.
    Charcoal the image.
  */
  XRunDialogCommand(context,&command,(MagickStatusType *) NULL);
}

#endif
