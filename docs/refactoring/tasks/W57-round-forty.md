# W57 round forty (2026-12-03 to 2026-12-07)

Campaign A. Round 40 re-probed the 36 campaign A private headers still below Code Health 10.0 on main `37445acfb`, using the amendments the owner confirmed after round 39. Five lanes (`campaign/W57-a` to `-e`, cut from `37445acfb`) followed the same pipeline:
1. A Sonnet prober proposed routes, and an Opus verifier re-probed them.
2. An implementer committed one package per verified header.
3. A separate agent reviewed each package.

The run (`wf_0b8fda62-dd2`) was interrupted twice: by a PC crash on 2026-12-03, and when the owner stopped work for the day on 2026-12-04. It finished on 2026-12-07 with three steps run as single agents:
- the review of lane d's `compare-similarity-phase` step;
- lane d's last package, `composite-pixel-over`, and its review;
- a review of lane a's restored `IsHueBand` step.

The lanes were then merged into `campaign/W57`, cut from the current main `1e2a9cfda`.

Since 2026-12-04 the owner's ruling governs review: reviewers test and report, they do not revert a raise. A step that costs more than a rule allows stays on the branch, and its cost is measured and disclosed. Two steps below are kept that way, and are listed for the owner's decision.

## Result: 2 headers to 10.0, 14 raised, 12 new headers at 10.0

Scores from `tools/ch.py` (cs-mcp 1.5.24) at `37445acfb` and at the merge `3bae0cc1f`. Raised headers:

| File | Before | After | How |
| --- | --- | --- | --- |
| `compare-similarity-metric-private.h` | 8.28 | **10.0** | Recipe OH middle-run form, amended (`c2b933436`, please confirm). The five `Accumulate*Pixel` twins each went into their own new header, at 10.0 (lane d). |
| `fx-execute-private.h` | 5.01 | 5.62 | OH form A: the helper run went into `fx-execute-helpers-private.h`. That header was then carved four more times, ending at 10.0 (lane e). |
| `colorspace-hcl-plain-to-rgb-private.h` | 9.33 | 9.68 | Recipe P, several sites (`IsHueBand`). Ir cost disclosed, see the owner questions (lane a). |
| `colorspace-hsb-hsi-to-rgb-private.h` | 9.30 | 9.68 | Recipe DL, then new Recipe UC (`ffa3a894a`, please confirm) (lane a). |
| `colorspace-rgb-to-hcl-hsb-private.h` | 9.38 | 9.68 | Recipe E (lane a). |
| `composite-pixel-over-private.h` | 9.38 | 9.68 | Recipe N, step 8 amended (`83ac93da3`, please confirm). Ir cost disclosed, see the owner questions (lane d). |
| `compare-similarity-mepp-private.h` | 9.32 | 9.34 | Recipe PC; Ir −1.6 to −1.9 % (lane d). |
| `compare-similarity-phase-private.h` | 8.57 | 8.58 | Recipe P; Ir lower on all 13 reaching cases (lane d). |
| `accelerate-kernels-contraststretch-private.h` | 9.24 | 9.68 | Recipe UB kernel-string fragment re-cut (lane b). |
| `accelerate-kernels-despeckle-private.h` | 8.87 | 9.24 | The same (lane b). |
| `accelerate-kernels-function-private.h` | 8.84 | 9.41 | The same (lane b). |
| `accelerate-kernels-localcontrast-private.h` | 8.89 | 9.24 | The same (lane b). |
| `accelerate-kernels-resizeweight-private.h` | 9.38 | 9.68 | The same (lane c). |
| `accelerate-kernels-unsharpmask-private.h` | 8.97 | 9.53 | The same (lane c). |

New headers:

| New header | Score | Carved from (its score before) |
| --- | --- | --- |
| `compare-similarity-accumulate-{fuzz,mae,mse,pa,pdc}-private.h` | **10.0** each | metric (8.28) |
| `fx-execute-{helpers,element,stat,stat-attr,tables,value}-private.h` | **10.0** each | fx-execute (5.01) |
| `accelerate-kernels-contraststretchapply-private.h` | 9.24 | contraststretch (9.24) |
| `accelerate-kernels-despecklepass2-private.h` | 9.24 | despeckle (8.87) |
| `accelerate-kernels-functioncompute-private.h` | 9.38 | function (8.84) |
| `accelerate-kernels-localcontrastcolumn-private.h` | 9.24 | localcontrast (8.89) |
| `accelerate-kernels-resizefilterweight-private.h` | 9.68 | resizeweight (9.38) |
| `accelerate-kernels-unsharpmaskapply-private.h` | 9.11 | unsharpmask (8.97) |

Every new header scores at least what its source header scored before (the carve bar). The kernel-string re-cuts move whole top-level `STRINGIFY` calls verbatim, so each kernel string is byte-identical.

The round adds 24 refactor commits and 3 playbook commits. No caller file dropped in score, and no commit used `--no-verify`.

## Evidence

- **Per package:** an implementer, then an independent review, measured again by the reviewer. Every package passed or held with disclosure. Two messages were corrected after review; neither change touched code:
  - `45a5ad24e` (`IsHueBand`): the message overstated the Ir rise outside the oracle by about 13 %. The figures and the base commit are now the reviewer's re-measurement, as the 2026-12-04 ruling asked.
  - `83ac93da3` (Recipe N amendment): it gave +17 % for the in-loop fill variant, from a coarse count. The true inclusive Ir is +7.5 % (sRGBA) to +9.7 % (CMYK). The step text now says a step over the Ir cap is disclosed for the owner to decide, and that the cap itself is unchanged.
- **Gates on `3bae0cc1f`**, oracle baseline pinned to `46b61ab8d`:
  - `ci_linux_warnings --campaign-a` OK (168 files, 8 configurations, C4065 scan).
  - Narrow oracle: 16,006 cases, **0 diverged**. Wide: 14,251 cases, **0 diverged**.
  - `check_trailers` 24 refactor commits valid; `playbook_lint` 220 recipes, 772 change rows, 0 problems; C4065 self-test passed.
  - No `.c` file changed, so `cxx_warnings` has nothing to check.
- **Merges:** the lanes were cut from `37445acfb` and merged onto main `1e2a9cfda`, which campaign B had moved far ahead.
  - Makefile.in conflicts in shared list lines were resolved token by token against the merge base. Makefile token counts equal ours + theirs − base after each merge.
  - Playbook conflicts (lanes a and d, which add the UC section and the OH and N amendment text) were resolved by inserting each block the lane added into main's file, after the same context line. Each block was checked to sit in its own recipe section.

## New recipe and amendments (mandate 2026-11-19, please confirm)

- **UC** (new): Unbrace a Case Body That Declares Nothing (`ffa3a894a`). First use: `ConvertHSBToRGB`, objects identical.
- **OH** middle-run form for *Code Duplication* and *Primitive Obsession* (`c2b933436`): single-item runs, one twin per header, twins not merged.
- **N** step 8, *one block alone* (`83ac93da3`): a single moved block's input struct is filled once before the loop, and both fill placements are timed for a per-pixel callee.

## Owner questions

1. **Confirm the three playbook changes above.**
2. **`IsHueBand`** (`45a5ad24e`): accept the Ir rise outside the oracle?
   - Where it rises: ModulateColor inclusive Ir on `hald:8` with HCL modulate is up +0.38 % to +0.78 %, and the region +0.62 % at 100/100/140.
   - Where it doesn't: no oracle case rises; three HCL modulate cases fall by 0.24 % to 0.35 %.
   - Cause: code layout only. The instructions are the same apart from block order and register allocation.
   - The reviewer proposed a Recipe P paragraph, *per-pixel sites and the Ir cap*. It would admit layout-only rises above the cap per step, for the owner's confirmation. It is not committed.
3. **`composite-pixel-over`** (`b4425408d`): accept the CMYK and FreeType rises?
   - CMYK drawing: `DrawPolygonPrimitive` region +0.18 %, `CompositePixelOver` +0.50 %. That is exactly 2 instructions per call.
   - FreeType text: `RenderFreetype` +0.047 %.
   - Unchanged: RGB, gray, meta-channel and MSVG cases.
4. **Next round.** Should the routes your 2026-12-04 ruling reopens be tried in a new round? The held list below shows what they cover.

## Held (from the round 40 verifiers, before the 2026-12-04 ruling)

- **Colorspace converters at 9.68** (`rgb-xyz-cat02`, `rgb-to-xyz`, `rgb-to-ycc`, `rgb-to-oklab`, `rgb-to-lchab`, `rgb-to-lchuv`, `rgb-to-cie-entries`, `rgb-to-hsv`):
  - Held by Excess Number of Function Arguments on per-pixel converters.
  - `colorspace-to-rgb-private.h` has a probed route to 10.0. It needs Recipe B outputs on `ConvertHWBToRGB` and `ConvertHSVToRGB`, and a table-adapter amendment for a callee that GCC keeps out of line.
  - `colorspace-hcl-to-rgb-private.h` (9.28) has no route found.
- **OpenCL kernels with one top-level call:** `blur` 9.68, `equalize` 9.68, `modulate` 9.31, `motionblur` 9.53, `noise` 8.50, `pixel` 8.50, `resizehorizontal` 7.06, `resizevertical` 7.04, `rotationalblur` 9.24, `wavelet` 6.61. Any further raise edits the kernel source, a string literal.
- **compare-similarity:** `compare-similarity-phase-private.h` (8.58) and `compare-similarity-mepp-private.h` (9.34). Further steps need amendments: PC through an LM-gathered struct, CB with an "ends below base" Ir exception, and LM over arrays.
- **composite:** `composite-pixel-over-private.h` (9.68). To 10.0 by Recipe B, but its callers are campaign B files (annotate, draw, `coders/svg.c`, `coders/pango.c`). `composite-channel-private.h` and `composite-pixel-blend-area-private.h`: no route found.
- **`fx-execute-private.h`** (5.62): partial only.
- **The 40 campaign A `.c` files at 9.68** stay at their plateau, held only by MagickExport arity (owner, 2026-12-04: "No, keep public API").

## After PR #148 (added by campaign B, 2026-12-07)

The owner reassigned these headers to campaign B on 2026-12-07 (AGENTS.md `ac42d19fd`), and
campaign B's M152 lane c (PR #148) refactored five of them independently. The owner merged
#148 first. The merge of `main` into this branch (`4efec3dda`) keeps main's
`compare-similarity-mepp`, `-metric`, `-phase`, `composite-pixel-over`, `fx-execute` and
`fx-execute-helpers` private headers (mepp, metric, phase and over at 10.0; fx-execute 5.62
on both sides) and drops this round's carves of them: the five
`compare-similarity-accumulate-*` headers and `fx-execute-{element,stat-attr,stat,tables,value}`.
What this round still brings is the three colorspace steps, the six kernel fragment re-cuts and
the three playbook changes. Owner questions 3 (composite-pixel-over's CMYK rise) and the
compare/fx parts of the result table above no longer apply. The owner ruled on 2026-12-07 that
the kernel headers below 10.0 are final plateaus and that no further re-cut is to be done; this
round's six re-cuts predate that ruling.
