/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%     AAA    CCCC   CCCC  EEEEE  L      EEEEE  RRRR    AAA   TTTTT  EEEEE     %
%    A   A  C      C      E      L      E      R   R  A   A    T    E         %
%    AAAAA  C      C      EEE    L      EEE    RRRR   AAAAA    T    EEE       %
%    A   A  C      C      E      L      E      R R    A   A    T    E         %
%    A   A   CCCC   CCCC  EEEEE  LLLLL  EEEEE  R  R   A   A    T    EEEEE     %
%                                                                             %
%               U   U  N   N  SSSSS  H   H   AAA   RRRR   PPPP                %
%               U   U  NN  N  SS     H   H  A   A  R   R  P   P               %
%               U   U  N N N   SSS   HHHHH  AAAAA  RRRR   PPPP                %
%               U   U  N  NN     SS  H   H  A   A  R R    P                   %
%                UUU   N   N  SSSSS  H   H  A   A  R  R   P                   %
%                                                                             %
%                                                                             %
%              MagickCore OpenCL Accelerated Unsharp Mask Method              %
%                                                                             %
%                              Software Design                                %
%                                  Cristy                                     %
%                               SiuChi Chan                                   %
%                              Guansong Zhang                                 %
%                               January 2010                                  %
%                               Dirk Lemstra                                  %
%                                April 2016                                   %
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
*/

/*
Include declarations.
*/
#include "MagickCore/studio.h"
#include "MagickCore/accelerate-private.h"
#include "MagickCore/artifact.h"
#include "MagickCore/cache.h"
#include "MagickCore/cache-private.h"
#include "MagickCore/cache-view.h"
#include "MagickCore/color-private.h"
#include "MagickCore/delegate-private.h"
#include "MagickCore/enhance.h"
#include "MagickCore/exception.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/gem.h"
#include "MagickCore/image.h"
#include "MagickCore/image-private.h"
#include "MagickCore/linked-list.h"
#include "MagickCore/list.h"
#include "MagickCore/memory_.h"
#include "MagickCore/monitor-private.h"
#include "MagickCore/opencl.h"
#include "MagickCore/opencl-private.h"
#include "MagickCore/option.h"
#include "MagickCore/pixel-accessor.h"
#include "MagickCore/prepress.h"
#include "MagickCore/quantize.h"
#include "MagickCore/quantum-private.h"
#include "MagickCore/random_.h"
#include "MagickCore/random-private.h"
#include "MagickCore/registry.h"
#include "MagickCore/resize.h"
#include "MagickCore/resize-private.h"
#include "MagickCore/semaphore.h"
#include "MagickCore/splay-tree.h"
#include "MagickCore/statistic.h"
#include "MagickCore/string_.h"
#include "MagickCore/string-private.h"
#include "MagickCore/token.h"
#include "MagickCore/accelerate-core-private.h"
#include "MagickCore/accelerate-blur-private.h"
#if defined(MAGICKCORE_OPENCL_SUPPORT)

#include "MagickCore/accelerate-unsharp-args-private.h"

typedef struct _UnsharpResources
{
  cl_command_queue
    queue;

  cl_kernel
    blurRowKernel,
    unsharpMaskBlurColumnKernel;

  cl_mem
    filteredImageBuffer,
    imageBuffer,
    imageKernelBuffer,
    tempImageBuffer;

  cl_uint
    imageColumns,
    imageRows,
    kernelWidth,
    number_channels;

  float
    fGain,
    fThreshold;

  Image
    *filteredImage;

  int
    chunkSize;

  MagickBooleanType
    outputReady;

  MagickCLDevice
    device;
} UnsharpResources;

static void ReleaseUnsharpResources(UnsharpResources *r)
{
  ReleaseOpenCLBuffer(r->imageBuffer);
  ReleaseOpenCLBuffer(r->filteredImageBuffer);
  ReleaseOpenCLBuffer(r->tempImageBuffer);
  ReleaseOpenCLBuffer(r->imageKernelBuffer);
  ReleaseKernel(r->blurRowKernel);
  ReleaseKernel(r->unsharpMaskBlurColumnKernel);
  ReleaseAccelerateQueue(r->device,r->queue);
  r->filteredImage=DestroyUnfinishedImage(r->outputReady,r->filteredImage);
}

static MagickBooleanType AcquireUnsharpBlurResources(const Image *image,
  UnsharpResources *r,ExceptionInfo *exception)
{
  size_t
    length;

  length=image->columns*image->rows;
  r->tempImageBuffer=CreateOpenCLBuffer(r->device,CL_MEM_READ_WRITE,length*
    sizeof(cl_float4),NULL);
  if (r->tempImageBuffer == (cl_mem) NULL)
  {
    (void) OpenCLThrowMagickException(r->device,exception,GetMagickModule(),
      ResourceLimitWarning,"CreateOpenCLBuffer failed.",".");
    return(MagickFalse);
  }

  r->blurRowKernel=AcquireOpenCLKernel(r->device,"BlurRow");
  if (r->blurRowKernel == (cl_kernel) NULL)
  {
    (void) OpenCLThrowMagickException(r->device,exception,GetMagickModule(),
      ResourceLimitWarning,"AcquireOpenCLKernel failed.",".");
    return(MagickFalse);
  }

  r->unsharpMaskBlurColumnKernel=AcquireOpenCLKernel(r->device,
    "UnsharpMaskBlurColumn");
  if (r->unsharpMaskBlurColumnKernel == (cl_kernel) NULL)
  {
    (void) OpenCLThrowMagickException(r->device,exception,GetMagickModule(),
      ResourceLimitWarning,"AcquireOpenCLKernel failed.",".");
    return(MagickFalse);
  }
  return(MagickTrue);
}

static MagickBooleanType RunUnsharpRowPass(const Image *image,
  const cl_int channel_mask,UnsharpResources *r,ExceptionInfo *exception)
{
  cl_int
    status;

  size_t
    gsize[2],
    lsize[2];

  r->number_channels=(cl_uint) image->number_channels;
  r->imageColumns=(cl_uint) image->columns;
  r->imageRows=(cl_uint) image->rows;

  r->chunkSize = 256;

  {
    const UnsharpRowArgs args = { r->blurRowKernel, r->imageBuffer,
      r->number_channels, channel_mask, r->imageKernelBuffer, r->kernelWidth,
      r->imageColumns, r->imageRows, r->chunkSize, r->tempImageBuffer };

    status=SetUnsharpRowArgs(&args);
  }
  if (status != CL_SUCCESS)
  {
    (void) OpenCLThrowMagickException(r->device,exception,GetMagickModule(),
      ResourceLimitWarning,"clEnv->library->clSetKernelArg failed.",".");
    return(MagickFalse);
  }

  gsize[0]=r->chunkSize*((image->columns+r->chunkSize-1)/r->chunkSize);
  gsize[1]=image->rows;
  lsize[0]=r->chunkSize;
  lsize[1]=1;
  {
    const OpenCLKernelLaunch enqueue = { r->queue, r->blurRowKernel, 2,
      (const size_t *) NULL, gsize, lsize, image, r->filteredImage,
      MagickFalse };

    r->outputReady=EnqueueOpenCLKernel(&enqueue,exception);
  }
  return(MagickTrue);
}

static MagickBooleanType RunUnsharpColumnPass(const Image *image,
  const cl_int channel_mask,UnsharpResources *r,ExceptionInfo *exception)
{
  cl_int
    status;

  size_t
    gsize[2],
    lsize[2];

  {
    const UnsharpColumnArgs args = { r->unsharpMaskBlurColumnKernel,
      r->imageBuffer, r->tempImageBuffer, r->number_channels, channel_mask,
      r->imageColumns, r->imageRows, r->chunkSize, r->kernelWidth,
      r->imageKernelBuffer, r->fGain, r->fThreshold, r->filteredImageBuffer };

    status=SetUnsharpColumnArgs(&args);
  }
  if (status != CL_SUCCESS)
  {
    (void) OpenCLThrowMagickException(r->device,exception,GetMagickModule(),
      ResourceLimitWarning,"clEnv->library->clSetKernelArg failed.",".");
    return(MagickFalse);
  }

  gsize[0]=image->columns;
  gsize[1]=r->chunkSize*((image->rows+r->chunkSize-1)/r->chunkSize);
  lsize[0]=1;
  lsize[1]=r->chunkSize;
  {
    const OpenCLKernelLaunch enqueue = { r->queue,
      r->unsharpMaskBlurColumnKernel, 2, (const size_t *) NULL, gsize, lsize,
      image, r->filteredImage, MagickFalse };

    r->outputReady=EnqueueOpenCLKernel(&enqueue,exception);
  }
  return(MagickTrue);
}

static Image *ComputeUnsharpMaskImage(const Image *image,MagickCLEnv clEnv,
  const AccelerateUnsharpRequest *request,ExceptionInfo *exception)
{
  cl_int
    channel_mask=get32BitChannelValue(image->channel_mask);

  UnsharpResources
    r;

  const AccelerateBufferTargets
    targets = { &r.device, &r.queue, &r.filteredImage, &r.imageBuffer,
      &r.filteredImageBuffer };

  const BlurKernelGeometry geometry = { request->radius, request->sigma };

  r.blurRowKernel=NULL;
  r.unsharpMaskBlurColumnKernel=NULL;
  r.imageKernelBuffer=NULL;
  r.tempImageBuffer=NULL;
  r.outputReady=MagickFalse;
  r.queue=NULL;
  r.filteredImage=NULL;
  r.imageBuffer=NULL;
  r.filteredImageBuffer=NULL;

  if (AcquireAccelerateBuffers(clEnv,image,exception,&targets) == MagickFalse)
    goto cleanup;

  r.imageKernelBuffer=createKernelInfo(r.device,&geometry,&r.kernelWidth,
    exception);

  if (AcquireUnsharpBlurResources(image,&r,exception) == MagickFalse)
    goto cleanup;

  if (RunUnsharpRowPass(image,channel_mask,&r,exception) == MagickFalse)
    goto cleanup;

  r.chunkSize=256;
  r.fGain=(float) request->gain;
  r.fThreshold=(float) request->threshold;

  if (RunUnsharpColumnPass(image,channel_mask,&r,exception) == MagickFalse)
    goto cleanup;

cleanup:

  ReleaseUnsharpResources(&r);

  return(r.filteredImage);
}

typedef struct _UnsharpMaskArgs
{
  cl_kernel
    unsharpMaskKernel;

  cl_mem
    imageBuffer;

  cl_uint
    number_channels;

  cl_int
    channel_mask;

  cl_mem
    imageKernelBuffer;

  cl_uint
    kernelWidth;

  cl_uint
    imageColumns;

  cl_uint
    imageRows;

  float
    fGain;

  float
    fThreshold;

  cl_mem
    filteredImageBuffer;
} UnsharpMaskArgs;

static cl_int SetUnsharpMaskArgs(const UnsharpMaskArgs *args)
{
  const cl_kernel
    unsharpMaskKernel = args->unsharpMaskKernel;

  const cl_mem
    imageBuffer = args->imageBuffer;

  const cl_uint
    number_channels = args->number_channels;

  const cl_int
    channel_mask = args->channel_mask;

  const cl_mem
    imageKernelBuffer = args->imageKernelBuffer;

  const cl_uint
    kernelWidth = args->kernelWidth;

  const cl_uint
    imageColumns = args->imageColumns;

  const cl_uint
    imageRows = args->imageRows;

  const float
    fGain = args->fGain;

  const float
    fThreshold = args->fThreshold;

  const cl_mem
    filteredImageBuffer = args->filteredImageBuffer;

  cl_int
    status;

  size_t
    i;

  i=0;
  status =SetOpenCLKernelArg(unsharpMaskKernel,i++,sizeof(cl_mem),(void *)&imageBuffer);
  status|=SetOpenCLKernelArg(unsharpMaskKernel,i++,sizeof(cl_uint),(void *)&number_channels);
  status|=SetOpenCLKernelArg(unsharpMaskKernel,i++,sizeof(cl_int),&channel_mask);
  status|=SetOpenCLKernelArg(unsharpMaskKernel,i++,sizeof(cl_mem),(void *)&imageKernelBuffer);
  status|=SetOpenCLKernelArg(unsharpMaskKernel,i++,sizeof(cl_uint),(void *)&kernelWidth);
  status|=SetOpenCLKernelArg(unsharpMaskKernel,i++,sizeof(cl_uint),(void *)&imageColumns);
  status|=SetOpenCLKernelArg(unsharpMaskKernel,i++,sizeof(cl_uint),(void *)&imageRows);
  status|=SetOpenCLKernelArg(unsharpMaskKernel,i++,sizeof(cl_float4)*(8 * (32 + kernelWidth)),(void *) NULL);
  status|=SetOpenCLKernelArg(unsharpMaskKernel,i++,sizeof(float),(void *)&fGain);
  status|=SetOpenCLKernelArg(unsharpMaskKernel,i++,sizeof(float),(void *)&fThreshold);
  status|=SetOpenCLKernelArg(unsharpMaskKernel,i++,sizeof(cl_mem),(void *)&filteredImageBuffer);
  return(status);
}

typedef struct _UnsharpMaskResources
{
  cl_command_queue
    queue;

  cl_kernel
    unsharpMaskKernel;

  cl_mem
    filteredImageBuffer,
    imageBuffer,
    imageKernelBuffer;

  cl_uint
    imageColumns,
    imageRows,
    kernelWidth,
    number_channels;

  float
    fGain,
    fThreshold;

  Image
    *filteredImage;

  MagickBooleanType
    outputReady;

  MagickCLDevice
    device;

  const AccelerateUnsharpRequest
    *request;
} UnsharpMaskResources;

static MagickBooleanType RunUnsharpMaskPass(const Image *image,
  const cl_int channel_mask,UnsharpMaskResources *r,ExceptionInfo *exception)
{
  cl_int
    status;

  size_t
    gsize[2],
    lsize[2];

  r->unsharpMaskKernel=AcquireOpenCLKernel(r->device,"UnsharpMask");
  if (r->unsharpMaskKernel == NULL)
  {
    (void) OpenCLThrowMagickException(r->device,exception,GetMagickModule(),
      ResourceLimitWarning,"AcquireOpenCLKernel failed.",".");
    return(MagickFalse);
  }

  r->imageColumns=(cl_uint) image->columns;
  r->imageRows=(cl_uint) image->rows;
  r->number_channels=(cl_uint) image->number_channels;
  r->fGain=(float) r->request->gain;
  r->fThreshold=(float) r->request->threshold;

  {
    const UnsharpMaskArgs args = { r->unsharpMaskKernel, r->imageBuffer,
      r->number_channels, channel_mask, r->imageKernelBuffer, r->kernelWidth,
      r->imageColumns, r->imageRows, r->fGain, r->fThreshold,
      r->filteredImageBuffer };

    status=SetUnsharpMaskArgs(&args);
  }
  if (status != CL_SUCCESS)
  {
    (void) OpenCLThrowMagickException(r->device,exception,GetMagickModule(),
      ResourceLimitWarning,"SetOpenCLKernelArg failed.",".");
    return(MagickFalse);
  }

  gsize[0]=((image->columns + 7) / 8)*8;
  gsize[1]=((image->rows + 31) / 32)*32;
  lsize[0]=8;
  lsize[1]=32;
  {
    const OpenCLKernelLaunch enqueue = { r->queue, r->unsharpMaskKernel, 2,
      (const size_t *) NULL, gsize, lsize, image, r->filteredImage,
      MagickFalse };

    r->outputReady=EnqueueOpenCLKernel(&enqueue,exception);
  }
  return(MagickTrue);
}

static Image *ComputeUnsharpMaskImageSingle(const Image *image,
  MagickCLEnv clEnv,const AccelerateUnsharpRequest *request,
  ExceptionInfo *exception)
{
  cl_int
    channel_mask=get32BitChannelValue(image->channel_mask);

  UnsharpMaskResources
    r;

  const AccelerateBufferTargets
    targets = { &r.device, &r.queue, &r.filteredImage, &r.imageBuffer,
      &r.filteredImageBuffer };

  const BlurKernelGeometry geometry = { request->radius, request->sigma };

  r.request=request;
  r.unsharpMaskKernel=NULL;
  r.imageKernelBuffer=NULL;
  r.outputReady=MagickFalse;
  r.queue=NULL;
  r.filteredImage=NULL;
  r.imageBuffer=NULL;
  r.filteredImageBuffer=NULL;

  if (AcquireAccelerateBuffers(clEnv,image,exception,&targets) == MagickFalse)
    goto cleanup;

  r.imageKernelBuffer=createKernelInfo(r.device,&geometry,&r.kernelWidth,
    exception);

  if (RunUnsharpMaskPass(image,channel_mask,&r,exception) == MagickFalse)
    goto cleanup;

cleanup:

  ReleaseOpenCLBuffer(r.imageBuffer);
  ReleaseOpenCLBuffer(r.filteredImageBuffer);
  ReleaseOpenCLBuffer(r.imageKernelBuffer);
  ReleaseKernel(r.unsharpMaskKernel);
  ReleaseAccelerateQueue(r.device,r.queue);
  r.filteredImage=DestroyUnfinishedImage(r.outputReady,r.filteredImage);

  return(r.filteredImage);
}

/*
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%                                                                             %
%                                                                             %
%                                                                             %
%     A c c e l e r a t e U n s h a r p M a s k I m a g e                     %
%                                                                             %
%                                                                             %
%                                                                             %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
*/

MagickPrivate Image *AccelerateUnsharpMaskImage(const Image *image,
  const AccelerateUnsharpRequest *request,ExceptionInfo *exception)
{
  const double
    radius = request->radius;

  Image
    *filteredImage;

  MagickCLEnv
    clEnv;

  assert(image != NULL);
  assert(exception != (ExceptionInfo *) NULL);

  if (checkAccelerateCondition(image) == MagickFalse)
    return((Image *) NULL);

  clEnv=getOpenCLEnvironment(exception);
  if (clEnv == (MagickCLEnv) NULL)
    return((Image *) NULL);

  if (radius < 12.1)
    filteredImage=ComputeUnsharpMaskImageSingle(image,clEnv,request,
      exception);
  else
    filteredImage=ComputeUnsharpMaskImage(image,clEnv,request,exception);
  return(filteredImage);
}
#endif /* MAGICKCORE_OPENCL_SUPPORT */
