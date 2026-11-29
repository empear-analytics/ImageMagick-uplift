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

  MagickCore private methods of xwindow-image.c: the XMakeImage window
  helpers, from IsImageBeyondDisplay to XDestroyWindowMatteImage; included
  by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_WINDOW_XIMAGE_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_WINDOW_XIMAGE_PRIVATE_H

static inline MagickBooleanType IsImageBeyondDisplay(Display *display,
  const XWindowInfo *window)
{
  return(((window->pixel_info->colors == 0) &&
    (window->image->rows > (unsigned long) XDisplayHeight(display,window->screen)) &&
    (window->image->columns > (unsigned long) XDisplayWidth(display,window->screen))) ?
    MagickTrue : MagickFalse);
}

static inline MagickBooleanType IsShapeWithinDisplay(Display *display,
  const XWindowInfo *window,const unsigned int width,const unsigned int height)
{
  return(((window->image->alpha_trait != UndefinedPixelTrait) &&
    ((int) width <= XDisplayWidth(display,window->screen)) &&
    ((int) height <= XDisplayHeight(display,window->screen))) ? MagickTrue :
    MagickFalse);
}

static inline MagickBooleanType IsLSBFirstXImage(const XImage *ximage)
{
  return(((ximage->byte_order == LSBFirst) || ((ximage->format == XYBitmap) &&
    (ximage->bitmap_bit_order == LSBFirst))) ? MagickTrue : MagickFalse);
}

static void XCropWindowImage(XWindowInfo *window,Image *image,
  ExceptionInfo *exception)
{
  Image
    *crop_image;

  RectangleInfo
    crop_info;

  /*
    Crop image.
  */
  window->image->page.x=0;
  window->image->page.y=0;
  (void) ParsePageGeometry(window->image,window->crop_geometry,
    &crop_info,exception);
  crop_image=CropImage(window->image,&crop_info,exception);
  if (crop_image != (Image *) NULL)
    {
      if (window->image != image)
        window->image=DestroyImage(window->image);
      window->image=crop_image;
      window->destroy=MagickTrue;
    }
}

static void XLogXImage(const XImage *ximage)
{
  (void) LogMagickEvent(X11Event,GetMagickModule(),"XImage:");
  (void) LogMagickEvent(X11Event,GetMagickModule(),"  width, height: %dx%d",
    ximage->width,ximage->height);
  (void) LogMagickEvent(X11Event,GetMagickModule(),"  format: %d",
    ximage->format);
  (void) LogMagickEvent(X11Event,GetMagickModule(),"  byte order: %d",
    ximage->byte_order);
  (void) LogMagickEvent(X11Event,GetMagickModule(),
    "  bitmap unit, bit order, pad: %d %d %d",ximage->bitmap_unit,
    ximage->bitmap_bit_order,ximage->bitmap_pad);
  (void) LogMagickEvent(X11Event,GetMagickModule(),"  depth: %d",
    ximage->depth);
  (void) LogMagickEvent(X11Event,GetMagickModule(),"  bytes per line: %d",
    ximage->bytes_per_line);
  (void) LogMagickEvent(X11Event,GetMagickModule(),"  bits per pixel: %d",
    ximage->bits_per_pixel);
  (void) LogMagickEvent(X11Event,GetMagickModule(),
    "  red, green, blue masks: 0x%lx 0x%lx 0x%lx",ximage->red_mask,
    ximage->green_mask,ximage->blue_mask);
}

static void XDestroyWindowXImage(Display *display,XWindowInfo *window)
{
  /*
    Destroy previous X image.
  */
#if defined(MAGICKCORE_HAVE_SHARED_MEMORY)
  if (window->segment_info != (XShmSegmentInfo *) NULL)
    {
      XShmSegmentInfo
        *segment_info;

      segment_info=(XShmSegmentInfo *) window->segment_info;
      if (segment_info[0].shmid >= 0)
        {
          (void) XSync(display,MagickFalse);
          (void) XShmDetach(display,&segment_info[0]);
          (void) XSync(display,MagickFalse);
          if (segment_info[0].shmaddr != (char *) NULL)
            (void) shmdt(segment_info[0].shmaddr);
          (void) shmctl(segment_info[0].shmid,IPC_RMID,0);
          segment_info[0].shmid=(-1);
          segment_info[0].shmaddr=(char *) NULL;
          window->ximage->data=(char *) NULL;
      }
    }
#endif
  if (window->ximage->data != (char *) NULL)
    free(window->ximage->data);
  window->ximage->data=(char *) NULL;
  XDestroyImage(window->ximage);
  window->ximage=(XImage *) NULL;
}

static XImage *XCreateMatteXImage(Display *display,
  const XWindowInfo *window,const unsigned int width,
  const unsigned int height)
{
  XImage
    *matte_image;

  /*
    Create matte image.
  */
  matte_image=XCreateImage(display,window->visual,1,XYBitmap,0,
    (char *) NULL,width,height,XBitmapPad(display),0);
  if ((GetLogEventMask() & X11Event) != 0)
    {
      (void) LogMagickEvent(X11Event,GetMagickModule(),"Matte Image:");
      (void) LogMagickEvent(X11Event,GetMagickModule(),
        "  width, height: %dx%d",matte_image->width,matte_image->height);
    }
  if (matte_image != (XImage *) NULL)
    {
      /*
        Allocate matte image pixel data.
      */
      matte_image->data=(char *) malloc((size_t)
        (matte_image->bytes_per_line*matte_image->depth*
        matte_image->height));
      if (matte_image->data == (char *) NULL)
        {
          XDestroyImage(matte_image);
          matte_image=(XImage *) NULL;
        }
    }
  return(matte_image);
}

static void XDestroyWindowMatteImage(XWindowInfo *window)
{
  /*
    Free matte image.
  */
  if (window->matte_image->data != (char *) NULL)
    free(window->matte_image->data);
  window->matte_image->data=(char *) NULL;
  XDestroyImage(window->matte_image);
  window->matte_image=(XImage *) NULL;
}

#endif
