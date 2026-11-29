# W56 round thirty-nine (2026-11-29)

Campaign A. After PRs #134 and #137 were merged (main `8aa22cbe4`), 46 campaign A private headers were below Code Health 10.0. (The sweep also listed `quantum-import-private.h` and `quantum-export-private.h`, but those are campaign B split products.) A probe workflow (five Sonnet probers, each group re-probed by an Opus verifier) found routes to 10.0 for 13 headers. The owner chose to run those 13 only. Three lanes (`campaign/W56-a/b/c`, cut from `8aa22cbe4`) did one package per header, each reviewed by a separate agent. All 13 passed review at the first attempt.

## Result: 12 more headers to 10.0

Scores from `tools/ch.py` (cs-mcp 1.5.16), at `8aa22cbe4` and at the merge `7cc1608f7`.

| File | Before | After | How |
| --- | --- | --- | --- |
| `display-image-window-setup-private.h` | 9.09 | **10.0** | E twice, B step 8 (existing input struct) twice (lane a) |
| `display-image-matte-private.h` | 9.09 | **10.0** | E four times, O, B twice (lane a) |
| `display-image-open-paste-private.h` | 9.09 | **10.0** | E three times, B twice (lane a) |
| `display-image-event-handle-private.h` | 9.38 | **10.0** | E eight times (lane a) |
| `display-image-matte-edit-private.h` | 9.09 | **10.0** | E four times, B twice (lane a) |
| `colorspace-predicates-private.h` | 9.24 | **10.0** | new Recipe ER (`2a7809b66`, please confirm): an equality chain over consecutive enumerators becomes a range test; objects identical (lane b) |
| `colorspace-rgb-to-luma-private.h` | 9.68 | **10.0** | new Recipe NT (`273d357bf`, please confirm): nest the tests of a conjunction guarding a block; objects identical (lane b) |
| `colorspace-lchab-to-rgb-private.h` | 9.68 | **10.0** | B, function-pointer table adapter form (amendment `244d202a0`, please confirm) (lane b) |
| `colorspace-lchuv-lms-to-rgb-private.h` | 9.68 | **10.0** | B three times, the same adapter form (lane b) |
| `colorspace-rgb-to-cmy-private.h` | 9.68 | **10.0** | B, the same adapter form (lane b) |
| `accelerate-kernels-resizefilter-private.h` | 9.09 | **10.0** | Recipe UB kernel-string form, fragment re-cut (amendment `78457b2c8`, please confirm): a trailing run of whole `STRINGIFY` calls into the new fragment `accelerate-kernels-resizeweight-private.h` (9.38); both kernel strings byte-identical (lane c) |
| `composite-pixel-blend-private.h` | 9.68 | **10.0** | OH trailing-run carve of `AreaBlend` and `Blend` into the new `composite-pixel-blend-area-private.h` (9.68), then B on `Plus` (lane c) |
| `compare-similarity-phase-private.h` | 8.54 | 8.57 | FB and FI, after `GetPHASESimilarity`'s parallel region; objects identical. Plateau: every larger step changes the per-row code inside the OpenMP region, measured at 15 to 270 times the 0.01 % Ir cap (lane c) |

42 refactor commits, 2 new files. No caller file dropped in score (`colorspace-convert.c`, `colorspace-generic-rgb.c` and `enhance-color.c` stay 9.68; every display caller header stays 10.0).

## Evidence

- Every package was reviewed by a separate agent, and every review passed at round 1.
- Display (lane a): X11 code with no per-pixel path. For `window-setup` and `open-paste`, the only includer, `display-image.c`, compiles to an identical wide-build object at every commit. In `matte` and `matte-edit`, a few commits change the object only inside the function the step changes; the reviewers checked those by reading and by the oracle. Oracle `--function` (WIDE=1) on each changed function shows 0 diverged.
- Colorspace (lane b), per-pixel paths:
  - ER and NT leave every including object identical, so Ir cannot change.
  - The B adapter steps were measured with callgrind (1 thread, `setarch -R`, OpenMP -O2 build) on every reaching case: 271 cases for `lchab`, 353 for `lchuv-lms`. The `Entry` adapter's inclusive Ir equals the old function's on every case. On `rgb-to-cmy`, for example, it is 51520 Ir on 10 cases and 49152 on 2. The reviewers re-measured.
- `composite-pixel-blend` (lane c): callgrind on all 139 cases that reach `Plus`, measured by the reviewer: HaldClut 5 cases lower by 0.030 % to 0.031 %, Gradient 73 cases exact, Distort 18 cases at most +0.00005 % (noise). Oracle on the 623 cases reaching the changed functions: 0 diverged.
- `accelerate-kernels-resizefilter` (lane c): both kernel strings byte-identical, objects identical.
- The lane c merge's `PLAYBOOK.md` conflict was rows only; both sides kept. Makefile token counts equal ours + theirs - base after each merge.
- No `--no-verify` commits.
- One review note, not blocking: `563262ad9`'s message says the two caller objects differ only in `__LINE__` immediates. They also differ in assert strings and instruction order; the message's next sentences disclose the reordering and the equal instruction multisets.

- Gates on `7cc1608f7`, oracle baseline pinned to `46b61ab8d`:
  - `ci_linux_warnings --campaign-a` OK (168 files, 8 configurations, C4065 scan).
  - Narrow: 16,006 cases, **0 diverged**. Wide: 14,251 cases, **0 diverged**.
  - `check_trailers` 42 refactor commits valid; `playbook_lint` 199 recipes, 645 change rows, 0 problems; C4065 self-test passed.
  - `tools/cxx_warnings.sh`, base pinned to `46b61ab8d`: the 3 changed `.c` files show no new C++/MSVC-class diagnostic.
  - Sweep: campaign A `.c` files unchanged (168, mean 9.92, 128 at 10.0, the other 40 at 9.68). Campaign A private headers below 10.0: 46 before this round, 34 after.

## New recipes and amendments (mandate 2026-11-19), for the owner to confirm

- ER: new recipe, an equality chain over consecutive enumerators as a range test (`2a7809b66`).
- NT: new recipe, nest the tests of a conjunction guarding a block (`273d357bf`).
- B: function-pointer table adapter form (`244d202a0`).
- UB: kernel-string form, fragment re-cut (`78457b2c8`).

## Held (from the probe, not attempted)

- 14 `accelerate-kernels-*` headers: every route to 10.0 edits the OpenCL kernel source, which is a string literal, and the PLAYBOOK forbids changing string literals.
- 9 colorspace headers at 9.68 (`to-rgb`, `rgb-xyz-cat02`, `rgb-to-xyz`, `rgb-to-ycc`, `rgb-to-oklab`, `rgb-to-lchab`, `rgb-to-lchuv`, `rgb-to-cie-entries`, `rgb-to-hsv`), and `composite-channel-private.h` (6.75): no route within the per-pixel Ir rule.
- About 9 headers have partial raises that this round did not attempt (owner's choice of routes only).

## Owner questions

1. Confirm the four amendments above?
