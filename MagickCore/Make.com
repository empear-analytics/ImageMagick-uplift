$!
$! Make ImageMagick image utilities for VMS.
$!
$ define/nolog MAGICKCORE [-.magickcore]
$ define/nolog MAGICKWAND [-.magickwand]
$ copy version.h_vms version.h
$ copy config.h_vms magick-baseconfig.h
$ copy xwdfile.h_vms xwdfile.h
$
$if (f$trnlnm("X11") .eqs. "") then define/nolog X11 decw$include:
$compile_options="/nodebug/optimize"
$if (f$search("sys$system:decc$compiler.exe") .nes. "") 
$then     ! VAX with DEC C
$  compile_options="/decc/nodebug/optimize/warning=(disable=rightshiftovr)"
$else     ! VAX with VAX C
$define/nolog lnk$library sys$library:vaxcrtl
$define/nolog sys sys$share
$endif
$if (f$getsyi("HW_MODEL") .gt. 1023)
$then     ! Alpha with DEC C
$  define/nolog sys decc$library_include
$  compile_options="/nodebug/optimize/prefix=all/warning=disable=(rightshiftovr,ptrmismatch,cvtdiftypes,SIZFUNVOIDTYP)/name=(as_is,short)/float=ieee
$endif
$
$write sys$output "Making MagickCore..."
$call Make accelerate.c
$call Make accelerate-point.c
$call Make accelerate-local-contrast.c
$call Make accelerate-motion-blur.c
$call Make accelerate-blur.c
$call Make accelerate-rotational-blur.c
$call Make accelerate-unsharp.c
$call Make accelerate-denoise.c
$call Make accelerate-despeckle.c
$call Make accelerate-histogram.c
$call Make accelerate-contrast-stretch.c
$call Make accelerate-resize.c
$call Make animate.c
$call Make animate-window.c
$call Make annotate.c
$call Make annotate-caption.c
$call Make annotate-metrics.c
$call Make artifact.c
$call Make attribute.c
$call Make attribute-hull.c
$call Make attribute-bounds.c
$call Make attribute-depth.c
$call Make attribute-depth-measure.c
$call Make blob.c
$call Make blob-stream.c
$call Make blob-raw-write.c
$call Make blob-raw-read.c
$call Make blob-file.c
$call Make blob-inject.c
$call Make blob-open.c
$call Make blob-query.c
$call Make blob-seek.c
$call Make blob-write.c
$call Make blob-read.c
$call Make blob-image.c
$call Make blob-file-io.c
$call Make blob-to-custom.c
$call Make blob-to-blob.c
$call Make blob-custom.c
$call Make cache.c
$call Make cache-persist.c
$call Make cache-opencl.c
$call Make cache-access.c
$call Make cache-methods.c
$call Make cache-view.c
$call Make cache-view-region.c
$call Make channel.c
$call Make channel-combine.c
$call Make channel-alpha.c
$call Make cipher.c
$call Make client.c
$call Make coder.c
$call Make coder-list.c
$call Make color.c
$call Make color-equivalent.c
$call Make color-name.c
$call Make color-tuple.c
$call Make colormap.c
$call Make colorspace.c
$call Make colorspace-transform.c
$call Make colorspace-transform-image.c
$call Make colorspace-convert.c
$call Make colorspace-generic-rgb.c
$call Make compare.c
$call Make compare-image.c
$call Make compare-similarity.c
$call Make compare-similarity-image.c
$call Make composite.c
$call Make composite-image.c
$call Make compress.c
$call Make compress-lzw.c
$call Make configure.c
$call Make configure-paths.c
$call Make constitute.c
$call Make constitute-codec.c
$call Make constitute-encode.c
$call Make constitute-write.c
$call Make constitute-pixels.c
$call Make decorate.c
$call Make decorate-raise.c
$call Make delegate.c
$call Make delegate-invoke.c
$call Make deprecate.c
$call Make display.c
$call Make display-image.c
$call Make distort.c
$call Make distort-sparse.c
$call Make distort-affine.c
$call Make distort-resize.c
$call Make distribute-cache.c
$call Make draw.c
$call Make draw-pattern.c
$call Make draw-primitive.c
$call Make draw-info.c
$call Make draw-gradient.c
$call Make draw-affine.c
$call Make effect.c
$call Make effect-filter.c
$call Make effect-despeckle.c
$call Make effect-sharpen.c
$call Make effect-preview.c
$call Make effect-blur.c
$call Make effect-blur-adaptive.c
$call Make effect-blur-adaptive-filters.c
$call Make effect-emboss.c
$call Make effect-blur-bilateral.c
$call Make effect-blur-selective.c
$call Make effect-adaptive.c
$call Make enhance.c
$call Make enhance-color.c
$call Make enhance-balance.c
$call Make enhance-clahe.c
$call Make enhance-tone.c
$call Make enhance-equalize.c
$call Make enhance-level.c
$call Make enhance-level-image.c
$call Make enhance-levelize.c
$call Make enhance-level-colors.c
$call Make exception.c
$call Make exception-throw.c
$call Make feature.c
$call Make feature-hough.c
$call Make feature-texture.c
$call Make fourier.c
$call Make fourier-complex.c
$call Make fx.c
$call Make fx-execute.c
$call Make gem.c
$call Make geometry.c
$call Make geometry-parse.c
$call Make geometry-get.c
$call Make hashmap.c
$call Make histogram.c
$call Make histogram-stretch.c
$call Make identify.c
$call Make image.c
$call Make image-mask.c
$call Make image-fill.c
$call Make image-settings.c
$call Make image-append.c
$call Make image-filename.c
$call Make image-view.c
$call Make layer.c
$call Make layer-frames.c
$call Make layer-optimize.c
$call Make layer-dispose.c
$call Make layer-composite.c
$call Make layer-merge.c
$call Make list.c
$call Make locale.c
$call Make locale-options.c
$call Make locale-format.c
$call Make log.c
$call Make log-event.c
$call Make magic.c
$call Make magick.c
$call Make matrix.c
$call Make matrix-gauss.c
$call Make memory.c
$call Make memory-quantum.c
$call Make memory-copy.c
$call Make mime.c
$call Make module.c
$call Make module-filter.c
$call Make monitor.c
$call Make montage.c
$call Make montage-info.c
$call Make morphology.c
$call Make morphology-apply.c
$call Make morphology-primitive.c
$call Make morphology-builtin.c
$call Make opencl.c
$call Make opencl-environment.c
$call Make opencl-initialize.c
$call Make opencl-enqueue.c
$call Make opencl-device.c
$call Make option.c
$call Make option-image.c
$call Make paint.c
$call Make paint-floodfill.c
$call Make pixel.c
$call Make pixel-interpolate.c
$call Make pixel-fuzzy.c
$call Make pixel-gamma.c
$call Make pixel-import.c
$call Make pixel-export.c
$call Make policy.c
$call Make policy-path.c
$call Make policy-value.c
$call Make prepress.c
$call Make property.c
$call Make PreRvIcccm.c
$call Make profile.c
$call Make profile-property.c
$call Make profile-transform.c
$call Make profile-sync.c
$call Make quantize.c
$call Make quantize-remap.c
$call Make quantize-kmeans.c
$call Make quantize-error.c
$call Make quantize-info.c
$call Make quantize-posterize.c
$call Make quantum.c
$call Make quantum-type.c
$call Make quantum-export.c
$call Make quantum-import.c
$call Make random.c
$call Make registry.c
$call Make resample.c
$call Make resample-ewa.c
$call Make resize.c
$call Make resize-rescale.c
$call Make resize-liquid.c
$call Make resize-sample.c
$call Make resize-scale.c
$call Make resize-image.c
$call Make magnify.c
$call Make resource.c
$call Make segment.c
$call Make segment-threshold.c
$call Make semaphore.c
$call Make shear.c
$call Make shear-rotate.c
$call Make shear-deskew.c
$call Make signature.c
$call Make splay-tree.c
$call Make static.c
$call Make statistic.c
$call Make statistic-polynomial.c
$call Make statistic-measure.c
$call Make statistic-function.c
$call Make statistic-moments.c
$call Make statistic-image.c
$call Make stream.c
$call Make stream-read.c
$call Make string.c
$call Make string-list.c
$call Make string-value.c
$call Make string-format.c
$call Make string-escape.c
$call Make string-doubles.c
$call Make string-strip.c
$call Make string-copy.c
$call Make string-info.c
$call Make string-argv.c
$call Make string-si.c
$call Make thread.c
$call Make timer.c
$call Make token.c
$call Make token-isglob.c
$call Make token-next.c
$call Make token-glob.c
$call Make transform.c
$call Make transform-region.c
$call Make transform-crop.c
$call Make transform-tiles.c
$call Make threshold.c
$call Make threshold-image.c
$call Make threshold-level.c
$call Make threshold-range.c
$call Make threshold-adaptive.c
$call Make threshold-auto.c
$call Make type.c
$call Make type-family.c
$call Make type-list.c
$call Make utility.c
$call Make utility-expand.c
$call Make utility-path.c
$call Make utility-path-components.c
$call Make utility-census.c
$call Make utility-base64.c
$call Make utility-unique.c
$call Make version.c
$call Make vision.c
$call Make vision-components.c
$call Make vms.c
$call Make widget.c
$call Make widget-text.c
$call Make widget-command.c
$call Make widget-menu.c
$call Make widget-list.c
$call Make widget-font.c
$call Make widget-file.c
$call Make widget-color.c
$call Make widget-prefs.c
$call Make widget-confirm.c
$call Make widget-dialog.c
$call Make xml-tree.c
$call Make xml-tree-file.c
$call Make xwindow.c
$call Make xwindow-image.c
$call Make xwindow-annotate.c
$call Make xwindow-info.c
$call Make xwindow-free.c
$call Make xwindow-pixel.c
$call Make xwindow-text.c
$call Make xwindow-visual.c
$call Make xwindow-import.c
$call Make xwindow-import-image.c
$call Make xwindow-search.c
$ set default [-.filters]
$ call Make analyze.c
$ set default [-.magickwand]
$ call Make drawing-wand.c
$ call Make pixel-wand.c
$ call Make wand-view.c
$ call Make conjure.c
$ call Make convert.c
$ call Make import.c
$ call Make mogrify.c
$ copy animate.c animate-wand.c
$ call make animate-wand.c
$ copy compare.c compare-wand.c
$ call make compare-wand.c
$ copy composite.c composite-wand.c
$ call make composite-wand.c
$ copy display.c display-wand.c
$ call make display-wand.c
$ copy identify.c identify-wand.c
$ call make identify-wand.c
$ copy montage.c montage-wand.c
$ call make montage-wand.c
$ call Make magick-wand.c
$ call Make wand.c
$ call Make magick-image.c
$ set default [-.magickcore]
$ deass magickcore
$ deass magickwand
$library/create libMagick.olb -
  accelerate, animate, annotate, artifact, attribute, blob, cache, cache-view, -
  channel, cipher, client, coder, color, colormap, colorspace, compare, -
  composite, compress, configure, constitute, decorate, delegate, deprecate, -
  display, distort, draw, effect, enhance, exception, feature, fourier, fx, -
  gem, geometry, hashmap, histogram, identify, image, image-view, layer, list, -
  locale, log, magic, magick, matrix, memory, mime, module, monitor, montage, -
  morphology, opencl, option, paint, pixel, PreRvIcccm, profile, quantize, quantum, -
  quantum-export, quantum-import,random, registry, resample, resize, resource, -
  segment, semaphore, shear, signature, splay-tree, static, stream, string, -
  thread, timer, token, transform, threshold, type, utility, version, vms, -
  widget, xwindow, statistic, policy, prepress, property, xml-tree, -
   distribute-cache, vision,-
	[-.filters]analyze,[-.magickwand]drawing-wand, pixel-wand, wand-view, conjure, -
  convert,import, mogrify, animate-wand, compare-wand, composite-wand, -
  display-wand,identify-wand,montage-wand,magick-wand,wand,magick-image
$exit
$
$Make: subroutine
$!
$! Primitive MMS hack for DCL.
$!
$if (p1 .eqs. "") then exit
$source_file=f$search(f$parse(p1,".c"))
$if (source_file .nes. "")
$then
$  object_file=f$parse(source_file,,,"name")+".obj"
$  object_file=f$search( object_file )
$  if (object_file .nes. "")
$  then
$    object_time=f$file_attribute(object_file,"cdt")
$    source_time=f$file_attribute(source_file,"cdt")
$    if (f$cvtime(object_time) .lts. f$cvtime(source_time)) then -
$      object_file=""
$  endif
$  if (object_file .eqs. "")
$  then
$    write sys$output "Compiling ",p1
$    cc'compile_options'/include_directory=([-],[-.magickcore],[-.jpeg],[-.png], -
       [-.tiff],[-.ttf],[-.zlib]) 'source_file'  
$  endif
$endif
$exit
$endsubroutine
