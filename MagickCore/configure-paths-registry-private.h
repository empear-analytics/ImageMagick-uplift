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

  MagickCore private text included in place by GetConfigurePaths
  (configure-paths.c): the #if defined(MAGICKCORE_WINDOWS_SUPPORT) &&
  !(defined(MAGICKCORE_CONFIGURE_PATH) || defined(MAGICKCORE_SHARE_PATH)) arm
  under its #if defined(MAGICKCORE_INSTALLED_SUPPORT) (the configuration path
  read from the ConfigurePath registry key), verbatim. No campaign or CI build
  compiles this arm (configure always defines MAGICKCORE_CONFIGURE_PATH, and
  the Windows CI configuration leaves MAGICKCORE_INSTALLED_SUPPORT undefined);
  this is a fragment, without an include guard.
*/
  {
    unsigned char
      *key_value;

    /*
      Locate file via registry key.
    */
    key_value=NTRegistryKeyLookup("ConfigurePath");
    if (key_value != (unsigned char *) NULL)
      {
        (void) FormatLocaleString(path,MagickPathExtent,"%s%s",(char *)
          key_value,DirectorySeparator);
        (void) AppendValueToLinkedList(paths,ConstantString(path));
        key_value=(unsigned char *) RelinquishMagickMemory(key_value);
      }
  }
