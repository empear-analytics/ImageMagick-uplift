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

  MagickCore private methods of stream.c: the per-channel quantum writers of
  each storage type, from StreamCharAlphaIndexQuantum to StreamShortQuantum;
  included by that file only.
*/
#ifndef MAGICKCORE_STREAM_QUANTUM_PRIVATE_H
#define MAGICKCORE_STREAM_QUANTUM_PRIVATE_H

typedef enum
{
  UndefinedStreamChannel,
  SkippedStreamChannel,
  ReadStreamChannel
} StreamChannelStatus;

static StreamChannelStatus GetStreamAlphaIndexChannel(const Image *image,
  const QuantumType quantum,const Quantum *p,Quantum *value)
{
  switch (quantum)
  {
    case AlphaQuantum:
    {
      *value=GetPixelAlpha(image,p);
      return(ReadStreamChannel);
    }
    case OpacityQuantum:
    {
      *value=GetPixelOpacity(image,p);
      return(ReadStreamChannel);
    }
    case BlackQuantum:
    {
      if (image->colorspace == CMYKColorspace)
        {
          *value=GetPixelBlack(image,p);
          return(ReadStreamChannel);
        }
      return(SkippedStreamChannel);
    }
    case IndexQuantum:
    {
      *value=ClampToQuantum(GetPixelIntensity(image,p));
      return(ReadStreamChannel);
    }
    default:
    {
      *value=(Quantum) 0;
      return(UndefinedStreamChannel);
    }
  }
}

static StreamChannelStatus GetStreamChannel(const Image *image,
  const QuantumType quantum,const Quantum *p,Quantum *value)
{
  switch (quantum)
  {
    case RedQuantum:
    case CyanQuantum:
    {
      *value=GetPixelRed(image,p);
      return(ReadStreamChannel);
    }
    case GreenQuantum:
    case MagentaQuantum:
    {
      *value=GetPixelGreen(image,p);
      return(ReadStreamChannel);
    }
    case BlueQuantum:
    case YellowQuantum:
    {
      *value=GetPixelBlue(image,p);
      return(ReadStreamChannel);
    }
    default:
      return(GetStreamAlphaIndexChannel(image,quantum,p,value));
  }
}

static void StreamCharQuantum(const Image *image,const QuantumType quantum,
  const Quantum *p,unsigned char *q)
{
  Quantum
    value;

  if (GetStreamChannel(image,quantum,p,&value) == ReadStreamChannel)
    *q=ScaleQuantumToChar(value);
}

static StreamChannelStatus GetStreamRealChannel(const StreamRowInfo *row,
  const QuantumType quantum,const Quantum *p,double *value)
{
  double
    channel;

  if (quantum == IndexQuantum)
    channel=(double) GetPixelIntensity(row->image,p);
  else
    {
      Quantum
        pixel;

      StreamChannelStatus
        status;

      status=GetStreamChannel(row->image,quantum,p,&pixel);
      if (status != ReadStreamChannel)
        {
          *value=0;
          return(status);
        }
      channel=(double) pixel;
    }
  *value=(QuantumScale*channel)*row->quantum_info->scale+
    row->quantum_info->minimum;
  return(ReadStreamChannel);
}

static void StreamDoubleQuantum(const StreamRowInfo *row,
  const QuantumType quantum,const Quantum *p,double *q)
{
  double
    value;

  if (GetStreamRealChannel(row,quantum,p,&value) != SkippedStreamChannel)
    *q=(double) value;
}

static void StreamFloatQuantum(const StreamRowInfo *row,
  const QuantumType quantum,const Quantum *p,float *q)
{
  double
    value;

  if (GetStreamRealChannel(row,quantum,p,&value) != SkippedStreamChannel)
    *q=(float) value;
}

static void StreamLongQuantum(const Image *image,const QuantumType quantum,
  const Quantum *p,unsigned int *q)
{
  Quantum
    value;

  if (GetStreamChannel(image,quantum,p,&value) == ReadStreamChannel)
    *q=ScaleQuantumToLong(value);
}

static void StreamLongLongQuantum(const Image *image,const QuantumType quantum,
  const Quantum *p,MagickSizeType *q)
{
  Quantum
    value;

  StreamChannelStatus
    status;

  status=GetStreamChannel(image,quantum,p,&value);
  if (status == ReadStreamChannel)
    *q=ScaleQuantumToLongLong(value);
  else if (status == UndefinedStreamChannel)
    *q=0;
}

static void StreamQuantumQuantum(const Image *image,const QuantumType quantum,
  const Quantum *p,Quantum *q)
{
  Quantum
    value;

  if (GetStreamChannel(image,quantum,p,&value) != SkippedStreamChannel)
    *q=value;
}

static void StreamShortQuantum(const Image *image,const QuantumType quantum,
  const Quantum *p,unsigned short *q)
{
  Quantum
    value;

  if (GetStreamChannel(image,quantum,p,&value) == ReadStreamChannel)
    *q=ScaleQuantumToShort(value);
}

#endif
