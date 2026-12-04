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

  MagickCore private methods of type.c: the type attribute setters, from
  ParseTypeWeight to SetTypeInfoAttribute, verbatim; included by that file
  only.
*/
#ifndef MAGICKCORE_TYPE_ATTRIBUTE_PRIVATE_H
#define MAGICKCORE_TYPE_ATTRIBUTE_PRIVATE_H

typedef struct _TypeNodeSource
{
  const char
    *filename;

  char
    *font_path;
} TypeNodeSource;

static size_t ParseTypeWeight(const char *token)
{
  ssize_t
    weight;

  weight=ParseCommandOption(MagickWeightOptions,MagickFalse,token);
  if (weight == -1)
    weight=(ssize_t) StringToUnsignedLong(token);
  return((size_t) weight);
}

static MagickBooleanType SetTypeInfoText(TypeInfo *type_info,
  const char *keyword,const char *token)
{
  if (LocaleCompare((char *) keyword,"encoding") == 0)
    type_info->encoding=ConstantString(token);
  else if (LocaleCompare((char *) keyword,"family") == 0)
    type_info->family=ConstantString(token);
  else if (LocaleCompare((char *) keyword,"format") == 0)
    type_info->format=ConstantString(token);
  else if (LocaleCompare((char *) keyword,"foundry") == 0)
    type_info->foundry=ConstantString(token);
  else if (LocaleCompare((char *) keyword,"fullname") == 0)
    type_info->description=ConstantString(token);
  else if (LocaleCompare((char *) keyword,"name") == 0)
    type_info->name=ConstantString(token);
  else
    return(MagickFalse);
  return(MagickTrue);
}

static MagickBooleanType SetTypeInfoStyle(TypeInfo *type_info,
  const char *keyword,const char *token)
{
  if (LocaleCompare((char *) keyword,"stealth") == 0)
    type_info->stealth=IsStringTrue(token);
  else if (LocaleCompare((char *) keyword,"stretch") == 0)
    type_info->stretch=(StretchType) ParseCommandOption(
      MagickStretchOptions,MagickFalse,token);
  else if (LocaleCompare((char *) keyword,"style") == 0)
    type_info->style=(StyleType) ParseCommandOption(MagickStyleOptions,
      MagickFalse,token);
  else if (LocaleCompare((char *) keyword,"weight") == 0)
    type_info->weight=ParseTypeWeight(token);
  else
    return(MagickFalse);
  return(MagickTrue);
}

static TypeInfo *SetTypeInfoAttribute(TypeInfo *type_info,const char *keyword,
  const char *token,const TypeNodeSource *source)
{
  if (SetTypeInfoText(type_info,keyword,token) != MagickFalse)
    return(type_info);
  if (SetTypeInfoStyle(type_info,keyword,token) != MagickFalse)
    return(type_info);
  if (LocaleCompare((char *) keyword,"face") == 0)
    type_info->face=StringToUnsignedLong(token);
  else if ((LocaleCompare((char *) keyword,"glyphs") == 0) &&
           (SetTypeNodePath(source->filename,source->font_path,token,
            &type_info->glyphs) == MagickFalse))
    type_info=(TypeInfo *) DestroyTypeNode(type_info);
  else if ((LocaleCompare((char *) keyword,"metrics") == 0) &&
           (SetTypeNodePath(source->filename,source->font_path,token,
            &type_info->metrics) == MagickFalse))
    type_info=(TypeInfo *) DestroyTypeNode(type_info);
  return(type_info);
}

#endif
