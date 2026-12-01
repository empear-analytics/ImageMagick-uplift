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

  MagickCore private methods of option.c: the CommandOptionTables table,
  with GetOptionInfo and IsUnknownSeparatedToken; included by that file
  only.
*/
#ifndef MAGICKCORE_OPTION_TABLE_PRIVATE_H
#define MAGICKCORE_OPTION_TABLE_PRIVATE_H


typedef struct _CommandOptionTable
{
  CommandOption
    option;

  const OptionInfo
    *info;
} CommandOptionTable;

static const CommandOptionTable
  CommandOptionTables[] =
  {
    { MagickAlignOptions, AlignOptions },
    { MagickAlphaChannelOptions, AlphaChannelOptions },
    { MagickAutoThresholdOptions, AutoThresholdOptions },
    { MagickBooleanOptions, BooleanOptions },
    { MagickCacheOptions, CacheOptions },
    { MagickChannelOptions, ChannelOptions },
    { MagickClassOptions, ClassOptions },
    { MagickCLIOptions, CLIOptions },
    { MagickClipPathOptions, ClipPathOptions },
    { MagickColorspaceOptions, ColorspaceOptions },
    { MagickCommandOptions, CommandOptions },
    { MagickComplianceOptions, ComplianceOptions },
    { MagickComplexOptions, ComplexOptions },
    { MagickComposeOptions, ComposeOptions },
    { MagickCompressOptions, CompressOptions },
    { MagickDataTypeOptions, DataTypeOptions },
    { MagickDebugOptions, LogEventOptions },
    { MagickDecorateOptions, DecorateOptions },
    { MagickDirectionOptions, DirectionOptions },
    { MagickDisposeOptions, DisposeOptions },
    { MagickDistortOptions, DistortOptions },
    { MagickDitherOptions, DitherOptions },
    { MagickEndianOptions, EndianOptions },
    { MagickEvaluateOptions, EvaluateOptions },
    { MagickFillRuleOptions, FillRuleOptions },
    { MagickFilterOptions, FilterOptions },
    { MagickFunctionOptions, FunctionOptions },
    { MagickGradientOptions, GradientOptions },
    { MagickGravityOptions, GravityOptions },
    { MagickIlluminantOptions, IlluminantOptions },
    { MagickIntentOptions, IntentOptions },
    { MagickInterlaceOptions, InterlaceOptions },
    { MagickInterpolateOptions, InterpolateOptions },
    { MagickKernelOptions, KernelOptions },
    { MagickLayerOptions, LayerOptions },
    { MagickLineCapOptions, LineCapOptions },
    { MagickLineJoinOptions, LineJoinOptions },
    { MagickListOptions, ListOptions },
    { MagickLogEventOptions, LogEventOptions },
    { MagickMetricOptions, MetricOptions },
    { MagickMethodOptions, MethodOptions },
    { MagickModeOptions, ModeOptions },
    { MagickMorphologyOptions, MorphologyOptions },
    { MagickNoiseOptions, NoiseOptions },
    { MagickOrientationOptions, OrientationOptions },
    { MagickPixelChannelOptions, PixelChannelOptions },
    { MagickPixelIntensityOptions, PixelIntensityOptions },
    { MagickPixelMaskOptions, PixelMaskOptions },
    { MagickPixelTraitOptions, PixelTraitOptions },
    { MagickPolicyDomainOptions, PolicyDomainOptions },
    { MagickPolicyRightsOptions, PolicyRightsOptions },
    { MagickPreviewOptions, PreviewOptions },
    { MagickPrimitiveOptions, PrimitiveOptions },
    { MagickQuantumFormatOptions, QuantumFormatOptions },
    { MagickResolutionOptions, ResolutionOptions },
    { MagickResourceOptions, ResourceOptions },
    { MagickSparseColorOptions, SparseColorOptions },
    { MagickStatisticOptions, StatisticOptions },
    { MagickStorageOptions, StorageOptions },
    { MagickStretchOptions, StretchOptions },
    { MagickToolOptions, ToolOptions },
    { MagickStyleOptions, StyleOptions },
    { MagickTypeOptions, TypeOptions },
    { MagickValidateOptions, ValidateOptions },
    { MagickVirtualPixelOptions, VirtualPixelOptions },
    { MagickWeightOptions, WeightOptions },
    { MagickWordBreakOptions, WordBreakOptions }
  };

static const OptionInfo *GetOptionInfo(const CommandOption option)
{
  size_t
    i;

  for (i=0; i < (sizeof(CommandOptionTables)/sizeof(*CommandOptionTables)); i++)
    if (CommandOptionTables[i].option == option)
      return(CommandOptionTables[i].info);
  return((const OptionInfo *) NULL);
}

static inline MagickBooleanType IsUnknownSeparatedToken(
  const OptionInfo *command_info,const char *token)
{
  return(((command_info->mnemonic == (const char *) NULL) && (*token != '\0') &&
    ((strchr(token+1,'-') != (char *) NULL) ||
     (strchr(token+1,'_') != (char *) NULL))) ? MagickTrue : MagickFalse);
}

#endif
