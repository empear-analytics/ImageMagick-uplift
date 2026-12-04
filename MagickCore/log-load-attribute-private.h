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

  MagickCore private methods of log.c: the log configuration attribute
  helpers, SetLogString to ReadLogAttributeValue; included by
  log-load-private.h only, inside its !MAGICKCORE_ZERO_CONFIGURATION_SUPPORT
  conditional.
*/
#ifndef MAGICKCORE_LOG_LOAD_ATTRIBUTE_PRIVATE_H
#define MAGICKCORE_LOG_LOAD_ATTRIBUTE_PRIVATE_H

static void SetLogString(char **target,const char *token)
{
  if (*target != (char *) NULL)
    *target=(char *) RelinquishMagickMemory(*target);
  *target=ConstantString(token);
}

static void SetLogGenerations(LogInfo *log_info,const char *token)
{
  if (LocaleCompare(token,"unlimited") == 0)
    log_info->generations=(~0UL);
  else
    log_info->generations=StringToUnsignedLong(token);
}

static void SetLogLimit(LogInfo *log_info,const char *token)
{
  if (LocaleCompare(token,"unlimited") == 0)
    {
      log_info->limit=(~0UL);
      return;
    }
  log_info->limit=StringToMagickSizeType(token,100.0);
  if (log_info->limit < 1024)
    log_info->limit=1024*1024*StringToUnsignedLong(token);
}

static void SetLogInfoAttribute(LogInfo *log_info,const char *keyword,
  const char *token)
{
  if (LocaleCompare((char *) keyword,"events") == 0)
    log_info->event_mask=(LogEventType) (log_info->event_mask |
      ParseCommandOption(MagickLogEventOptions,MagickTrue,token));
  else if (LocaleCompare((char *) keyword,"filename") == 0)
    SetLogString(&log_info->filename,token);
  else if (LocaleCompare((char *) keyword,"format") == 0)
    SetLogString(&log_info->format,token);
  else if (LocaleCompare((char *) keyword,"generations") == 0)
    SetLogGenerations(log_info,token);
  else if (LocaleCompare((char *) keyword,"limit") == 0)
    SetLogLimit(log_info,token);
  else if (LocaleCompare((char *) keyword,"output") == 0)
    log_info->handler_mask=(LogHandlerType)
      (log_info->handler_mask | ParseLogHandlers(token));
}

static MagickBooleanType SkipMarkupElement(const char *keyword,const char **q,
  const size_t extent,char *token)
{
  if (LocaleNCompare(keyword,"<!DOCTYPE",9) == 0)
    *q=SkipDoctypeElement(*q);
  else
    if (LocaleNCompare(keyword,"<!--",4) == 0)
      *q=SkipCommentElement(*q,extent,token);
    else
      return(MagickFalse);
  return(MagickTrue);
}

static MagickBooleanType ReadLogAttributeValue(const char **q,
  const size_t extent,char *token)
{
  (void) GetNextToken(*q,(const char **) NULL,extent,token);
  if (*token != '=')
    return(MagickFalse);
  (void) GetNextToken(*q,q,extent,token);
  (void) GetNextToken(*q,q,extent,token);
  return(MagickTrue);
}

#endif
