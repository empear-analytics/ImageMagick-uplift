# W55 round thirty-eight, second follow-up (2026-11-28)

Campaign A. Round 38's lanes a and b finished after PR #136 was merged (main `05a7f6860`). This branch, `campaign/W55`, cut from that main, holds the five packages that passed an independent review after the ones in #136: lane a's a27 to a31 (tip `5b96a2aa9`) and lane b's b18 (tip `bb028dc4e`). The round's method is in `W51-round-thirty-eight.md`.

## Result: 5 more files to 10.0

Scores are from `tools/ch.py` (cs-mcp 1.5.16), at `05a7f6860` and at the merges `ae397a06d` (lanes a and b) and `08ef4f2bc` (`statistic-image.c`).

| File | Before | After | How |
| --- | --- | --- | --- |
| `compare.c` | 9.68 | **10.0** | Recipe S argument-count form (amendment `7b92cc0dd`, confirmed): the public `CompareImages` and `GetImageDistortion`, the file's only findings (*Excess Number of Function Arguments*), move verbatim with the statics only they reach into the new `compare-image.c` (9.68, the same public findings) (lane a) |
| `compare-similarity-frequency-private.h` | 8.54 | **10.0** | B (arguments into `FrequencySimilarityRequest`), FS on ten helpers (new Recipe FS, `2a5d05219`, confirmed), NF twice (dereference form, `7b3d81407`, confirmed), then CF merging `PSNRSimilarityImage` and `RMSESimilarityImage` through `MSEDerivedSimilarityImage`. Two disclosed `--no-verify` intermediate drops inside the chain (`b38bc09d6`, `978153a1c`) (lane a) |
| `compare-similarity-private.h` | 8.66 | **10.0** | PC (the row head of `GetSSIMSimularity` into `AccumulateSSIMRow`), N (its pixel sums into `AccumulateSSIMPixel`), then D (`MergeSSIMSimilarity`'s channel skip through the existing `IsChannelSkipped`) (lane a) |
| `composite-private.h` | 9.09 | **10.0** | two OH carves into the new `composite-pixel-over-private.h` (9.38) and `composite-pixel-blend-private.h` (9.68), both above the 9.09 bar (lane a) |
| `display-image-composite-crop-private.h` | 8.54 | **10.0** | E, B twice (B amendment `f6cc6fc70`, confirmed), D on the key-command header (the crop commands through `XRunCropCommand`), B, then five OH carves into the new `display-image-composite`, `-configure`, `-crop-button`, `-crop-key` and `-crop-pointer-private.h` (all 10.0). One disclosed `--no-verify` intermediate drop of the key-command header inside the chain (`0f5ab758a`) (lane b) |
| `compare-similarity-metric-private.h` | 7.73 | 8.28 | OH middle-run form (amendment `5b8ae2f9a`, confirmed): the MEPP family into the new `compare-similarity-mepp-private.h` (9.32) (lane a) |
| `statistic-image.c` | 9.38 | 9.68 | Recipe UL (new, `be85af62b`; step 7 states the owner's 2026-11-29 ruling, `8d4a8ede2`): unswitch `SetStatisticChannel`'s window loop on `IsPixelListStatistic(type)` (V1, `48fdc4ddc`), split `GetStatisticPixel` by statistic family (S1, `c8b3ac727`), then N on the moment arm, `GetMomentWindowStatistic` (S1M, `469cdc058`). V1 and S1 are disclosed `--no-verify` intermediate drops (9.38 to 8.38 to 8.64). Plateau: only the public *Excess Number of Function Arguments* in 3 functions remains (lane e, W55-e) |

25 refactor commits, 9 new files.

## Evidence

- Every package was reviewed by a separate agent before its tip was taken.
- The lane a merge's `PLAYBOOK.md` conflict (one recipe paragraph, one change-row block) had pure additions on both sides; both were kept. Makefile token counts equal ours + theirs - base after each merge, and `playbook_lint` is clean.
- Five `--no-verify` commits, each disclosed in its message as an intermediate drop inside a stub-probed chain whose end raises the file: `b38bc09d6`, `978153a1c`, `0f5ab758a`, `48fdc4ddc`, `c8b3ac727`.

- `statistic-image.c` chain (owner's ruling of 2026-11-29). Ir by callgrind, 1 thread, `setarch -R`, OpenMP -O2 HDRI build, inclusive Ir of `StatisticImage` on all 113 reaching cases, median of 5 runs (implementer); a separate reviewer rebuilt every step and re-measured independently, with matching results:
  - `gaps/94409217df` (write mask over every pixel, no statistic computed): base 13156439, V1 +0.198 %, S1 +0.196 % more, S1M -0.026 %; chain end 13204880, **+0.368 %** over base, inside the allowed about +0.37 %.
  - Other 112 cases: V1 and S1 have no rise over 0.01 %. S1M rises over S1 by more than 0.01 % on 35 cases (at most +0.304 %, `preview/c42c56163b`); all 35 end the chain below base, the closest at -1.44 %. Chain end against base: -6.69 % to -0.0006 %, all at or below base. Run-to-run noise on one binary was up to 0.009 %; two `unary` cases that once read +0.003 % read -0.0006 % and -0.0011 % over ten more runs.
  - Oracle `--function SetStatisticChannel --function StatisticImage`: 113 cases, 0 diverged at every step. The parallel row loop's pragmas are unchanged; by reading, the changed functions write only their own locals, the thread's own `pixel_list[id]` and the row's own output pixel. `tools/omp_compare.sh` on 15 large-image cases at 1 and 4 threads: 0 diverged at each step.

- Gates on `ae397a06d`, oracle baseline pinned to `46b61ab8d`:
  - `ci_linux_warnings --campaign-a` OK (168 files, 8 configurations, C4065 scan).
  - Narrow: 16,006 cases, **0 diverged** (`infra/0fd402f13a` settled as load-sensitive).
  - Wide: 14,251 cases, **0 diverged**.
  - `check_trailers` 22 refactor commits valid; `playbook_lint` 196 recipes, 637 change rows, 0 problems; C4065 self-test passed.
  - `tools/cxx_warnings.sh`, base pinned to `46b61ab8d`: the 4 changed `.c` files show no new C++/MSVC-class diagnostic.
  - Sweep: campaign A 168 `.c` files (one new, `compare-image.c`), mean 9.92, 128 at 10.0. The 40 below 10.0 are 39 files at 9.68, mostly held by a public function's *Excess Number of Function Arguments*, and `statistic-image.c` at 9.38.

- Gates after the `statistic-image.c` merge (`08ef4f2bc`), baseline `46b61ab8d`: `ci_linux_warnings --campaign-a` OK; narrow 16,006 cases, **0 diverged**; wide 14,251 cases, **0 diverged**; `check_trailers` 25 refactor commits valid; `playbook_lint` 197 recipes, 639 change rows, 0 problems; C4065 self-test passed; `cxx_warnings` (base pinned) clean on the 5 changed `.c` files. Sweep: campaign A 168 `.c` files, mean 9.92, 128 at 10.0; all 40 below 10.0 are now at 9.68.

## New recipes and amendments (mandate 2026-11-19)

Confirmed by the owner on 2026-11-28 ("Yes, confirm them"):

- S: argument-count form (`7b92cc0dd`), used for `compare.c`.
- B: step 5, an included typedef and the caller's own struct (`f6cc6fc70`).
- FS: new recipe, forward a status instead of normalising it (`2a5d05219`).
- NF: step 8, dereference form (`7b3d81407`).
- OH: middle-run form (`5b8ae2f9a`).

Also under the owner's rulings of 2026-11-28 and 2026-11-29: Recipe UL, unswitch a per-pixel loop on a loop-invariant predicate (`be85af62b`), with step 7 stating the 2026-11-29 cost ruling (`8d4a8ede2`).

## Owner questions

None open.
