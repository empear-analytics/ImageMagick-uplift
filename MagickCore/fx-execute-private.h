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

  MagickCore private methods shared by the f/x expression methods: the
  translated program types and tables, and the run-time execution of the
  program (ExecuteRPN and its helpers), used by FxImage and by
  FxEvaluateChannelExpression.
*/
#ifndef MAGICKCORE_FX_EXECUTE_PRIVATE_H
#define MAGICKCORE_FX_EXECUTE_PRIVATE_H

#include "MagickCore/attribute.h"
#include "MagickCore/exception-private.h"
#include "MagickCore/fx-private.h"
#include "MagickCore/memory_.h"
#include "MagickCore/statistic.h"
#include "MagickCore/thread-private.h"
#include "MagickCore/timer-private.h"

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

#if defined(MAGICKCORE_WINDOWS_SUPPORT)
#define __j0 _j0
#define __j1 _j1
#else
#define __j0 j0
#define __j1 j1
#endif

typedef long double fxFltType;

typedef enum {
  oAddEq,
  oSubtractEq,
  oMultiplyEq,
  oDivideEq,
  oPlusPlus,
  oSubSub,
  oAdd,
  oSubtract,
  oMultiply,
  oDivide,
  oModulus,
  oUnaryPlus,
  oUnaryMinus,
  oLshift,
  oRshift,
  oEq,
  oNotEq,
  oLtEq,
  oGtEq,
  oLt,
  oGt,
  oLogAnd,
  oLogOr,
  oLogNot,
  oBitAnd,
  oBitOr,
  oBitNot,
  oPow,
  oQuery,
  oColon,
  oOpenParen,
  oCloseParen,
  oOpenBracket,
  oCloseBracket,
  oOpenBrace,
  oCloseBrace,
  oAssign,
  oNull
} OperatorE;

typedef struct {
  OperatorE
    op;

  const char *
    str;

  int
    precedence, /* Higher number is higher precedence */
    number_args;
} OperatorT;

static const OperatorT Operators[] = {
  {oAddEq,       "+=",    12, 1},
  {oSubtractEq,  "-=",    12, 1},
  {oMultiplyEq,  "*=",    13, 1},
  {oDivideEq,    "/=",    13, 1},
  {oPlusPlus,    "++",    12, 0},
  {oSubSub,      "--",    12, 0},
  {oAdd,         "+",     12, 2},
  {oSubtract,    "-",     12, 2},
  {oMultiply,    "*",     13, 2},
  {oDivide,      "/",     13, 2},
  {oModulus,     "%",     13, 2},
  {oUnaryPlus,   "+",     14, 1},
  {oUnaryMinus,  "-",     14, 1},
  {oLshift,      "<<",    11, 2},
  {oRshift,      ">>",    11, 2},
  {oEq,          "==",     9, 2},
  {oNotEq,       "!=",     9, 2},
  {oLtEq,        "<=",    10, 2},
  {oGtEq,        ">=",    10, 2},
  {oLt,          "<",     10, 2},
  {oGt,          ">",     10, 2},
  {oLogAnd,      "&&",     6, 2},
  {oLogOr,       "||",     5, 2},
  {oLogNot,      "!",     16, 1},
  {oBitAnd,      "&",      8, 2},
  {oBitOr,       "|",      7, 2},
  {oBitNot,      "~",     16, 1},
  {oPow,         "^",     15, 2},
  {oQuery,       "?",      4, 1},
  {oColon,       ":",      4, 1},
  {oOpenParen,   "(",      0, 0},
  {oCloseParen,  ")",      0, 0},
  {oOpenBracket, "[",      0, 0},
  {oCloseBracket,"]",      0, 0},
  {oOpenBrace,   "{",      0, 0},
  {oCloseBrace,  "}",      0, 0},
  {oAssign,      "=",      3, 1},
  {oNull,        "onull",  17, 0}
};

#define FirstFunc ((FunctionE) (oNull+1))

typedef enum {
  fAbs = oNull+1,
#if defined(MAGICKCORE_HAVE_ACOSH)
  fAcosh,
#endif
  fAcos,
#if defined(MAGICKCORE_HAVE_J1)
  fAiry,
#endif
  fAlt,
#if defined(MAGICKCORE_HAVE_ASINH)
  fAsinh,
#endif
  fAsin,
#if defined(MAGICKCORE_HAVE_ATANH)
  fAtanh,
#endif
  fAtan2,
  fAtan,
  fCeil,
  fChannel,
  fClamp,
  fCosh,
  fCos,
  fDebug,
  fDrc,
#if defined(MAGICKCORE_HAVE_ERF)
  fErf,
#endif
  fEpoch,
  fExp,
  fFloor,
  fGauss,
  fGcd,
  fHypot,
  fInt,
  fIsnan,
#if defined(MAGICKCORE_HAVE_J0)
  fJ0,
#endif
#if defined(MAGICKCORE_HAVE_J1)
  fJ1,
#endif
#if defined(MAGICKCORE_HAVE_J1)
  fJinc,
#endif
  fLn,
  fLogtwo,
  fLog,
  fMagickTime,
  fMax,
  fMin,
  fMod,
  fNot,
  fPow,
  fRand,
  fRound,
  fSign,
  fSinc,
  fSinh,
  fSin,
  fSqrt,
  fSquish,
  fTanh,
  fTan,
  fTrunc,
  fDo,
  fFor,
  fIf,
  fWhile,
  fU,
  fU0,
  fUP,
  fS,
  fV,
  fP,
  fSP,
  fVP,

  fNull
} FunctionE;

typedef struct {
  FunctionE
    func;

  const char
    *str;

  int
    number_args;
} FunctionT;

static const FunctionT Functions[] = {
  {fAbs,     "abs"   , 1},
#if defined(MAGICKCORE_HAVE_ACOSH)
  {fAcosh,   "acosh" , 1},
#endif
  {fAcos,    "acos"  , 1},
#if defined(MAGICKCORE_HAVE_J1)
  {fAiry,    "airy"  , 1},
#endif
  {fAlt,     "alt"   , 1},
#if defined(MAGICKCORE_HAVE_ASINH)
  {fAsinh,   "asinh" , 1},
#endif
  {fAsin,    "asin"  , 1},
#if defined(MAGICKCORE_HAVE_ATANH)
  {fAtanh,   "atanh" , 1},
#endif
  {fAtan2,   "atan2" , 2},
  {fAtan,    "atan"  , 1},
  {fCeil,    "ceil"  , 1},
  {fChannel, "channel", 5}, /* Special case: allow zero to five arguments. */
  {fClamp,   "clamp" , 1},
  {fCosh,    "cosh"  , 1},
  {fCos,     "cos"   , 1},
  {fDebug,   "debug" , 1},
  {fDrc,     "drc"   , 2},
#if defined(MAGICKCORE_HAVE_ERF)
  {fErf,     "erf"   , 1},
#endif
  {fEpoch,   "epoch" , 1}, /* Special case: needs a string date from a property eg %[date:modify] */
  {fExp,     "exp"   , 1},
  {fFloor,   "floor" , 1},
  {fGauss,   "gauss" , 1},
  {fGcd,     "gcd"   , 2},
  {fHypot,   "hypot" , 2},
  {fInt,     "int"   , 1},
  {fIsnan,   "isnan" , 1},
#if defined(MAGICKCORE_HAVE_J0)
  {fJ0,      "j0"    , 1},
#endif
#if defined(MAGICKCORE_HAVE_J1)
  {fJ1,      "j1"    , 1},
#endif
#if defined(MAGICKCORE_HAVE_J1)
  {fJinc,    "jinc"  , 1},
#endif
  {fLn,      "ln"    , 1},
  {fLogtwo,  "logtwo", 1},
  {fLog,     "log"   , 1},
  {fMagickTime,"magicktime", 0},
  {fMax,     "max"   , 2},
  {fMin,     "min"   , 2},
  {fMod,     "mod"   , 2},
  {fNot,     "not"   , 1},
  {fPow,     "pow"   , 2},
  {fRand,    "rand"  , 0},
  {fRound,   "round" , 1},
  {fSign,    "sign"  , 1},
  {fSinc,    "sinc"  , 1},
  {fSinh,    "sinh"  , 1},
  {fSin,     "sin"   , 1},
  {fSqrt,    "sqrt"  , 1},
  {fSquish,  "squish", 1},
  {fTanh,    "tanh"  , 1},
  {fTan,     "tan"   , 1},
  {fTrunc,   "trunc" , 1},
  {fDo,      "do",     2},
  {fFor,     "for",    3},
  {fIf,      "if",     3},
  {fWhile,   "while",  2},
  {fU,       "u",      1},
  {fU0,      "u0",     0},
  {fUP,      "up",     3},
  {fS,       "s",      0},
  {fV,       "v",      0},
  {fP,       "p",      2},
  {fSP,      "sp",     2},
  {fVP,      "vp",     2},

  {fNull,    "fnull" , 0}
};

#define FirstImgAttr ((ImgAttrE) (fNull+1))

typedef enum {
  aDepth = fNull+1,
  aExtent,
  aKurtosis,
  aMaxima,
  aMean,
  aMedian,
  aMinima,
  aPage,
  aPageX,
  aPageY,
  aPageWid,
  aPageHt,
  aPrintsize,
  aPrintsizeX,
  aPrintsizeY,
  aQuality,
  aRes,
  aResX,
  aResY,
  aSkewness,
  aStdDev,
  aH,
  aN,
  aT,
  aW,
  aZ,
  aNull
} ImgAttrE;

typedef struct {
  ImgAttrE
    attr;

  const char
    *str;

  MagickBooleanType
    need_stats;
} ImgAttrT;

static const ImgAttrT ImgAttrs[] = {
  {aDepth,      "depth",              MagickTrue},
  {aExtent,     "extent",             MagickFalse},
  {aKurtosis,   "kurtosis",           MagickTrue},
  {aMaxima,     "maxima",             MagickTrue},
  {aMean,       "mean",               MagickTrue},
  {aMedian,     "median",             MagickTrue},
  {aMinima,     "minima",             MagickTrue},
  {aPage,       "page",               MagickFalse},
  {aPageX,      "page.x",             MagickFalse},
  {aPageY,      "page.y",             MagickFalse},
  {aPageWid,    "page.width",         MagickFalse},
  {aPageHt,     "page.height",        MagickFalse},
  {aPrintsize,  "printsize",          MagickFalse},
  {aPrintsizeX, "printsize.x",        MagickFalse},
  {aPrintsizeY, "printsize.y",        MagickFalse},
  {aQuality,    "quality",            MagickFalse},
  {aRes,        "resolution",         MagickFalse},
  {aResX,       "resolution.x",       MagickFalse},
  {aResY,       "resolution.y",       MagickFalse},
  {aSkewness,   "skewness",           MagickTrue},
  {aStdDev,     "standard_deviation", MagickTrue},
  {aH,          "h",                  MagickFalse},
  {aN,          "n",                  MagickFalse},
  {aT,          "t",                  MagickFalse},
  {aW,          "w",                  MagickFalse},
  {aZ,          "z",                  MagickFalse},
  {aNull,       "anull",              MagickFalse},
  {aNull,       "anull",              MagickFalse},
  {aNull,       "anull",              MagickFalse},
  {aNull,       "anull",              MagickFalse}
};

#define FirstSym ((SymbolE) (aNull+1))

typedef enum {
  sHue = aNull+1,
  sIntensity,
  sLightness,
  sLuma,
  sLuminance,
  sSaturation,
  sA,
  sB,
  sC,
  sG,
  sI,
  sJ,
  sK,
  sM,
  sO,
  sR,
  sY,
  sNull
} SymbolE;

typedef struct {
  SymbolE
    sym;

  const char
    *str;
} SymbolT;

static const SymbolT Symbols[] = {
  {sHue,         "hue"},
  {sIntensity,   "intensity"},
  {sLightness,   "lightness"},
  {sLuma,        "luma"},
  {sLuminance,   "luminance"},
  {sSaturation,  "saturation"},
  {sA,           "a"},
  {sB,           "b"},
  {sC,           "c"},
  {sG,           "g"},
  {sI,           "i"},
  {sJ,           "j"},
  {sK,           "k"},
  {sM,           "m"},
  {sO,           "o"},
  {sR,           "r"},
  {sY,           "y"},
  {sNull,        "snull"}
};
/*
   There is no way to access new value of pixels. This might be a future enhancement, eg "q".
   fP, oU and oV can have channel qualifier such as "u.r".
   For meta channels, we might also allow numbered channels eg "u.2" or "u.16".
   ... or have extra argument to p[].
*/

#define FirstCont (sNull+1)

/* Run-time controls are in the RPN, not explicitly in the input string. */
typedef enum {
  rGoto = FirstCont,
  rGotoChk,
  rIfZeroGoto,
  rIfNotZeroGoto,
  rCopyFrom,
  rCopyTo,
  rZerStk,
  rNull
} ControlE;

typedef struct {
  ControlE
    cont;

  const char
    *str;

  int
    number_args;
} ControlT;

static const ControlT Controls[] = {
  {rGoto,          "goto",          0},
  {rGotoChk,       "gotochk",       0},
  {rIfZeroGoto,    "ifzerogoto",    1},
  {rIfNotZeroGoto, "ifnotzerogoto", 1},
  {rCopyFrom,      "copyfrom",      0},
  {rCopyTo,        "copyto",        1},
  {rZerStk,        "zerstk",        0},
  {rNull,          "rnull",         0}
};

#define NO_CHAN_QUAL      ((PixelChannel) (-1))
#define THIS_CHANNEL      ((PixelChannel) (-2))
#define HUE_CHANNEL       ((PixelChannel) (-3))
#define SAT_CHANNEL       ((PixelChannel) (-4))
#define LIGHT_CHANNEL     ((PixelChannel) (-5))
#define INTENSITY_CHANNEL ((PixelChannel) (-6))

/* The index into UserSymbols is also the index into run-time UserSymVals.
*/
typedef struct {
  char
    *pex;

  size_t
    len;
} UserSymbolT;

typedef enum {
  etOperator,
  etConstant,
  etFunction,
  etImgAttr,
  etSymbol,
  etColourConstant,
  etControl
} ElementTypeE;

typedef struct {
  char
    *exp_start;

  ElementTypeE
    type;

  fxFltType
    val,
    val1,
    val2;

  ImgAttrE
    img_attr_qual;

  int
    element_index,
    number_args,
    number_dest, /* Number of Elements that "goto" this element */
    operator_index;

  MagickBooleanType
    do_push,
    is_relative;

  PixelChannel
    channel_qual;

  size_t
    exp_len;
} ElementT;

typedef enum {
  rtUnknown,
  rtEntireImage,
  rtCornerOnly
} RunTypeE;

typedef struct {
  CacheView *View;
  /* Other per-image metadata could go here. */
} ImgT;

typedef struct {
  RandomInfo * magick_restrict random_info;
  int numValStack;
  int usedValStack;
  fxFltType * ValStack;
  fxFltType * UserSymVals;
  Quantum * thisPixel;
} fxRtT;

typedef struct {
  PixelChannel channel;
  ssize_t imgx;
  ssize_t imgy;
} fxPixelPosT;

typedef struct {
  ssize_t imgx;
  ssize_t imgy;
} fxImgXYT;

typedef struct {
  fxFltType fx;
  fxFltType fy;
} fxFltXYT;

struct _FxInfo {
  Image * image;
  size_t ImgListLen;
  ssize_t ImgNum;
  MagickBooleanType NeedStats;
  MagickBooleanType GotStats;
  MagickBooleanType NeedHsl;
  MagickBooleanType DebugOpt;       /* Whether "-debug" option is in effect */
  MagickBooleanType ContainsDebug;  /* Whether expression contains "debug ()" function */
  char * expression;
  char * pex;
  char ShortExp[MagickPathExtent]; /* for reporting */
  int teDepth;
  char token[MagickPathExtent];
  size_t lenToken;
  int numElements;
  int usedElements;
  ElementT * Elements;  /* Elements is read-only at runtime. */
  int numUserSymbols;
  int usedUserSymbols;
  UserSymbolT * UserSymbols;
  int numOprStack;
  int usedOprStack;
  int maxUsedOprStack;
  OperatorE * OperatorStack;
  ChannelStatistics ** statistics;
  int precision;
  RunTypeE runType;

  RandomInfo
    **magick_restrict random_infos;

  ImgT * Imgs;
  Image ** Images;

  ExceptionInfo * exception;

  fxRtT * fxrts;
};

#include "MagickCore/fx-execute-helpers-private.h"

static inline void ThrowRpnNotImplemented (FxInfo * pfx, ElementT * pel)
{
  (void) ThrowMagickException (
    pfx->exception, GetMagickModule(), OptionError,
    "pel->oprNum", "%i '%s' not yet implemented",
    (int)pel->operator_index, OprStr(pel->operator_index));
}

typedef struct _RpnElementInputs
{
  FxInfo
    *pfx;

  fxRtT
    *pfxrt;

  ElementT
    *pel;

  PixelChannel
    channel;

  ssize_t
    imgx,
    imgy;

  fxImgXYT
    xy;

  const Quantum
    *p;

  Image
    *img;

  ChannelStatistics
    *cs;

  double
    hue,
    saturation,
    lightness;

  fxFltType
    *regA,
    *regB,
    *regC,
    *regD,
    *regE;
} RpnElementInputs;

static magick_attribute((__always_inline__)) inline void ExecuteRpnOperator (
  const RpnElementInputs * in)
{
  FxInfo
    *const pfx = in->pfx;

  fxRtT
    *const pfxrt = in->pfxrt;

  ElementT
    *const pel = in->pel;

  const PixelChannel
    channel = in->channel;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB;

      switch (pel->operator_index) {
        case oAddEq:
          (*regA) = (pfxrt->UserSymVals[pel->element_index] += (*regA));
          break;
        case oSubtractEq:
          (*regA) = (pfxrt->UserSymVals[pel->element_index] -= (*regA));
          break;
        case oMultiplyEq:
          (*regA) = (pfxrt->UserSymVals[pel->element_index] *= (*regA));
          break;
        case oDivideEq:
          (*regA) = (pfxrt->UserSymVals[pel->element_index] /= (*regA));
          break;
        case oPlusPlus:
          (*regA) = pfxrt->UserSymVals[pel->element_index]++;
          break;
        case oSubSub:
          (*regA) = pfxrt->UserSymVals[pel->element_index]--;
          break;
        case oAdd:
          (*regA) += (*regB);
          break;
        case oSubtract:
          (*regA) -= (*regB);
          break;
        case oMultiply:
          (*regA) *= (*regB);
          break;
        case oDivide:
          (*regA) /= (*regB);
          break;
        case oModulus:
          (*regA) = fmod ((double) (*regA), fabs(floor((double) (*regB)+0.5)));
          break;
        case oUnaryPlus:
          /* Do nothing. */
          break;
        case oUnaryMinus:
          (*regA) = -(*regA);
          break;
        case oLshift:
          if (CastDoubleToSizeT((double) (*regB)+0.5) >= (8*sizeof(size_t)))
            {
              (void) ThrowMagickException ( pfx->exception, GetMagickModule(),
                OptionError, "undefined shift", "%g", (double) (*regB));
              (*regA) = (fxFltType) 0.0;
              break;
            }
          (*regA) = (fxFltType) (CastDoubleToSizeT((double) (*regA)+0.5) << CastDoubleToSizeT((double) (*regB)+0.5));
          break;
        case oRshift:
          if (CastDoubleToSizeT((double) (*regB)+0.5) >= (8*sizeof(size_t)))
            {
              (void) ThrowMagickException ( pfx->exception, GetMagickModule(),
                OptionError, "undefined shift", "%g", (double) (*regB));
              (*regA) = (fxFltType) 0.0;
              break;
            }
          (*regA) = (fxFltType) (CastDoubleToSizeT((double) (*regA)+0.5) >> CastDoubleToSizeT((double) (*regB)+0.5));
          break;
        case oEq:
          (*regA) = fabs((double) ((*regA)-(*regB))) < MagickEpsilon ? 1.0 : 0.0;
          break;
        case oNotEq:
          (*regA) = fabs((double) ((*regA)-(*regB))) >= MagickEpsilon ? 1.0 : 0.0;
          break;
        case oLtEq:
          (*regA) = ((*regA) <= (*regB)) ? 1.0 : 0.0;
          break;
        case oGtEq:
          (*regA) = ((*regA) >= (*regB)) ? 1.0 : 0.0;
          break;
        case oLt:
          (*regA) = ((*regA) < (*regB)) ? 1.0 : 0.0;
          break;
        case oGt:
          (*regA) = ((*regA) > (*regB)) ? 1.0 : 0.0;
          break;
        case oLogAnd:
          (*regA) = ((*regA)<=0) ? 0.0 : ((*regB) > 0) ? 1.0 : 0.0;
          break;
        case oLogOr:
          (*regA) = ((*regA)>0) ? 1.0 : ((*regB) > 0.0) ? 1.0 : 0.0;
          break;
        case oLogNot:
          (*regA) = ((*regA)==0) ? 1.0 : 0.0;
          break;
        case oBitAnd:
          (*regA) = (fxFltType) (CastDoubleToSizeT((double) (*regA)+0.5) & CastDoubleToSizeT((double) (*regB)+0.5));
          break;
        case oBitOr:
          (*regA) = (fxFltType) (CastDoubleToSizeT((double) (*regA)+0.5) | CastDoubleToSizeT((double) (*regB)+0.5));
          break;
        case oBitNot:
          {
            size_t
              new_value;

            /* Old fx doesn't add 0.5. */
            new_value=~CastDoubleToSizeT((double) (*regA)+0.5);
            (*regA)=(fxFltType) new_value;
            break;
          }
        case oPow:
          (*regA) = pow ((double) (*regA), (double) (*regB));
          break;
        case oQuery:
        case oColon:
          break;
        case oOpenParen:
        case oCloseParen:
        case oOpenBracket:
        case oCloseBracket:
        case oOpenBrace:
        case oCloseBrace:
          break;
        case oAssign:
          pel->val = (*regA);
          break;
        case oNull: {
          (*regA) = GetElementValue (pel, channel);
          break;
        }
        default:
          ThrowRpnNotImplemented (pfx, pel);
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnFunction (
  const RpnElementInputs * in)
{
  FxInfo
    *const pfx = in->pfx;

  fxRtT
    *const pfxrt = in->pfxrt;

  ElementT
    *const pel = in->pel;

  const PixelChannel
    channel = in->channel;

  const ssize_t
    imgx = in->imgx,
    imgy = in->imgy;

  const fxImgXYT
    xy = in->xy;

  const Quantum
    *const p = in->p;

  Image
    *const img = in->img;

  fxFltType
    *const regA = in->regA,
    *const regB = in->regB,
    *const regC = in->regC,
    *const regD = in->regD,
    *const regE = in->regE;

  RpnPixelInputs
    rpn_in;

      switch (pel->operator_index) {
        case fAbs:
          (*regA) = fabs ((double) (*regA));
          break;
#if defined(MAGICKCORE_HAVE_ACOSH)
        case fAcosh:
          (*regA) = acosh ((double) (*regA));
          break;
#endif
        case fAcos:
          (*regA) = acos ((double) (*regA));
          break;
#if defined(MAGICKCORE_HAVE_J1)
        case fAiry:
          if ((*regA)==0) (*regA) = 1.0;
          else {
            fxFltType gamma = 2.0 * __j1((double) (MagickPI*(*regA))) / (MagickPI*(*regA));
            (*regA) = gamma * gamma;
          }
          break;
#endif
        case fAlt:
          (*regA) = (fxFltType) (((ssize_t) (*regA)) & 0x01 ? -1.0 : 1.0);
          break;
#if defined(MAGICKCORE_HAVE_ASINH)
        case fAsinh:
          (*regA) = asinh ((double) (*regA));
          break;
#endif
        case fAsin:
          (*regA) = asin ((double) (*regA));
          break;
#if defined(MAGICKCORE_HAVE_ATANH)
        case fAtanh:
          (*regA) = atanh ((double) (*regA));
          break;
#endif
        case fAtan2:
          (*regA) = atan2 ((double) (*regA), (double) (*regB));
          break;
        case fAtan:
          (*regA) = atan ((double) (*regA));
          break;
        case fCeil:
          (*regA) = ceil ((double) (*regA));
          break;
        case fChannel:
          switch (channel) {
            case (PixelChannel) 0: break;
            case (PixelChannel) 1: (*regA) = (*regB); break;
            case (PixelChannel) 2: (*regA) = (*regC); break;
            case (PixelChannel) 3: (*regA) = (*regD); break;
            case (PixelChannel) 4: (*regA) = (*regE); break;
            default: (*regA) = 0.0;
          }
          break;
        case fClamp:
          (*regA) = GetFxClampValue ((*regA));
          break;
        case fCosh:
          (*regA) = cosh ((double) (*regA));
          break;
        case fCos:
          (*regA) = cos ((double) (*regA));
          break;
        case fDebug:
          /* FIXME: debug() should give channel name. */

          (void) fprintf (stderr, "%s[%g,%g].[%i]: %s=%.*g\n",
                   img->filename, (double) imgx, (double) imgy,
                   channel, SetPtrShortExp (pfx, pel->exp_start, (size_t) (pel->exp_len+1)),
                   pfx->precision, (double) (*regA));
          break;
        case fDrc:
          (*regA) = (*regA) / ((*regB)*((*regA)-1.0) + 1.0);
          break;
#if defined(MAGICKCORE_HAVE_ERF)
        case fErf:
          (*regA) = erf ((double) (*regA));
          break;
#endif
        case fEpoch:
          /* Do nothing. */
          break;
        case fExp:
          (*regA) = exp ((double) (*regA));
          break;
        case fFloor:
          (*regA) = floor ((double) (*regA));
          break;
        case fGauss:
          (*regA) = exp((double) (-(*regA)*(*regA)/2.0))/sqrt(2.0*MagickPI);
          break;
        case fGcd:
          if (!IsNaN((double) (*regA)))
            (*regA) = FxGcd ((*regA), (*regB), 0);
          break;
        case fHypot:
          (*regA) = hypot ((double) (*regA), (double) (*regB));
          break;
        case fInt:
          (*regA) = floor ((double) (*regA));
          break;
        case fIsnan:
          (*regA) = (fxFltType) (!!IsNaN ((double) (*regA)));
          break;
#if defined(MAGICKCORE_HAVE_J0)
        case fJ0:
          (*regA) = __j0((double) (*regA));
          break;
#endif
#if defined(MAGICKCORE_HAVE_J1)
        case fJ1:
          (*regA) = __j1((double) (*regA));
          break;
#endif
#if defined(MAGICKCORE_HAVE_J1)
        case fJinc:
          if ((*regA)==0) (*regA) = 1.0;
          else (*regA) = 2.0 * __j1((double) (MagickPI*(*regA)))/(MagickPI*(*regA));
          break;
#endif
        case fLn:
          (*regA) = log ((double) (*regA));
          break;
        case fLogtwo:
          (*regA) = log10((double) (*regA)) / log10(2.0);
          break;
        case fLog:
          (*regA) = log10 ((double) (*regA));
          break;
        case fMagickTime:
          (*regA) = (fxFltType) GetMagickTime();
          break;
        case fMax:
          (*regA) = ((*regA) > (*regB)) ? (*regA) : (*regB);
          break;
        case fMin:
          (*regA) = ((*regA) < (*regB)) ? (*regA) : (*regB);
          break;
        case fMod:
          (*regA) = GetFxModValue ((*regA), (*regB));
          break;
        case fNot:
          (*regA) = (fxFltType) ((*regA) < MagickEpsilon);
          break;
        case fPow:
          (*regA) = pow ((double) (*regA), (double) (*regB));
          break;
        case fRand: {
#if defined(MAGICKCORE_OPENMP_SUPPORT)
          #pragma omp critical (MagickCore_ExecuteRPN)
#endif
          (*regA) = GetPseudoRandomValue (pfxrt->random_info);
          break;
        }
        case fRound:
          (*regA) = floor ((double) (*regA) + 0.5);
          break;
        case fSign:
          (*regA) = ((*regA) < 0) ? -1.0 : 1.0;
          break;
        case fSinc:
          (*regA) = sin ((double) (MagickPI*(*regA))) / (MagickPI*(*regA));
          break;
        case fSinh:
          (*regA) = sinh ((double) (*regA));
          break;
        case fSin:
          (*regA) = sin ((double) (*regA));
          break;
        case fSqrt:
          (*regA) = sqrt ((double) (*regA));
          break;
        case fSquish:
          (*regA) = 1.0 / (1.0 + exp ((double) -(*regA)));
          break;
        case fTanh:
          (*regA) = tanh ((double) (*regA));
          break;
        case fTan:
          (*regA) = tan ((double) (*regA));
          break;
        case fTrunc:
          (*regA) = GetFxTruncValue ((*regA));
          break;

        case fDo:
        case fFor:
        case fIf:
        case fWhile:
          break;
        case fU: {
          /* Note: 1 value is available, index into image list.
             May have ImgAttr qualifier or channel qualifier or both.
          */
          ssize_t ImgNum = ChkImgNum (pfx, (*regA));
          if (ImgNum < 0) break;
          (*regA) = (fxFltType) 0;
          if (ImgNum == 0) {
            Image * pimg = pfx->Images[0];

            RpnFirstImageInputs
              zero_in;

            zero_in.pfx=pfx;
            zero_in.pel=pel;
            zero_in.p=p;
            zero_in.pimg=pimg;
            zero_in.channel=channel;
            zero_in.imgx=imgx;
            zero_in.imgy=imgy;
            (*regA) = GetImageZeroValueU (&zero_in, xy, ImgNum, (*regA));
          } else {
            rpn_in.pfx=pfx;
            rpn_in.pel=pel;
            rpn_in.channel=channel;
            rpn_in.imgx=imgx;
            rpn_in.imgy=imgy;
            (*regA) = GetOtherImageValueU (&rpn_in, xy, ImgNum, (*regA));
          }
          break;
        }
        case fU0: {
          /* No args. No image attribute. We may have a ChannelQual.
             If called from %[fx:...], ChannelQual will be CompositePixelChannel.
          */
          Image * pimg = pfx->Images[0];
          if ((int) pel->channel_qual < 0) {
            RpnFirstImageInputs
              zero_in;

            zero_in.pfx=pfx;
            zero_in.pel=pel;
            zero_in.p=p;
            zero_in.pimg=pimg;
            zero_in.channel=channel;
            zero_in.imgx=imgx;
            zero_in.imgy=imgy;
            (*regA) = GetQualifiedValueU0 (&zero_in, xy, (*regA));
          } else {
            RpnFirstImageInputs
              first_in;

            first_in.pfx=pfx;
            first_in.pel=pel;
            first_in.p=p;
            first_in.pimg=pimg;
            first_in.channel=channel;
            first_in.imgx=imgx;
            first_in.imgy=imgy;
            (*regA) = GetImageZeroValueU0 (&first_in, (*regA));
          }
          break;
        }
        case fUP: {
          /* 3 args are: ImgNum, x, y */
          ssize_t ImgNum = ChkImgNum (pfx, (*regA));
          fxFltType fx, fy;
          RpnInterpInputs
            up_in;

          if (ImgNum < 0) break;

          if (pel->is_relative) {
            fx = imgx + (*regB);
            fy = imgy + (*regC);
          } else {
            fx = (*regB);
            fy = (*regC);
          }

          up_in.pfx=pfx;
          up_in.pel=pel;
          up_in.channel=channel;
          up_in.ImgNum=ImgNum;
          up_in.fx=fx;
          up_in.fy=fy;
          (*regA) = GetInterpolatedValueUP (&up_in, (*regA));

          break;
        }
        case fS:
        case fV: {
          /* No args. */
          ssize_t ImgNum = 1;
          if (pel->operator_index == fS) ImgNum = pfx->ImgNum;

          if (pel->img_attr_qual == aNull) {
            rpn_in.pfx=pfx;
            rpn_in.pel=pel;
            rpn_in.channel=channel;
            rpn_in.imgx=imgx;
            rpn_in.imgy=imgy;
            (*regA) = GetPixelValueSV (&rpn_in, xy, ImgNum, (*regA));
          } else {
            (*regA) = ImageStat (pfx, ImgNum, WHICH_ATTR_CHAN, pel->img_attr_qual);
          }

          break;
        }
        case fP:
        case fSP:
        case fVP: {
          rpn_in.pfx=pfx;
          rpn_in.pel=pel;
          rpn_in.channel=channel;
          rpn_in.imgx=imgx;
          rpn_in.imgy=imgy;
          (*regA) = ExecuteFuncP (&rpn_in, (*regA), (*regB));
          break;
        }
        case fNull:
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnAttribute (
  const RpnElementInputs * in)
{
  FxInfo
    *const pfx = in->pfx;

  ElementT
    *const pel = in->pel;

  const PixelChannel
    channel = in->channel;

  Image
    *const img = in->img;

  ChannelStatistics
    *const cs = in->cs;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case aDepth:
          (*regA) = (fxFltType) GetImageDepth (img, pfx->exception);
          break;
        case aExtent:
          (*regA) = (fxFltType) img->extent;
          break;
        case aKurtosis:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].kurtosis;
          break;
        case aMaxima:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].maxima;
          break;
        case aMean:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].mean;
          break;
        case aMedian:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].median;
          break;
        case aMinima:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].minima;
          break;
        case aPage:
          break;
        case aPageX:
          (*regA) = (fxFltType) img->page.x;
          break;
        case aPageY:
          (*regA) = (fxFltType) img->page.y;
          break;
        case aPageWid:
          (*regA) = (fxFltType) img->page.width;
          break;
        case aPageHt:
          (*regA) = (fxFltType) img->page.height;
          break;
        case aPrintsize:
          break;
        case aPrintsizeX:
          (*regA) = (fxFltType) MagickSafeReciprocal (img->resolution.x) * img->columns;
          break;
        case aPrintsizeY:
          (*regA) = (fxFltType) MagickSafeReciprocal (img->resolution.y) * img->rows;
          break;
        case aQuality:
          (*regA) = (fxFltType) img->quality;
          break;
        case aRes:
          break;
        case aResX:
          (*regA) = (fxFltType) img->resolution.x;
          break;
        case aResY:
          (*regA) = (fxFltType) img->resolution.y;
          break;
        case aSkewness:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].skewness;
          break;
        case aStdDev:
          if (IsAttrStatisticsChannel(cs,channel) != MagickFalse)
            (*regA) = cs[WHICH_ATTR_CHAN].standard_deviation;
          break;
        case aH: /* image->rows */
          (*regA) = (fxFltType) img->rows;
          break;
        case aN: /* image list length */
          (*regA) = (fxFltType) pfx->ImgListLen;
          break;
        case aT: /* image index in list */
          (*regA) = (fxFltType) pfx->ImgNum;
          break;
        case aW: /* image->columns */
          (*regA) = (fxFltType) img->columns;
          break;
        case aZ: /* image depth */
          (*regA) = (fxFltType) GetImageDepth (img, pfx->exception);
          break;
        case aNull:
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnSymbol (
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

static magick_attribute((__always_inline__)) inline void ExecuteRpnControl (
  const RpnElementInputs * in, int * i)
{
  FxInfo
    *const pfx = in->pfx;

  fxRtT
    *const pfxrt = in->pfxrt;

  ElementT
    *const pel = in->pel;

  Image
    *const img = in->img;

  fxFltType
    *const regA = in->regA;

      switch (pel->operator_index) {
        case rGoto:
          assert (pel->element_index >= 0);
          (*i) = pel->element_index-1; /* -1 because 'for' loop will increment. */
          break;
        case rGotoChk:
          assert (pel->element_index >= 0);
          (*i) = pel->element_index-1; /* -1 because 'for' loop will increment. */
          if (IsImageTTLExpired(img) != MagickFalse) {
            (*i) = pfx->usedElements-1; /* Do no more opcodes. */
            (void) ThrowMagickException (pfx->exception, GetMagickModule(),
              ResourceLimitFatalError, "TimeLimitExceeded", "`%s'", img->filename);
          }
          break;
        case rIfZeroGoto:
          assert (pel->element_index >= 0);
          if (fabs((double) (*regA)) < MagickEpsilon) (*i) = pel->element_index-1;
          break;
        case rIfNotZeroGoto:
          assert (pel->element_index >= 0);
          if (fabs((double) (*regA)) > MagickEpsilon) (*i) = pel->element_index-1;
          break;
        case rCopyFrom:
          assert (pel->element_index >= 0);
          (*regA) = pfxrt->UserSymVals[pel->element_index];
          break;
        case rCopyTo:
          assert (pel->element_index >= 0);
          pfxrt->UserSymVals[pel->element_index] = (*regA);
          break;
        case rZerStk:
          pfxrt->usedValStack = 0;
          break;
        case rNull:
          break;

        default:
          ThrowRpnNotImplemented (pfx, pel);
          break;
    }
}

static magick_attribute((__always_inline__)) inline void ExecuteRpnElement (
  const RpnElementInputs * in, int * i)
{
  ElementT
    *const pel = in->pel;

  if (pel->operator_index < fAbs)
    {
      ExecuteRpnOperator (in);
      return;
    }

  if (pel->operator_index < aDepth)
    {
      ExecuteRpnFunction (in);
      return;
    }

  if (pel->operator_index < sHue)
    {
      ExecuteRpnAttribute (in);
      return;
    }

  if (pel->operator_index < rGoto)
    {
      ExecuteRpnSymbol (in);
      return;
    }

  ExecuteRpnControl (in, i);
}

static inline MagickBooleanType ExecuteRPN (FxInfo * pfx, fxRtT * pfxrt, fxFltType *result,
  const fxPixelPosT * pos)
{
  const PixelChannel channel = pos->channel;
  const ssize_t imgx = pos->imgx;
  const ssize_t imgy = pos->imgy;
  const fxImgXYT xy = { imgx, imgy };
  const Quantum * p = pfxrt->thisPixel;
  fxFltType regA=0, regB=0, regC=0, regD=0, regE=0;
  Image * img = pfx->image;
  ChannelStatistics * cs = NULL;
  MagickBooleanType NeedRelinq = MagickFalse;
  double hue=0, saturation=0, lightness=0;
  int i;
  const PopTargets targets = { &regA, &regB, &regC, &regD, &regE };

  /* For -fx, this sets p to ImgNum 0.
     for %[fx:...], this sets p to the current image.
     Similarly img.
  */
  if (!p) p = GetCacheViewVirtualPixels (
    pfx->Imgs[pfx->ImgNum].View, imgx, imgy, 1, 1, pfx->exception);

  if (p == (const Quantum *) NULL)
    {
      (void) ThrowMagickException (pfx->exception,GetMagickModule(),
        OptionError,"Can't get virtual pixels","%lu %li,%li",(unsigned long)
        pfx->ImgNum,(long) imgx,(long) imgy);
      return(MagickFalse);
    }

  if (pfx->GotStats) {
    cs = pfx->statistics[pfx->ImgNum];
  } else if (pfx->NeedStats) {
    cs = CollectOneImgStats (pfx, pfx->Images[pfx->ImgNum]);
    NeedRelinq = MagickTrue;
  }

  /*  Following is only for expressions like "saturation", with no image specifier.
  */
  if (pfx->NeedHsl) {
    ConvertRGBToHSL (
      GetPixelRed (img, p), GetPixelGreen (img, p), GetPixelBlue (img, p),
      &hue, &saturation, &lightness);
  }

  for (i=0; i < pfx->usedElements; i++) {
    ElementT
      *pel;

    PopInputs
      pop_in;

    CheckRunTimeAddress (pfx, i);
    pel=&pfx->Elements[i];
    pop_in.pfx=pfx;
    pop_in.pfxrt=pfxrt;
    pop_in.pel=pel;
    pop_in.i=i;
    PopArguments (&pop_in, &targets);

    {
      const RpnElementInputs element_in = { pfx, pfxrt, pel, channel, imgx,
        imgy, xy, p, img, cs, hue, saturation, lightness, &regA, &regB, &regC,
        &regD, &regE };

      ExecuteRpnElement (&element_in, &i);
    }
    if ((pel->do_push) && (!PushVal (pfx, pfxrt, regA, i)))
      break;
  }

  if (pfxrt->usedValStack > 0) regA = PopVal (pfx, pfxrt, 9999);

  *result = regA;

  if (NeedRelinq) cs = (ChannelStatistics *)RelinquishMagickMemory (cs);

  if (pfx->exception->severity >= ErrorException)
    return MagickFalse;

  if (pfxrt->usedValStack != 0) {
      (void) ThrowMagickException (
        pfx->exception, GetMagickModule(), OptionError,
        "ValStack not empty", "(%i)", pfxrt->usedValStack);
    return MagickFalse;
  }

  return MagickTrue;
}

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
