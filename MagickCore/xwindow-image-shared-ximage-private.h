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

  MagickCore private methods of xwindow-image.c: the XMakeImage
  shared-memory and data helpers, from XAttachSharedXImage to
  XAllocateSharedSegment; included by that file only.
*/
#ifndef MAGICKCORE_XWINDOW_IMAGE_SHARED_XIMAGE_PRIVATE_H
#define MAGICKCORE_XWINDOW_IMAGE_SHARED_XIMAGE_PRIVATE_H

static XImage *XAttachSharedXImage(Display *display,XWindowInfo *window,
  XImage *ximage)
{
  /*
    Allocate X image pixel data.
  */
#if defined(MAGICKCORE_HAVE_SHARED_MEMORY)
  if (window->shared_memory)
    {
      Status
        status;

      XShmSegmentInfo
        *segment_info;

      (void) XSync(display,MagickFalse);
      xerror_alert=MagickFalse;
      segment_info=(XShmSegmentInfo *) window->segment_info;
      ximage->data=segment_info[1].shmaddr;
      segment_info[1].readOnly=MagickFalse;
      status=XShmAttach(display,&segment_info[1]);
      XSyncAttachedSegment(display,status);
      if ((status == False) || (xerror_alert != MagickFalse))
        {
          window->shared_memory=MagickFalse;
          if (status != False)
            XShmDetach(display,&segment_info[1]);
          ximage->data=NULL;
          XDestroyImage(ximage);
          ximage=(XImage *) NULL;
          XRemoveSharedSegment(segment_info);
        }
    }
#endif
  return(ximage);
}

static void XAcquireXYBitmapData(XImage *ximage)
{
  ximage->data=(char *) AcquireQuantumMemory((size_t)
    ximage->bytes_per_line,(size_t) (ximage->depth*ximage->height));
  if (ximage->data != (char *) NULL)
    (void) memset(ximage->data,0,(size_t)
      (ximage->bytes_per_line*ximage->depth*ximage->height));
}

static void XAcquireZPixmapData(XImage *ximage)
{
  ximage->data=(char *) AcquireQuantumMemory((size_t)
    ximage->bytes_per_line,(size_t) ximage->height);
  if (ximage->data != (char *) NULL)
    (void) memset(ximage->data,0,(size_t)
      (ximage->bytes_per_line*ximage->height));
}

static void XAcquireXImageData(XImage *ximage)
{
  if (ximage->format == XYBitmap)
    XAcquireXYBitmapData(ximage);
  else
    XAcquireZPixmapData(ximage);
}

static inline MagickBooleanType IsShapedImageWindow(const XWindowInfo *window)
{
  return(((window->shape != MagickFalse) && (window->image != (Image *) NULL)) ?
    MagickTrue : MagickFalse);
}

#define CheckOverflowException(length,width,height) \
  (((height) != 0) && ((length)/((size_t) height) != ((size_t) width)))

#if defined(MAGICKCORE_HAVE_SHARED_MEMORY)
static XImage *XDiscardSharedXImage(XImage *ximage,
  XShmSegmentInfo *segment_info)
{
  if (ximage != (XImage *) NULL)
    XDestroyImage(ximage);
  ximage=(XImage *) NULL;
  if (segment_info[1].shmaddr)
    {
      (void) shmdt(segment_info[1].shmaddr);
      segment_info[1].shmaddr=(char *) NULL;
    }
  if (segment_info[1].shmid >= 0)
    {
      (void) shmctl(segment_info[1].shmid,IPC_RMID,0);
      segment_info[1].shmid=(-1);
    }
  return(ximage);
}

static XImage *XAllocateSharedSegment(XWindowInfo *window,
  XShmSegmentInfo *segment_info,XImage *ximage)
{
  size_t
    length;

  length=0;
  if (ximage == (XImage *) NULL)
    window->shared_memory=MagickFalse;
  else
    {
      length=(size_t) (ximage->bytes_per_line*ximage->height);
      if (CheckOverflowException(length,ximage->bytes_per_line,ximage->height))
        window->shared_memory=MagickFalse;
    }
  if (window->shared_memory != MagickFalse)
    segment_info[1].shmid=shmget(IPC_PRIVATE,length,IPC_CREAT | 0777);
  if (window->shared_memory != MagickFalse)
    segment_info[1].shmaddr=(char *) shmat(segment_info[1].shmid,0,0);
  if (segment_info[1].shmid < 0)
    window->shared_memory=MagickFalse;
  if (window->shared_memory != MagickFalse)
    (void) shmctl(segment_info[1].shmid,IPC_RMID,0);
  else
    ximage=XDiscardSharedXImage(ximage,segment_info);
  return(ximage);
}
#endif

#endif
