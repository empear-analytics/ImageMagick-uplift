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

  MagickCore private run-time execution of the f/x symbols (the SymbolE
  opcodes sHue to sNull: hue, intensity, lightness, luma, saturation, the
  channel letters and the pixel coordinates i and j), one opcode of the
  translated program per call; included by fx-execute-private.h only.
*/
#ifndef MAGICKCORE_FX_EXECUTE_SYMBOL_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_SYMBOL_PRIVATE_H

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

static magick_attribute((__always_inline__)) inline void ExecuteRpnSymbolHsl (
  const RpnElementInputs * in)
{
  FxInfo
    *const pfx = in->pfx;

  ElementT
    *const pel = in->pel;

  const ssize_t
    imgx = in->imgx,
    imgy = in->imgy;

  const Quantum
    *const p = in->p;

  Image
    *const img = in->img;

  const double
    hue = in->hue,
    saturation = in->saturation,
    lightness = in->lightness;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case sHue: /* of conversion to HSL */
          (*regA) = hue;
          break;
        case sIntensity:
          (*regA) = GetIntensity (pfx, pfx->ImgNum, (double) imgx, (double) imgy);
          break;
        case sLightness: /* of conversion to HSL */
          (*regA) = lightness;
          break;
        case sLuma: /* calculation */
        case sLuminance: /* as Luma */
          (*regA) = QuantumScale * (0.212656 * (double) GetPixelRed (img,p) +
                                 0.715158 * (double) GetPixelGreen (img,p) +
                                 0.072186 * (double) GetPixelBlue (img,p));
          break;
        case sSaturation: /* from conversion to HSL */
          (*regA) = saturation;
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnSymbolAToJ (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  const ssize_t
    imgx = in->imgx,
    imgy = in->imgy;

  const Quantum
    *const p = in->p;

  Image
    *const img = in->img;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case sA: /* alpha */
          (*regA) = QuantumScale * (double) GetPixelAlpha (img, p);
          break;
        case sB: /* blue */
          (*regA) = QuantumScale * (double) GetPixelBlue (img, p);
          break;
        case sC: /* red (ie cyan) */
          (*regA) = QuantumScale * (double) GetPixelCyan (img, p);
          break;
        case sG: /* green */
          (*regA) = QuantumScale * (double) GetPixelGreen (img, p);
          break;
        case sI: /* current x-coordinate */
          (*regA) = (fxFltType) imgx;
          break;
        case sJ: /* current y-coordinate */
          (*regA) = (fxFltType) imgy;
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnSymbolKToY (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  const Quantum
    *const p = in->p;

  Image
    *const img = in->img;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case sK: /* black of CMYK */
          (*regA) = QuantumScale * (double) GetPixelBlack (img, p);
          break;
        case sM: /* green (ie magenta) */
          (*regA) = QuantumScale * (double) GetPixelGreen (img, p);
          break;
        case sO: /* alpha */
          (*regA) = QuantumScale * (double) GetPixelAlpha (img, p);
          break;
        case sR:
          (*regA) = QuantumScale * (double) GetPixelRed (img, p);
          break;
        case sY:
          (*regA) = QuantumScale * (double) GetPixelYellow (img, p);
          break;
        case sNull:
          break;

    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnSymbol (
  const RpnElementInputs * in)
{
  ElementT
    *const pel = in->pel;

  if (pel->operator_index < sA)
    {
      ExecuteRpnSymbolHsl (in);
      return;
    }

  if (pel->operator_index < sK)
    {
      ExecuteRpnSymbolAToJ (in);
      return;
    }

  ExecuteRpnSymbolKToY (in);
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
