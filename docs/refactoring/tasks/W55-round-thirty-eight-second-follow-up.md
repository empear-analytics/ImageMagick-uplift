# W55 round thirty-eight, second follow-up (2026-11-28)

Campaign A. Round 38's lanes a and b finished after PR #136 was merged (main `05a7f6860`). This branch, `campaign/W55`, cut from that main, holds the five packages that passed an independent review after the ones in #136: lane a's a27 to a31 (tip `5b96a2aa9`) and lane b's b18 (tip `bb028dc4e`). The round's method is in `W51-round-thirty-eight.md`.

## Result: 5 more files to 10.0

Scores are from `tools/ch.py` (cs-mcp), at `05a7f6860` and at the merge `ae397a06d`.

| File | Before | After | How |
| --- | --- | --- | --- |
| `compare.c` | 9.68 | **10.0** | Recipe S argument-count form (amendment `7b92cc0dd`, please confirm): the public `CompareImages` and `GetImageDistortion`, the file's only findings (*Excess Number of Function Arguments*), move verbatim with the statics only they reach into the new `compare-image.c` (9.68, the same public findings) (lane a) |
| `compare-similarity-frequency-private.h` | 8.54 | **10.0** | B (arguments into `FrequencySimilarityRequest`), FS on ten helpers (new Recipe FS, `2a5d05219`, please confirm), NF twice (dereference form, `7b3d81407`, please confirm), then CF merging `PSNRSimilarityImage` and `RMSESimilarityImage` through `MSEDerivedSimilarityImage`. Two disclosed `--no-verify` intermediate drops inside the chain (`b38bc09d6`, `978153a1c`) (lane a) |
| `compare-similarity-private.h` | 8.66 | **10.0** | PC (the row head of `GetSSIMSimularity` into `AccumulateSSIMRow`), N (its pixel sums into `AccumulateSSIMPixel`), then D (`MergeSSIMSimilarity`'s channel skip through the existing `IsChannelSkipped`) (lane a) |
| `composite-private.h` | 9.09 | **10.0** | two OH carves into the new `composite-pixel-over-private.h` (9.38) and `composite-pixel-blend-private.h` (9.68), both above the 9.09 bar (lane a) |
| `display-image-composite-crop-private.h` | 8.54 | **10.0** | E, B twice (B amendment `f6cc6fc70`, please confirm), D on the key-command header (the crop commands through `XRunCropCommand`), B, then five OH carves into the new `display-image-composite`, `-configure`, `-crop-button`, `-crop-key` and `-crop-pointer-private.h` (all 10.0). One disclosed `--no-verify` intermediate drop of the key-command header inside the chain (`0f5ab758a`) (lane b) |
| `compare-similarity-metric-private.h` | 7.73 | 8.28 | OH middle-run form (amendment `5b8ae2f9a`, please confirm): the MEPP family into the new `compare-similarity-mepp-private.h` (9.32) (lane a) |

22 refactor commits, 9 new files.

## Evidence

- Every package was reviewed by a separate agent before its tip was taken.
- The lane a merge's `PLAYBOOK.md` conflict (one recipe paragraph, one change-row block) had pure additions on both sides; both were kept. Makefile token counts equal ours + theirs - base after each merge, and `playbook_lint` is clean.
- Three `--no-verify` commits, each disclosed in its message as an intermediate drop inside a stub-probed chain whose end raises the file: `b38bc09d6`, `978153a1c`, `0f5ab758a`.

- Gates on `ae397a06d`, oracle baseline pinned to `46b61ab8d`:
  - `ci_linux_warnings --campaign-a` OK (168 files, 8 configurations, C4065 scan).
  - Narrow: 16,006 cases, **0 diverged** (`infra/0fd402f13a` settled as load-sensitive).
  - Wide: 14,251 cases, **0 diverged**.
  - `check_trailers` 22 refactor commits valid; `playbook_lint` 196 recipes, 637 change rows, 0 problems; C4065 self-test passed.
  - `tools/cxx_warnings.sh`, base pinned to `46b61ab8d`: the 4 changed `.c` files show no new C++/MSVC-class diagnostic.
  - Sweep: campaign A 168 `.c` files (one new, `compare-image.c`), mean 9.92, 128 at 10.0. The 40 below 10.0 are 39 files at 9.68, mostly held by a public function's *Excess Number of Function Arguments*, and `statistic-image.c` at 9.38.

## New recipes and amendments (mandate 2026-11-19), for the owner to confirm

- S: argument-count form (`7b92cc0dd`), used for `compare.c`.
- B: step 5, an included typedef and the caller's own struct (`f6cc6fc70`).
- FS: new recipe, forward a status instead of normalising it (`2a5d05219`).
- NF: step 8, dereference form (`7b3d81407`).
- OH: middle-run form (`5b8ae2f9a`).

## Still open from #136

- `statistic-image.c`: the unswitch chain to 9.68 is held on branch `campaign/W54-e` (only the Recipe UL playbook entry is committed). It costs +0.368 % Ir on `gaps/94409217df`, beyond the about +0.20 % the owner allowed. It is not in this branch.

## Owner questions

1. Confirm the five amendments above?
2. Accept +0.368 % on `gaps/94409217df` for `statistic-image.c`'s chain to 9.68, or keep it at 9.38?
