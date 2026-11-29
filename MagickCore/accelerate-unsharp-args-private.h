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

  MagickCore private methods of accelerate-unsharp.c: the argument structs
  and the kernel-argument setters of the two-pass unsharp mask (the
  BlurRow and UnsharpMaskBlurColumn kernels); included by that file only,
  inside its MAGICKCORE_OPENCL_SUPPORT conditional.
*/
#ifndef MAGICKCORE_ACCELERATE_UNSHARP_ARGS_PRIVATE_H
#define MAGICKCORE_ACCELERATE_UNSHARP_ARGS_PRIVATE_H

typedef struct _UnsharpColumnArgs
{
  cl_kernel
    unsharpMaskBlurColumnKernel;

  cl_mem
    imageBuffer;

  cl_mem
    tempImageBuffer;

  cl_uint
    number_channels;

  cl_int
    channel_mask;

  cl_uint
    imageColumns;

  cl_uint
    imageRows;

  int
    chunkSize;

  cl_uint
    kernelWidth;

  cl_mem
    imageKernelBuffer;

  float
    fGain;

  float
    fThreshold;

  cl_mem
    filteredImageBuffer;
} UnsharpColumnArgs;

static cl_int SetUnsharpColumnArgs(const UnsharpColumnArgs *args)
{
  const cl_kernel
    unsharpMaskBlurColumnKernel = args->unsharpMaskBlurColumnKernel;

  const cl_mem
    imageBuffer = args->imageBuffer;

  const cl_mem
    tempImageBuffer = args->tempImageBuffer;

  const cl_uint
    number_channels = args->number_channels;

  const cl_int
    channel_mask = args->channel_mask;

  const cl_uint
    imageColumns = args->imageColumns;

  const cl_uint
    imageRows = args->imageRows;

  const int
    chunkSize = args->chunkSize;

  const cl_uint
    kernelWidth = args->kernelWidth;

  const cl_mem
    imageKernelBuffer = args->imageKernelBuffer;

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
  status =SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,sizeof(cl_mem),(void *)&imageBuffer);
  status|=SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,sizeof(cl_mem),(void *)&tempImageBuffer);
  status|=SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,sizeof(cl_uint),&number_channels);
  status|=SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,sizeof(cl_int),&channel_mask);
  status|=SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,sizeof(cl_uint),(void *)&imageColumns);
  status|=SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,sizeof(cl_uint),(void *)&imageRows);
  status|=SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,(chunkSize+kernelWidth-1)*sizeof(cl_float4),NULL);
  status|=SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,kernelWidth*sizeof(float),NULL);
  status|=SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,sizeof(cl_mem),(void *)&imageKernelBuffer);
  status|=SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,sizeof(cl_uint),(void *)&kernelWidth);
  status|=SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,sizeof(float),(void *)&fGain);
  status|=SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,sizeof(float),(void *)&fThreshold);
  status|=SetOpenCLKernelArg(unsharpMaskBlurColumnKernel,i++,sizeof(cl_mem),(void *)&filteredImageBuffer);
  return(status);
}

typedef struct _UnsharpRowArgs
{
  cl_kernel
    blurRowKernel;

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

  int
    chunkSize;

  cl_mem
    tempImageBuffer;
} UnsharpRowArgs;

static cl_int SetUnsharpRowArgs(const UnsharpRowArgs *args)
{
  const cl_kernel
    blurRowKernel = args->blurRowKernel;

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

  const int
    chunkSize = args->chunkSize;

  const cl_mem
    tempImageBuffer = args->tempImageBuffer;

  cl_int
    status;

  size_t
    i;

  i=0;
  status =SetOpenCLKernelArg(blurRowKernel,i++,sizeof(cl_mem),(void *)&imageBuffer);
  status|=SetOpenCLKernelArg(blurRowKernel,i++,sizeof(cl_uint),&number_channels);
  status|=SetOpenCLKernelArg(blurRowKernel,i++,sizeof(cl_int),&channel_mask);
  status|=SetOpenCLKernelArg(blurRowKernel,i++,sizeof(cl_mem),(void *)&imageKernelBuffer);
  status|=SetOpenCLKernelArg(blurRowKernel,i++,sizeof(cl_uint),(void *)&kernelWidth);
  status|=SetOpenCLKernelArg(blurRowKernel,i++,sizeof(cl_uint),(void *)&imageColumns);
  status|=SetOpenCLKernelArg(blurRowKernel,i++,sizeof(cl_uint),(void *)&imageRows);
  status|=SetOpenCLKernelArg(blurRowKernel,i++,sizeof(cl_float4)*(chunkSize+kernelWidth),(void *) NULL);
  status|=SetOpenCLKernelArg(blurRowKernel,i++,sizeof(cl_mem),(void *)&tempImageBuffer);
  return(status);
}

#endif
