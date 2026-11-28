# W52 round thirty-eight, follow-up (2026-11-28)

Campaign A. Round 38's lanes kept working after PR #135 was merged (main `47c34882f`). This branch, `campaign/W52`, cut from that main, holds every later package that passed an independent review. The round's method and earlier results are in `W51-round-thirty-eight.md`.

## Result: 10 more files to 10.0

| File | Before | After | How |
| --- | --- | --- | --- |
| `quantum-private.h` | 7.78 | **10.0** | Recipe UB arm form (owner, 2026-11-28): the Q8, Q32 and Q64 scale arms into four guard-less fragments; then four OH carves (`quantum-scale-q16`, `quantum-half`, `quantum-half-pack`, `quantum-pop`). Eight new headers, all 10.0 (lane c) |
| `display-image-draw-undo-private.h` | 7.55 | **10.0** | OH carve of the image-window commands into the new `display-image-key-command-private.h`, then D (twice), IC, TB (cast form, twice) and MP (cast form) on that header, which ends at 10.0 (lane b) |
| `display-image-annotate-chop-private.h` | 8.28 | **10.0** | six OH carves into `display-image-annotate-menu`, `-text`, `-key`, `-pointer`, `-track` and `-event-private.h` (all 10.0), plus `display-image-declarations-private.h` (declarations only, unscorable, listed in `tools/noscore_headers.txt`) (lane b) |
| `xwindow-image.c` | 8.54 | **10.0** | Recipe OH mid-file chain: 31 carves into new `xwindow-image-*-private.h` headers (all 10.0), then FI on `XMakeImage`'s source fill. The first carve is a disclosed temporary drop (`--no-verify`, `553259629`): it exposes Code Duplication between the pack, dither and magnify twins, which the later carves move into separate headers. No oracle case reaches this code; every carve has WIDE=1 unit and object identity (lane c) |
| `compare-similarity.c` | 9.68 | **10.0** | Recipe S existing-file form (amendment `9483330bc`, pending): the public `GetImageDistortion` and its one static helper move verbatim back into `compare.c`, upstream's home of the function, which already carries the same public Excess Arguments finding and stays at 9.68 (lane a) |
| `compare-similarity-correlation-private.h` | 9.01 | **10.0** | OH carve of `ComparePixels` to `AcquireCorrelationStatistics` into the new `compare-similarity-pixel-private.h` (10.0), then PC on `GetCorrelationTotals`' parallel row loop (lane a) |
| `display-image-matte-roi-private.h` | 8.54 | **10.0** | two OH carves into the new `display-image-matte-edit-private.h` and `display-image-open-paste-private.h` (both 9.09, above the 8.54 bar), two DD empty-case drops, three E and four N extractions (lane b) |
| `display-image-apply-filters-private.h` | 8.03 | **10.0** | OH (trailing run into the next header), DC compute form on the twenty dialog commands, D twice and F (dialog buffers and command structs at file scope); amendments `6af620320`, pending (lane b) |
| `display-image-draw-private.h` | 8.03 | **10.0** | D, E and B twice, D, MT (input-struct form), IC and DC, with new oracle cases for display's Contrast Stretch and Sigmoidal Contrast (amendments `c7a3a332d`, pending) (lane b) |
| `morphology-builtin-base-private.h` | 9.34 | **10.0** | Recipe UB label-arm form: `IsBaseKernelNeeded`'s `#if 0` block of 20 case labels with its compiled `#else default:` arm into `morphology-builtin-base-labels-private.h` (lane a) |
| `colorspace-to-rgb-private.h` | 9.38 | 9.68 | E on `ConvertHWBToRGB`; the last step (B on its outputs) is held on reading 1: +0.23 % Ir in `ModulateImage`'s HCL arm (lane a) |

100 commits before this report update, 52 new files.

## Evidence

- Every package was reviewed by a separate agent. `quantum-private.h` had two independent reviewers (behaviour, rules), because two copies of its implementing agent overlapped in the lane's worktree. The behaviour reviewer found every moved block reassembling byte for byte, objects identical at Q16, Q8 and Q32 (HDRI and non-HDRI) and in the wide build, all 426 includers' preprocessed units identical in five configurations, and both catalogues clean. The rules reviewer found one flat OH carve that the chain did not need (rule 2). It was dropped, the chain was rewritten and re-proved (424-includer identity proof per step), and a third reviewer passed the rewrite.
- Gates on `5abab61c6`, oracle baseline pinned to `46b61ab8d`:
  - `ci_linux_warnings --campaign-a` OK (167 files, 8 configurations, C4065 scan).
  - Narrow: 16,004 cases, **0 diverged** (`infra/0fd402f13a` settled as load-sensitive).
  - Wide: 14,249 cases. The first run had 32 diverged under a load average of about 19. Every one it listed was an OpenCL case timing out in the candidate (`exit status [0] -> ['timeout']`). All 502 OpenCL cases rerun twice: 0 diverged. The whole wide catalogue rerun: **0 diverged** (`infra/0fd402f13a` settled).
  - `check_trailers` 189 refactor commits valid; `playbook_lint` 195 recipes, 620 change rows, 0 problems.
  - Sweep: campaign A 167 `.c` files, mean 9.90, 124 at 10.0 (all of this branch's gains are in private headers).
- **Merge correction:** the lane a merge's `Makefile.in` conflict, one long list line, was first resolved by a line-union resolver that duplicated the whole morphology header list. It was caught by a token-count check, reset before any push and redone, adding only lane a's one new header. Every merge now checks that each Makefile token count equals ours + theirs - base.
- One `--no-verify`, disclosed in its message: `553259629`, the first `xwindow-image.c` carve (8.54 to 7.32; the chain ends at 10.0).
- Gates after the `xwindow-image.c` merge (`60828d7f5`): `ci_linux_warnings` OK; narrow 16,004 cases, 0 diverged; wide 14,249 cases, 1 diverged (`xevents/dd1953e78b`) under a load average of about 12. It passed three solo reruns. A rerun of all 275 xevents cases showed one other case (`xevents/d67c142119`), which also passed three solo reruns. Trailers, playbook lint and the C4065 self-test are clean. Sweep: campaign A 167 `.c` files, mean 9.91, 125 at 10.0.
- Gates after the lane a and b merges and the MT fold (`87e102ee8`): `ci_linux_warnings` OK; narrow 16,006 cases, **0 diverged**; wide 14,251 cases, **0 diverged** (the two new cases are lane b's display Contrast Stretch and Sigmoidal Contrast cases); trailers (249 refactor commits), playbook lint (627 change rows) and the C4065 self-test clean. Sweep: campaign A 167 `.c` files, mean 9.91, 126 at 10.0.

## Held

- `colorspace-to-rgb-private.h` (9.68) and `colorspace-hcl-plain-to-rgb-private.h` (9.33): their remaining steps raise Ir above 0.01 % in `ModulateImage`'s HCL arm and in per-pixel conversion paths, which the 2026-11-28 txt/histogram exception does not cover.

## New recipes and amendments (mandate 2026-11-19)

Confirmed by the owner on 2026-11-28: UB arm form (`796f559f8`).

Also confirmed by the owner on 2026-11-28 ("Yes, confirm them"):

- OH: upstream shared mid-file form in a header with an include block, inside a compiled arm (`b7a23951a`).
- UB: label-arm form (`b54359eb8`).
- MP: cast form and *Code Duplication* (`ddf9d810d`).
- TB: cast form (`c40de18bb`).
- D: copies that differ in the values they assign (`48f70e336`).

## Owner questions

Please confirm these amendments (mandate 2026-11-19):

1. Recipe S, existing-file form (`9483330bc`). A public function whose only finding is its frozen argument count, together with the statics only it calls, may move verbatim back into the file it was split off from. The destination must already carry the same public finding and keep its score. It is used for `compare-similarity.c` and refused where the destination already calls the moved function's inline helper.
2. Recipes OH, DC, D and F for the filter dialog commands (`6af620320`): OH trailing run into the next mid-file header; DC compute form; D by-value result in const form and discarded result; F dialog reply buffers and command structs at file scope.
3. Recipes MT and DC for the draw header's commands (`c7a3a332d`): MT input-struct form (now step 8 (d), folded by `87e102ee8` so the recipe keeps eight steps); DC scratch array the callee alone uses.
