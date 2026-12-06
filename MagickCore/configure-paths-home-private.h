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
  (configure-paths.c): the body of its #if defined(MAGICKCORE_WINDOWS_SUPPORT)
  || defined(__MINGW32__) arm (the LOCALAPPDATA, APPDATA and USERPROFILE
  fallback for an unset XDG_CONFIG_HOME), verbatim. Only Windows and MinGW
  builds compile this arm; this is a fragment, without an include guard.
*/
    if (home == (char *) NULL)
      home=GetEnvironmentValue("LOCALAPPDATA");
    if (home == (char *) NULL)
      home=GetEnvironmentValue("APPDATA");
    if (home == (char *) NULL)
      home=GetEnvironmentValue("USERPROFILE");
