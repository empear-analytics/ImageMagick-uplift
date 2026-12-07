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

  MagickCore private text included in place by GetMagickModulePath (module.c):
  the #if defined(MAGICKCORE_WINDOWS_SUPPORT) arm inside the #else of its
  #if defined(MAGICKCORE_CODER_PATH), under MAGICKCORE_INSTALLED_SUPPORT (the
  module path read from the CoderModulesPath or FilterModulesPath registry
  key), verbatim. No campaign or CI build compiles this arm (the Windows CI
  build is static, without MAGICKCORE_MODULES_SUPPORT); this is a fragment,
  without an include guard.
*/
    {
      const char
        *registry_key;

      unsigned char
        *key_value;

      /*
        Locate path via registry key.
      */
      switch (module_type)
      {
        case MagickImageCoderModule:
        default:
        {
          registry_key="CoderModulesPath";
          break;
        }
        case MagickImageFilterModule:
        {
          registry_key="FilterModulesPath";
          break;
        }
      }
      key_value=NTRegistryKeyLookup(registry_key);
      if (key_value == (unsigned char *) NULL)
        {
          ThrowMagickException(exception,GetMagickModule(),ConfigureError,
            "RegistryKeyLookupFailed","`%s'",registry_key);
          return(MagickFalse);
        }
      (void) FormatLocaleString(path,MagickPathExtent,"%s%s%s",(char *)
        key_value,DirectorySeparator,filename);
      key_value=(unsigned char *) RelinquishMagickMemory(key_value);
      if (IsPathAccessible(path) == MagickFalse)
        {
          ThrowFileException(exception,ConfigureWarning,
            "UnableToOpenModuleFile",path);
          return(MagickFalse);
        }
      return(MagickTrue);
    }
