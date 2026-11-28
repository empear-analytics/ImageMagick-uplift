# W52 round thirty-eight, follow-up (2026-11-28)

Campaign A. Round 38's lanes kept working after PR #135 was merged (main `47c34882f`). This branch, `campaign/W52`, cut from that main, holds every later package that passed an independent review. The round's method and earlier results are in `W51-round-thirty-eight.md`.

## Result: 4 more files to 10.0

| File | Before | After | How |
| --- | --- | --- | --- |
| `quantum-private.h` | 7.78 | **10.0** | Recipe UB arm form (owner, 2026-11-28): the Q8, Q32 and Q64 scale arms into four guard-less fragments; then four OH carves (`quantum-scale-q16`, `quantum-half`, `quantum-half-pack`, `quantum-pop`). Eight new headers, all 10.0 (lane c) |
| `display-image-draw-undo-private.h` | 7.55 | **10.0** | OH carve of the image-window commands into the new `display-image-key-command-private.h`, then D (twice), IC, TB (cast form, twice) and MP (cast form) on that header, which ends at 10.0 (lane b) |
| `display-image-annotate-chop-private.h` | 8.28 | **10.0** | six OH carves into `display-image-annotate-menu`, `-text`, `-key`, `-pointer`, `-track` and `-event-private.h` (all 10.0), plus `display-image-declarations-private.h` (declarations only, unscorable, listed in `tools/noscore_headers.txt`) (lane b) |
| `morphology-builtin-base-private.h` | 9.34 | **10.0** | Recipe UB label-arm form: `IsBaseKernelNeeded`'s `#if 0` block of 20 case labels with its compiled `#else default:` arm into `morphology-builtin-base-labels-private.h` (lane a) |
| `colorspace-to-rgb-private.h` | 9.38 | 9.68 | E on `ConvertHWBToRGB`; the last step (B on its outputs) is held on reading 1: +0.23 % Ir in `ModulateImage`'s HCL arm (lane a) |

32 commits, 17 new files.

## Evidence

- Every package was reviewed by a separate agent. `quantum-private.h` had two independent reviewers (behaviour, rules), because two copies of its implementing agent overlapped in the lane's worktree. The behaviour reviewer found every moved block reassembling byte for byte, objects identical at Q16, Q8 and Q32 (HDRI and non-HDRI) and in the wide build, all 426 includers' preprocessed units identical in five configurations, and both catalogues clean. The rules reviewer found one flat OH carve that the chain did not need (rule 2). It was dropped, the chain was rewritten and re-proved (424-includer identity proof per step), and a third reviewer passed the rewrite.
- Gates on `5abab61c6`, oracle baseline pinned to `46b61ab8d`:
  - `ci_linux_warnings --campaign-a` OK (167 files, 8 configurations, C4065 scan).
  - Narrow: 16,004 cases, **0 diverged** (`infra/0fd402f13a` settled as load-sensitive).
  - Wide: 14,249 cases. The first run had 32 diverged under a load average of about 19. Every one it listed was an OpenCL case timing out in the candidate (`exit status [0] -> ['timeout']`). All 502 OpenCL cases rerun twice: 0 diverged. The whole wide catalogue rerun: **0 diverged** (`infra/0fd402f13a` settled).
  - `check_trailers` 189 refactor commits valid; `playbook_lint` 195 recipes, 620 change rows, 0 problems.
  - Sweep: campaign A 167 `.c` files, mean 9.90, 124 at 10.0 (all of this branch's gains are in private headers).
- **Merge correction:** the lane a merge's `Makefile.in` conflict, one long list line, was first resolved by a line-union resolver that duplicated the whole morphology header list. It was caught by a token-count check, reset before any push and redone, adding only lane a's one new header. Every merge now checks that each Makefile token count equals ours + theirs - base.
- No `--no-verify`.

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

None open.
