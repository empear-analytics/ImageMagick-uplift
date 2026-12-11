# Agent instructions

Read this before changing anything. It applies to every agent and every harness.

## What this repository is

This is a private fork of **ImageMagick** (`empear-analytics/ImageMagick-uplift`), used for agentic
refactoring research. ImageMagick is a C library (MagickCore, MagickWand), a C++ binding
(Magick++), roughly 150 image format coders, and the `magick` command-line tool. It is
used by millions of programs through a published, stable API.

The practical consequence:

> **Behaviour fidelity outranks code quality, readability, and your own judgement.**
> A change that makes the code cleaner but shifts one pixel by one unit, changes one byte
> of an output file, or alters one message is a defect, even if it looks obviously
> correct.

ImageMagick's arithmetic has been tuned over decades, and much of what looks redundant is
there for rounding, for HDRI (floating-point pixels outside [0,1]), or for a format quirk.
**Report what looks wrong, do not fix it.**

## Build and verification tools

The campaign's tools live in `tools/` and `tools/oracle/`. Everything they build or write
goes under `build-oracle/`, which `.git/info/exclude` keeps out of git.

```bash
tools/oracle/build.sh cand      # incremental build of the working tree, seconds
```

The oracle ([`docs/refactoring/ORACLE.md`](docs/refactoring/ORACLE.md)) is the only
mechanism that proves behaviour was preserved. It builds `magick` from the base commit and
from your working tree, runs about 9,500 command lines on both, and fails unless exit
status, stdout, stderr and every output byte are **identical**. There is no tolerance.

`make check` is not a substitute: most of it checks only that a command succeeded.

## The refactoring campaign

If you were given a task ID, your instructions are in
[`docs/refactoring/tasks/`](docs/refactoring/tasks/). Read, in order:

1. Your task file, if you have one, and
   [`docs/refactoring/CAMPAIGNS.md`](docs/refactoring/CAMPAIGNS.md) - two campaigns run
   at once, on two machines; it says which files are yours
2. [`docs/refactoring/PLAYBOOK.md`](docs/refactoring/PLAYBOOK.md) - the catalogue
   of allowed changes
3. [`docs/refactoring/README.md`](docs/refactoring/README.md) - campaign rules and scope
4. [`docs/refactoring/BACKLOG.md`](docs/refactoring/BACKLOG.md) - which files are ready

You may apply **only** the recipes in the playbook. When findings recur that no recipe
reaches, you may add a recipe, following the playbook's *Growing the catalogue*; do not
stretch an existing one silently. **Owner, 2026-12-04: "we amend rules when broken, we
don't revert."** A step that needs more than its recipe's text allows, with behaviour
preserved, is taken with the recipe amended: the agent that makes the step writes the
amendment itself, in its own `playbook:` commit directly before the step, on the same
branch, so the reviewer and the pull request see the amendment beside the step that needed
it. A reviewer judges the amendment; it reverts only for behaviour (an oracle divergence,
a computational object difference, a new warning, a failing check), never because a step
went beyond a recipe's old text. If a reviewer finds an overreach with no amendment, it
writes the missing amendment rather than reverting. The branch `night1-refactoring` is an earlier pilot and is not
part of this campaign: do not read it or reuse its changes. Work from this repository only:
do not look for recipes in other campaigns' playbooks; new recipes come from what you find
in ImageMagick.

## Hard prohibitions

Never, in any commit:

- Change a numeric literal, string literal, character constant, or enum value.
- Change arithmetic, bitwise operations, shifts, or the order of floating-point
  operations. `a*b*c` and `a*(b*c)` round differently.
- Change a comparison operator, including `<` to `<=`.
- Change a type, including signedness, width, or `float` to `double`.
- Reorder statements that have side effects.
- Delete code that looks dead - it may be reachable from another format, platform, or the
  API.
- **Change anything public**: the name, signature, or behaviour of a function that is not
  `static`, anything declared in an installed header, a struct layout, or an exported
  symbol. ImageMagick is a library; its ABI belongs to everyone who links it.
- **Edit an OpenMP pragma**, or move code into, out of, or across a `#pragma omp` region
  (see the playbook). The oracle runs single-threaded and cannot see a data race.
  Ruling of 2026-11-15 (owner: "you can touch openmp files. If the test cases still pass,
  it's fine!"): files with OpenMP regions may be edited, including pragma lines and moves into,
  out of or across a `#pragma omp` region, one commit per step, when (1) the whole catalogue, narrow
  and wide, stays at 0 diverged, and (2) `tools/omp_compare.sh` (an OpenMP-enabled build of base
  and candidate at one and at four threads) shows no difference on cases that reach the region.
  The agents' conditions on top of the owner's, to keep the oracle's single-threaded blind spot
  honest: every variable the moved or edited region writes keeps the protection it had
  (private, `reduction`, `atomic` or the same `critical`), the commit message quotes that by-hand
  reading, a changed `critical` name says which regions now share one lock, and a step that
  slows the region by more than measurement noise is not taken.
  `GetMagickNumberThreads` runs a region on one thread below about 262144 pixels (four times that
  for `CompositeCopyImage`), so an `omp_compare` run counts only with cases big enough to start
  several threads: `tools/omp_cases/large-images.txt` has such cases for `composite.c`,
  `compare-similarity.c` and `fourier.c`; add one for any other region before relying on it.
- Touch code in a preprocessor branch this build does not compile (X11, OpenCL, Windows,
  a delegate library that is not installed). Nothing can check it.
  Branches the Linux or Windows CI compiles may change under the 2026-11-30 ruling (c) below.
  The one exception (owner, 2026-11-01): a branch no configuration compiles, `#if 0`, may
  move verbatim with the code that holds it (the playbook's *Preprocessor branches*).
  A second (owner, 2026-11-11): a Recipe S split may move a function whole, with an
  `#if defined(...)`/`#if !defined(...)` branch inside it, verbatim, when a build that
  compiles the branch shows the moved functions' instructions unchanged
  (`tools/split_branch_check.py` prints `IDENTICAL-MODULO-LAYOUT`).
  Rulings of 2026-11-12 (owner, "all of these are ok", answering a list of seven questions):
  a build configured with a feature absent (for example `ac_cv_func_atanh=no`, the
  `ci-gcc-noatanh` configuration) counts as an available build for that check; Recipe S
  splits that relabel most of a file are allowed; Recipe FT (fold an identical twin
  function into its twin) is allowed; the `#if`/OpenMP sites the lanes had listed as owner
  questions (attribute-depth, fourier, layer, resample, feature-texture, `ExecuteRPN`,
  `AcquireKernelBuiltIn`, `paint-floodfill`'s Recipe H, the `?:` fold in magnify) may be
  taken one at a time, each with the sharpest check the situation allows - for an OpenMP
  region, the playbook's rule about which variables a block may write, read by hand and
  quoted in the commit, plus the cases that reach it run with `OMP_NUM_THREADS=1` and
  `=4` and compared; an NS step may accept a reached function whose object code differs;
  an error call moved into a helper may name the helper in `GetMagickModule()`.
  Rulings of 2026-11-13 (owner, "2 and 5 sounds good to me. As long as the tests pass"):
  a Recipe S split may move an `#if defined(__cplusplus)`/`extern "C" {` pair verbatim with the
  family it wraps (the C++ side holds no code), when the split's other checks pass; a
  `LogMagickEvent(...GetMagickModule()...)` call moved into a helper may name the helper, as an
  error call may; a Recipe E (or N, O, Y, Z) step may move a nested `#if defined(...)` block
  whole, directive lines included, into a helper, and may add an `#if defined(...)` pair around
  the helper's definition when the caller keeps its own, if the block is compiled by an available
  build (the wide build for the X11 and shared-memory blocks) and the object comparison there
  (`tools/obj_modulo.sh` or `obj_identical.sh`) is IDENTICAL or MODULO-IDENTICAL. In every case the
  whole catalogue, narrow and wide, must stay at 0 diverged and `ci_linux_warnings.sh` must pass.
  Rulings of 2026-11-13 (owner): a function's opening block, its `LogMagickEvent(TraceEvent,
  GetMagickModule(),...)` call included, may move into a helper, so that trace logs name the
  helper; and the `%` doc-comment banners above functions may be shortened or reworded by a
  recipe (guard level: `tools/obj_identical.sh` IDENTICAL, no code token changed), keeping
  what each says about the API, where CodeScene counts their near-identical text as Code
  Duplication.
  Ruling of 2026-11-15 (owner, "that sounds like ok side effects if the tests pass"): Recipe SZ
  (sink a run of zeroing writes to their first reader) is allowed: a `memset` of a plain local
  or of a heap block the function allocated, or a `static void` helper made of such calls, may
  move past statements that do not name it, as the recipe's conditions require, when the whole
  catalogue, narrow and wide, stays at 0 diverged.
- (Owner, 2026-11-16, answering "which rule may I relax to push the campaign A scores toward 10?") **A file that a Recipe S split produced may be carved again** (Number of Functions, Lines of Code), each new file under the same conditions as the first split (the playbook's Recipe S and its Texture-family rules, the gate that a split product scores at least what its original did, a build in every configuration that compiles the file, no public or MagickPrivate name changed, one function or family per commit). **Long flat chains** (about 30 to 55 one-helper steps whose score does not move until the last) may be committed in a dedicated lane, each intermediate commit that the CodeScene gate refuses taken with `--no-verify` and disclosed, **provided the chain's end score was first measured on a stub probe** and the lane resets the branch if it cannot finish. Public and MagickPrivate signatures stay as they were (the owner did not relax that rule).
- (Owner, 2026-11-16, "You can do all three") **A Recipe S split may share a small `static` helper between the two files** by one `static inline` definition, byte-identical to the original, in a new non-installed private header that both files include (listed under `MAGICKCORE_NOINST_HDRS` in `MagickCore/Makefile.am`); widening the helper to `MagickPrivate` is not taken (it would add a symbol to the library's internal ABI), and copying the helper into both files stays forbidden. The split's own conditions stay (the gate that both products score at least what the original did, a build in every configuration, no public or MagickPrivate name changed, no hot path slowed beyond noise). The lane writes the recipe or amendment in its own `playbook:` commit first. **A timed merge chain for near-twin per-pixel functions** (the `XPack*` LSB/MSB row packers of `xwindow-image.c`) is allowed with the playbook's Recipe MT or a new recipe, each step timed against the baseline binary (median of several runs, no slowdown beyond noise). **A longer lane** may take the 51 to 54 steps of `morphology-apply.c` under the long-flat-chain ruling above.
- (Owner, 2026-11-16, answers to the round-twenty-two questions) **A Recipe S split may share several `static` helpers, a typedef and macros** through the one non-installed private header of the ruling above, each `static inline` function and each typedef and macro byte-identical to the original and defined only there; the ruling's other conditions stand (no copying, no `MagickPrivate` widening, both products at least the original's score, a build in every configuration, no public or `MagickPrivate` name changed, no hot path slowed beyond noise). **A file may be split more than once** (a chain of splits), each split under these rules. **`xwindow-image.c` continues** in a long dedicated lane (the `XPack*` packer merges, the Magnify and annotate/draw twin merges, the carves), each per-pixel step timed against the baseline binary.
- (Owner, 2026-11-16, answers to the round-twenty-three questions) Under the split rulings above: **the private header may hold a shared core of any size** (for example about 30 or more `static inline` helpers, typedefs and macros, as in `quantize.c`'s colour tree); there is no fixed size limit, but **the header is scored like every split product** and must score at least the original's score before the split. **Split files may share a file-scope variable through one accessor**: the variable stays defined once, in one `.c` file, and keeps its storage there; one accessor function, defined in that file and declared in the private header (not installed, not `MagickExport`), is the only new external name per variable; every per-pixel use is timed against the baseline binary as for Recipe TH. **A macro the original defines twice, byte-identically, may become one definition in the private header.** **`visual-effects-pixel-methods.c` may take its three-split chain**, its intermediate drops disclosed. The owner confirmed the lane-written readings of round twenty-three (the self-defined tag in Recipe S, Recipe FB's `return` form, the Recipe PS and D form (b) amendments, Recipe TH and its timing rule) and accepts a disclosed `--no-verify` drop inside a chain of any length when the chain was stub-probed first and its last step raises the file.
- (Owner, 2026-11-16, answers to the round-twenty-four questions) Under the split rulings above: **a private-header helper may hold an OpenMP pragma or a function-level `static` local** (the `quantize.c` remap split), each such helper timed against the baseline binary and its parallel region checked as the OpenMP ruling asks (by-hand write-set reading, `omp_compare` at 1 and 4 threads on cases that really start threads); **a private header may carry a file-scope `static const` object and an `#if`/`#else` macro block verbatim** (`segment.c`); **identical helpers in several private headers may be shared** through one common private header that the others include; **flat carves that add split files without raising the original are accepted** (the two `xwindow-image.c` carves); the seven-split `visual-effects-pixel-methods.c` chain and `visual-effects-polaroid.c`'s grouping by public argument count are accepted; **small Recipe E extractions taken only to clear Overall Code Complexity are accepted** (as `424f6c6ac`); and the round-twenty-four mandate readings are confirmed (Recipe RL step 8, read-only accessors for `static const` objects, a non-inline header helper and a qsort comparator in a header, the disclosed `--no-verify` on a revert to a gate-accepted state).
- (Owner, 2026-11-16, answers to the round-twenty-five questions) **The object code a split duplicates between files (about 38 KB for `quantize.c`) is accepted when it does not really hurt performance** (each duplicated hot path timed against the baseline binary). "If the test cases pass" the owner allows: **a second family header** `<stem>-<family>-private.h` included only by the files that use the family; **a timing harness for `xwindow-image.c`'s annotate and draw paths** so their per-pixel twins can take Recipe TH; **a split declaring an existing external global** (`opencl.c`'s `openCL_library`) in the private header, its linkage unchanged; and **a `morphology-apply.c` chain through a header of 20 or more statics** with a disclosed intermediate drop. "Test cases pass" is read as the narrow and wide oracle catalogues with 0 diverged, plus the timing and OpenMP checks the rulings above already ask for. The question whether `xwindow-image.c` (8.28) is recorded as a plateau was not answered.
- (Owner, 2026-11-17, answers to the round-twenty-six questions: "yes to the questions that lead toward CH 10; if performance will be much impacted, ask again") Read by the agent as: **the `openCL_library` ruling extends to every existing external global that both parts of a split name** (`default_CLEnv`, `openCL_lock`), and a family-only external variable or object-defining include moves with its family; **`split_branch_check` DIFFERENT is accepted when the only differences are lost cross-file inlining and GOT access** and the oracle that reaches the code (wide for OpenCL) is clean; **a chain that raises the original to 10.0 by moving debt into products at or above the original's score is kept**, and the products are then worked toward 10.0 like any other file; a twin merge that lowers its file is not taken; `split_branch_check.py` lists every differing function. Files are **not** recorded as plateaus while a step toward 10.0 may exist. **Any step that measurably slows a hot path beyond noise stops and goes to the owner** before it is committed.
- (Owner, 2026-11-17, on the round-twenty-seven question about `ExecuteRPN` and `CompositeChannelColor`: "do you remember that I gave you an ok to slow down some files before? I kind of regret that now") **No slowdown is accepted for a Code Health gain.** A step that is slower beyond noise in the OpenMP -O2 build (`tools/omp_compare.sh build`, `MAGICK_THREAD_LIMIT=1` and 4 threads, alternating runs beside an A/A run) is not committed; the oracle build (`--disable-openmp`) is not enough evidence for timing. `fx-execute-private.h` (`ExecuteRPN`) and `composite-image.c` (`CompositeChannelColor`) are recorded as performance-bound plateaus: every rewrite that raised them measured 10-66% slower.
- (Owner, 2026-11-18, answers to the round-twenty-eight and #122 questions: "yes to 1, 2, 3, 5. 4 we keep pushing. and for 6 we make it all 10 sooner or later") **The round-twenty-eight mandate texts are confirmed** (Recipe B step 5 block form with a dereference, Recipe DT bare `&&`/`||` operands and *Overall Code Complexity*, Recipe E's `sizeof` extent parameter, Recipes TV and KX). **A loop merge may ignore a different declarator order of zero-initialised per-row arrays** (`91b0836a1`). **In `accelerate-resize.c`'s host code a twin merge may reorder calls to the pure `GetResizeFilter*` getters** (they read the filter and write nothing), **and Recipe TI's one-caller rule is relaxed for that merge**, each step on the wide oracle and timed in the OpenMP -O2 build. **The residual `-morphology DilateIntensity` gap is accepted** (about 1.06 with a small kernel, the fork's instruction count, read as code layout), and **`GetPixelIntensity`'s inlined gamma fast path may come back through a non-installed private header** shared by `pixel.c` and `pixel-gamma.c` under the split-header rulings above (a performance fix the owner asked for; the gain is timed against the fork). **No file is recorded as a plateau**: `fx.c`, `morphology-primitive.c`, `accelerate-point.c`, `morphology-builtin.c` and `animate-window.c` keep being worked; read by the agent as allowing a private header that only one file includes, when it raises that file and itself scores at least the file's score before the move. **Debt that a split moved into a product is not done when the original reaches 10.0**: every product (`composite-image.c`, `compare-similarity-image.c`, `compare-similarity-private.h`, `fx-execute-private.h` and the others) is worked toward 10.0 like any other file. The no-slowdown rule of 2026-11-17 still holds, so `ExecuteRPN` and `CompositeChannelColor` change only by steps that time within noise.
- (Owner, 2026-11-18 evening, "Yea and yes" to PR #126's questions 1 and 9) **A private header that two files include may hold plain `static` (non-inline) helpers when `static inline` measured slower**: `pixel-gamma-private.h`'s `DecodeSRGBGamma`/`EncodeSRGBGamma` stay plain `static` (one copy per includer), because `static inline` made `-shade`, `-paint` and `-normalize` 5-7% slower; the helper is still defined once, byte-identical, and timed. **Evidence of no slowdown for a hot-path step** may be callgrind instruction counts (Ir) of the hot functions, base against candidate, flat (within about 0.05%), together with wall-clock timing bounded by an A/A run (41 rounds, at least two runs, one with roles swapped); a consistent rise in Ir, or a ratio above 1.00 beyond the A/A spread in both orders, is a slowdown and stops the step.
- (Owner, 2026-11-18 evening: "Maybe you are overdoing the speed checks? Maybe only check that when there is a suspicion that it will decrease the performance") **Time a step only when there is a reason to suspect a slowdown.** No timing is needed when the object code is identical (or differs only in `__LINE__`/`__FILE__` immediates), or when the step touches only code that runs once per call or less (argument parsing, setup, acquisition and release, error and cleanup paths, progress reporting, X11/UI code, the translator side of `fx.c`), or only comments, docs and tools. A step is suspect, and is measured (callgrind Ir of the hot function first; wall-clock bounded by A/A in both orders only if Ir rises or the change is to layout-sensitive inlining), when it changes code that runs per pixel, per row or per kernel element in an operation, changes inlining or calls inside such a loop, or rearranges an OpenMP region's body. The no-slowdown rule itself is unchanged; reviewers re-time only suspect steps, and a branch-wide audit is run when a merge collects many suspect steps.
- (Owner, 2026-11-25, answers to M143's questions) **A stub-probed chain may take intermediate drops with `--no-verify`**: a commit may skip the CodeScene pre-commit hook when the chain's end state was probed before its first step, its last step raises the file, and each such commit names the probe and the end score; this widens the 2026-11-18 rule, which allowed `--no-verify` only for Code Duplication reappearing. **The bar for a header carved out of an already-carved file is the file's score before its first carve** (draw-primitive.c 3.92, not its later 8.04); the low header is then worked toward 10 like any other file. **File-level ratio findings (*Primitive Obsession*, *String Heavy Function Arguments*) are worked toward 10 with Recipe B bundles** of static functions' arguments, not recorded as plateaus. **The old mutation build directories `build-oracle/mull-*` may be deleted** when free disk space runs low.
- (Owner, 2026-11-27: "yes", to option (b) of "we trust the test suite, right?") **A behaviour-preserving rewrite that no recipe covers may be made on code the oracle executes**: every changed line is executed by at least one case (the oracle lcov, or a coverage run of the cases that reach the function), the whole catalogue runs clean (known divergences aside), `refactor_guard.py` and `--calls` are run as for any step, and the commit carries `Recipe: none`, `Verified: oracle` and the argument for the equivalence in its message (for example `return(EOF);` inside a `switch` becomes `c=EOF; break;` when the function's only statement after the `switch` is `return(c);`). It does not cover code no case reaches, code this build does not compile, public signatures, literals or arithmetic, and the timing rules apply unchanged.
- (Owner, 2026-11-30: "yes, accepted", to option (a) of 2026-11-27) **A block no case reaches may move by a catalogue recipe on guard-level evidence, throws included**: inside a function the oracle reaches or not, a block the oracle lcov shows unexecuted may move by a recipe whose guard fingerprint is exact (the *Guard-verified* list in the playbook, with each recipe's own checks), and a block that throws through `GetMagickModule()` may move too, the reported function name becoming the helper's as at the oracle level. The proof is the build, `refactor_guard.py` `OK` with `--calls` showing only the recipe's expected fingerprint, and, where the object code can be compared, `tools/obj_modulo.sh`; the commit carries `Verified: guard` and quotes the lcov line counts that show the block unreached. `Recipe: none` rewrites stay limited to executed code.
- (Owner, 2026-11-30: "yes, accepted", to option (c) of 2026-11-27) **Code in a branch this Mac does not compile, but ImageMagick's Linux or Windows CI does, may be changed by a catalogue recipe**: the pipe, FIFO and `posix_fallocate` branches, a delegate the Mac build lacks. Each such step is checked, before the commit, by `tools/ci_gcc_mimic.sh -D <the branch's macro>` (the Linux gcc job's flags, no delegates), by the oracle in a build that compiles the branch where there is one (`MODULES=1` for `module.c`'s loader, ORACLE.md), by `tools/split_branch_check.py` or `tools/obj_modulo.sh` in a build that compiles the branch where one exists, and by a green CI run on the pushed branch before the PR is called ready; the commit names the configuration that compiled it. X11, OpenCL and Windows-only branches stay out on the Mac (campaign A's wide build covers the first two).
- (Owner, 2026-11-30 afternoon, answers to PR #139's questions) **Recipe UB's arm form is confirmed for an arm no build or CI job compiles**: such an arm (module.c's `#else` of `MAGICKCORE_INSTALLED_SUPPORT` in `GetMagickModulePath`, cipher.c's no-cipher stubs, memory.c's `MAGICKCORE_ANONYMOUS_MEMORY_SUPPORT` arms in de6f06b7b and a2f8ad3e7) may move verbatim into a fragment header by Recipe UB, with UB's proofs. **TransferVirtualPixelRun's measured 0.3-1 % (4 threads, under load) is accepted**, and DrawGradientRow may be timed and taken. **Code no case reaches may take guard-level steps inside OpenMP regions** ("we concluded the test coverage as good enough"): image-view.c's iterators and similar unreached parallel loops, with the OpenMP-build object comparison (an `-fopenmp` build, `tools/obj_modulo.sh` or `obj_identical.sh`) standing in for `omp_compare`, and the shared-write rules of the OpenMP section checked by reading. **Ruling (a) covers moving a whole unreached OpenMP region** (ClonePixelCacheRepository's metacontent loop) on the same evidence. **libraqm may be installed on the Mac** (Homebrew), so RAQM branches are checked under ruling (c).
- (Owner, 2026-11-30 evening: "1 to 3 are ok. 4 yes. 5 yes. 6 yes.", to M145 round 2's questions) **Recipe AP, *Unreached functions: Recipe PC* and PS step 7 at guard level stand** (object identity with OpenMP off plus `tools/omp_obj_modulo.py` with OpenMP on). **A statement under `#pragma omp atomic` may be rewritten to reach the same shared object through its address** (`progress++` to `(*progress)++`, Recipe AP). **image-view.c's five iterators may share one row-loop driver although their `magick_number_threads` arguments differ** (the pragma clauses of unreached code change; the driver takes them as arguments, each call passing what its iterator passed). **A UB fragment may change what `__FILE__`/`__FILE_NAME__` and `GetMagickModule()` report in a build that compiles the arm** (the fragment's name instead of the including file's). **Ruling (a) covers recipes beyond the *Guard-verified* list** when every moved unreached line is proven by object identity (`obj_identical.sh` IDENTICAL or `obj_modulo.sh` MODULO-IDENTICAL) and `refactor_guard.py --calls` (Recipe RC's inner-break form in 72014ae64). **Recipe FB on executed code may rest on the oracle** (every changed line executed, the reaching cases 0 diverged) when `obj_identical.sh` differs only in stack offsets; 07b3bd6fd, committed as `Recipe: none`, is such an FB step.
- (Owner, 2026-11-30 night: "1 yes, 2 yes 3 ok to do an intermediate drop to improve later", to PR #139's round-3 questions) **image-view.c's five row functions may merge into one generic row function at guard level** (fetch views chosen by NULL, per-iterator adapters; a rewrite of unreached code proven by object comparison with OpenMP off and `tools/omp_obj_modulo.py` with it on, `refactor_guard.py --calls`, and reading). **Recipe FB step 6 may rest on the oracle when the object differs only in stack frame size**, also when a line of the moved fill's loop is unreached (DrawDashPolygon's `segment`). **A chain may take intermediate drops before its end state is probed** (small files where clearing the last Complex Method exposes Overall Code Complexity: blob-stream.c, blob-query.c): each dropping commit is made with `--no-verify`, says so and names the chain's goal; the file must end the round at or above its score before the chain's first step, or the chain is reverted.
- (Owner, 2026-11-30 late night: "1 yes 2 ok, we fix it later", to lane b's round-4 questions) **An assert moved into a shared prologue may report the helper's name** (Recipe GR's `IterateImageView`, as error and log calls already may). **A step that raises its file may lower another file a little when it adds a line there** (Recipe B on `IsRegionInsideCache`: cache-virtual-private.h 9.09 to 9.38, cache.c 8.17 to 8.16): the commit discloses the other file's drop (`--no-verify`), and the drop is listed as owed in the campaign's PR until a later step wins it back.
- (Owner, 2026-12-01: "yes to all your questions. you can also run timing if you want", to M146's lane questions) **Held per-pixel or per-row steps may be timed on a quiet machine and committed when within noise** (pixel.c `IntensityFromSamples` by Recipe SD and `LoadBlendSamples` by Recipe B, the cache-read/write chain with one timing pass at the chain's end, cache-nexus `SetPixelCacheNexusPixels`, the draw-primitive-render twins); lane b's five committed but untimed hot-path steps (cache.c c1 to c3, cache-image i3 and i6) are to be timed the same way. **Recipe S argument-count splits are allowed** for annotate.c `FormatMagickCaption`, draw.c `DrawPatternPath`, geometry-meta.c `ParseMetaGeometry` and delegate-invoke.c `GetDelegateCommand`/`InvokeDelegate`. **Linux-only branches may change with Linux CI as the only compile check** (cache-clone-private.h `ClonePixelCacheOnDisk`'s `sendfile` branch). **Recipe UB may move OSS-Fuzz `FUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION` blocks** (random.c). **Recipe SM may move `#if` groups under the 2026-11-13 nested-`#if` ruling** (as confirmed in 487c70c56). **`(void) x;` fixes for pre-existing `-D NDEBUG` unused-variable warnings are allowed** (the utility-base64, utility-expand and utility-list headers, delegate-invoke.c `OpenInvokeDelegate`). **pixel.c `SortImagePixels` may take Recipe AP** after a lane adds a large-image case, checked with `omp_compare`.
- (Owner, 2026-12-02: "accepted", to PR #140's timing of lane b) **Lane b's five hot-path steps are accepted as timed**: `cache.c` `ddec006ae`, `13e5259f0`, `c2927eec2` and `cache-image-private.h` `850379c21`, `312d4fc77`, timed in one pass (lane b start `37445acfb` against tip `1471dbae2`, OpenMP -O2 gcc-16 builds, 41 alternating rounds per order beside A/A). The one result outside the A/A spread was at most about 0.5 % on single-thread morphology (2000x2000), in one of two re-runs; all other conditions were within noise.
- (Owner, 2026-12-03: "yes of course", to M147's question (a)) **Windows-only branches in campaign B's files may change by a catalogue recipe on MSVC evidence**: code under `MAGICKCORE_WINDOWS_SUPPORT`, `_WIN32`, `_MSC_VER` and the like (in `locale.c`, `module.c`, `utility.c`, `type.c`, `configure-paths.c`, `token-glob.c`, `deprecate.c`, `string.c`, `policy-path.c`), which the Mac does not compile and the oracle does not run. Each step is built on the Windows machine with MSVC, base and candidate, warning-clean at ImageMagick's CI level, and proven by an object comparison of the two builds (guard-level evidence as in ruling (a), with `refactor_guard.py --calls` on the Mac where it applies), then by a green Windows CI run before the PR is called ready; the commit carries `Verified: guard` and names the MSVC configuration. `nt-base.c` and `nt-feature.c` stay written off unless the owner says otherwise.
- (Owner, 2026-12-03 evening: "don't be too strict now, better to reach 10", on the first MSVC results) **A Windows-only step whose MSVC objects differ only in code generation is accepted** when the step is a catalogue recipe whose equivalence was checked by reading, the Mac checks passed and MSVC adds no warning: a helper emitted out of line and called instead of inlined, a different inlining decision for an existing callee, register allocation or instruction scheduling. A difference in what the code computes (a changed constant, a dropped or added call or memory access, a changed branch condition) still fails the step. Code that no Windows CI configuration compiles (`deprecate.c` under `MAGICKCORE_EXCLUDE_DEPRECATED`) is checked in the configuration that does compile it (`-Config MAGICKCORE_EXCLUDE_DEPRECATED=off`).
- (Owner, 2026-12-04: "yes, sure, skip the timing step in such cases!!! timing is where we believe it might hurt performance. not for every single change") **Time a hot-path step only when its object code does more work per iteration**: a call added inside a per-pixel, per-row or per-kernel-element loop or an OpenMP region (a helper kept out of line there), more memory loads or stores or branches per iteration, or a loop that is no longer vectorised. A step whose object code differs only in code generation (register allocation, instruction scheduling, the order of loads, block layout, frame size, an extra register move) is committed without timing and without a `Timing: pending` line; so is every step outside hot paths, as the 2026-11-18 evening ruling already says. The commit body names which case applies, from reading the object diff. When unsure, time it.
- (Owner, 2026-12-04 afternoon: "yes to 1-4 ... skip that", to PR #141's questions as summarised in chat) **(1) Lane a's `2d8a3e886` and `1616c4a7a` are accepted as timed** (about 1-1.5 % on a single-thread 4-pixel-row stress, none at 4 threads or on a 4000x4000 negate). **(2) The 2026-12-01 Recipe S argument-count split ruling extends to** `cache-view.c`'s 7 public functions (into a `cache-view-region.c`, with `struct _CacheView` and its static helpers in a non-installed private header), `module.c`'s `InvokeDynamicImageFilter` (the split carries both arms of `MAGICKCORE_MODULES_SUPPORT`), `log.c`'s `LogMagickEventList` (into a `log-event.c`; `GetLogInfo` may become `MagickPrivate`, or the cache loader may move to a shared private header with `MagickPrivate` accessors) and `color.c`'s `QueryColorname` (into a `color-name.c`, adding `MagickPrivate` `ColorCacheReference`, `ColorSemaphoreReference` and `IsColorCacheInstantiated`). **(3) A Mac round may move `token-glob.c`'s `GlobExpression_` loop whole into a helper, carrying its `#if !defined(MAGICKCORE_WINDOWS_SUPPORT) || defined(__CYGWIN__)` arm unedited**, checked by the oracle plus an MSVC object comparison (`docs/refactoring/WINDOWS-MSVC-CHECK.md`); the Recipe OH amendment `3101be299` is confirmed. **(4) A Recipe B bundle of `draw-private.h`'s `GetFillColor` and `GetStrokeColor` (x, y as `const OffsetInfo *`) may change campaign A's caller in `paint-floodfill.c` and the callers in `annotate-render-private.h` and `annotate-freetype-private.h` in the same commit**; the calls run per pixel, so the 2026-12-04 timing rule applies. **No oracle cases are added for unreached code** (question 7 skipped): such code, `memory-quantum.c`'s `CopyMagickMemory` included, moves under the 2026-11-30 ruling (a) on guard-level evidence.
- (Owner, 2026-12-04 afternoon: "you cannot change signatures of public functions (q11) q12 sounds fine. 13 as well", to PR #141's questions 11-13) **(11) Public function signatures never change.** A file whose only remaining finding is Excess Number of Function Arguments (or String Heavy Function Arguments) on `MagickExport` functions is at a final plateau, recorded as such (`annotate-caption.c`, `exception-throw.c`, `image-filename.c`, `image-fill.c`, `image-view.c`, `pixel-export.c`, `pixel-import.c`, `quantum-export.c`, `quantum-import.c`, `constitute-pixels.c`, `string-format.c`, `type-family.c`, `draw-pattern.c` and the like); the argument-count splits allowed by name (2026-12-01, 2026-12-04) move such functions unchanged, they do not alter them. **(12) `pixel-accessor.h` (installed) may receive new `static inline` helpers that are not `MagickExport`**; its per-pixel accessors fall under the 2026-12-04 timing rule. **(13) `draw.c`'s `DrawPatternPath` split, which compiles the MVG renderer into both `draw.o` and `draw-pattern.o` (about 44 KB of text each), is accepted.**
- (Owner, 2026-12-05 morning: "ok to solve q5. [q9] can do small edits to coders, why not? small stress test diffs in performance are ok", to PR #143's questions 3, 4, 5 and 9) **(5) `cache.c` may move `GetAuthenticOpenCLBuffer`'s `#if MAGICKCORE_OPENCL_SUPPORT` block unchanged into a new file (Recipe S), and split the public `PersistPixelCache` by the argument-count form, `CopyOpenCLBuffer` becoming `MagickPrivate` (definition line only)**; evidence is the oracle (its OpenCL cases included) plus an OpenCL-enabled compile of the moved code. **(9) A step may make small edits to call sites in `coders/`** when it changes a MagickCore static inline or private function those coders call (`delegate-private.h`'s `FormatSanitizedDelegateOption` in `pdf.c` and `video.c`), all in the same commit; the oracle cases that reach the coder, a Mac object comparison of the Windows arm (`-D MAGICKCORE_WINDOWS_SUPPORT` where it compiles, or the preprocessed text otherwise) and a green Windows CI run are enough. Coders are otherwise still out of scope. **(3, 4) Small slowdowns seen only in a stress harness are accepted**: `e6b16044b`, `fef6fa7ec`, `8130f4a08`, `f32dd0bce`, `61982ff43`, `1bdd7d624` and `917dedd96` stay. Read the same way, the six M149 lane a commits reverted for +0.8 to 1.9 % on the same C API 2x2-region stress, with every CLI workload within noise (`94da2ec6e`, `78bbb8364` and the four built on them), are restored. A slowdown on a command-line workload beyond the A/A noise still reverts the step.
- (Owner, 2026-12-06: "1 is ok. 2 try again 3 as you wish 4 sure", to PR #144's questions) **(1) `cache.c`'s three `MagickPrivate` functions `GetAuthenticPixelCacheNexus`, `GetVirtualPixelCacheNexus` and `QueueAuthenticPixelCacheNexus` may take a Recipe B bundle of their arguments**, changing every caller inside MagickCore in the same commit (they are hidden-visibility, declared in non-installed headers); this relaxes the 2026-11-16 "MagickPrivate signatures stay" rule for these three only, and the 2026-12-04 timing rule applies (they run per row). **(2) `quantum-export-private.h` and `quantum-import-private.h` are not plateaus: a redesign of the per-pixel paths is to be tried**, each per-pixel step timed (OpenMP -O2 build, CLI workloads, A/A in both orders; a CLI slowdown beyond noise reverts the step). **(3) The open questions of #142 (3, 8, 9) and #143 (1, 2, 6, 7, 8) were left to the agent**, which reads them as: #142 q3, `blob-raw-read.c`'s getc/gzgetc chains may be restructured when the object diff shows no added work per byte, and timed; q8, the 2026-12-01 argument-count split ruling extends to `profile.c` (`ProfileImage` with its LCMS helpers, `AppendImageProfileProperty`); q9, `token-glob-loop-private.h`'s `MatchGlobPattern` switch may move a second time, with the oracle and an MSVC object comparison; #143 q1 Recipe HL stays a recipe of its own, q2 the rule 2 precondition amendment `472830b33` stands, q6 the `InjectImageBlob` split and amendment `379411bd9` stand, q7 `resize/6ee45e9cfa` stays in the catalogue as a load-sensitive case (rerun alone when it diverges), q8 the six cherry-picked `deprecate.c` steps stand. **(4) Recipe UB's *Windows-compiled arm form* (`f08a4d9f9`) is confirmed.**
- (Owner, 2026-12-06 evening: "1 yes. 2 yes. 3. ok. please fix that", to PR #144's questions 5-7) **(5) Splitting `quantum-export-private.h` and `quantum-import-private.h` into 35 and 42 family headers by Recipe OH is accepted.** **(6) `profile-property.c`'s `MagickPrivate` `AppendImageProfileProperty` may take a Recipe B bundle of its arguments**, its callers inside MagickCore changed in the same commit, as ruling (1) of 2026-12-06 allowed for `cache.c`. **(7) An assert moved behind a bundle may print the bundle's member expression** (`query->image` in `GetVirtualPixelCacheNexus`), as a moved assert may name its helper (2026-11-30). Question 8 (lifting the `nt-base.c`/`nt-feature.c` write-off) was not answered: they stay written off.
- (Owner, 2026-12-06 night: "tomorrow we refactor them. it's ok even without test coverage there.", answering PR #144's question 8 after being told why the four files were written off) **The 2026-10-04 write-off of `nt-base.c`, `nt-feature.c`, `distribute-cache.c` and `vms.c` is lifted; they are refactored from 2026-12-07 although no oracle case executes their code.** The evidence is what the code allows: for `nt-base.c` and `nt-feature.c` (Windows only) the MSVC base/candidate build and object comparison of the 2026-12-03 ruling, warning-clean at CI level, plus green Windows CI; for `distribute-cache.c` (compiled on the Mac, reached only through a TCP cache server the oracle does not start) the Mac's object checks, `refactor_guard.py` and the warning tools, as for any unreached function; `vms.c` (OpenVMS only) is held at 9.68 by its function arguments alone. A step whose object code changes carries no behavioural proof there: say so in its message (`Verified: guard`). Every other rule (recipes, public signatures, literals, one step per commit) applies unchanged.
- (Owner, 2026-12-07: "Sure, you can tell windows that you take over these? Go for it", after being told that campaign B was complete and campaign A had been idle since 2026-11-30 with 36 headers below 10.0) **Campaign A's 36 headers below 10.0 move to campaign B (the Mac)**: accelerate-kernels-blur-private.h, accelerate-kernels-contraststretch-private.h, accelerate-kernels-despeckle-private.h, accelerate-kernels-equalize-private.h, accelerate-kernels-function-private.h, accelerate-kernels-localcontrast-private.h, accelerate-kernels-modulate-private.h, accelerate-kernels-motionblur-private.h, accelerate-kernels-noise-private.h, accelerate-kernels-pixel-private.h, accelerate-kernels-resizehorizontal-private.h, accelerate-kernels-resizevertical-private.h, accelerate-kernels-resizeweight-private.h, accelerate-kernels-rotationalblur-private.h, accelerate-kernels-unsharpmask-private.h, accelerate-kernels-wavelet-private.h, colorspace-hcl-plain-to-rgb-private.h, colorspace-hcl-to-rgb-private.h, colorspace-hsb-hsi-to-rgb-private.h, colorspace-rgb-to-cie-entries-private.h, colorspace-rgb-to-hcl-hsb-private.h, colorspace-rgb-to-hsv-private.h, colorspace-rgb-to-lchab-private.h, colorspace-rgb-to-lchuv-private.h, colorspace-rgb-to-oklab-private.h, colorspace-rgb-to-xyz-private.h, colorspace-rgb-to-ycc-private.h, colorspace-rgb-xyz-cat02-private.h, colorspace-to-rgb-private.h, compare-similarity-mepp-private.h, compare-similarity-metric-private.h, compare-similarity-phase-private.h, composite-channel-private.h, composite-pixel-blend-area-private.h, composite-pixel-over-private.h, fx-execute-private.h. They are worked under every rule that held for them in campaign A (AGENTS.md, the playbook, the 2026-11-17 no-slowdown ruling and the OpenMP rules; `fx-execute-private.h` stays a recorded performance-bound plateau unless a step is timed as no slower), on `campaign/M<nnn>` branches. Campaign A keeps its `.c` files and any header not listed; the Windows session does not change the listed headers from this date.
- (Owner, 2026-12-07 night: "4 yes sure. 6 ok.", to PR #148's questions 4 and 6) **(4) A campaign B step on a reassigned header may change its callers in campaign A's files and in `coders/` in the same commit** (the bundled composite-pixel functions' callers in `enhance-tone.c`, `shear.c`, `distort-map-private.h`, `coders/pango.c` and `coders/svg.c`), when every caller keeps its score and the oracle cases that reach them do not diverge. **(6) The playbook amendments `9a7c36c4e` (Recipe OH middle-run form for a header with several includers) and `32b7102fe` (Recipe B maker callers) are confirmed.** Question 1 was answered by merging #148 before #147 (2026-12-07); question 3 is recorded below.
- (Owner, 2026-12-07 night: "sure, do that!", to the proposal that PR #148's question 5 is answered by the 2026-12-04 timing ruling) **(5) On `fx-execute-private.h`, a step whose object code differs from the base only in code generation counts as doing no more work per pixel**, so it is allowed under the 2026-11-17 plateau ruling without timing. Examples are swapped compare operands, fewer alignment nops, register allocation or block layout, here on the expression-translation and exception paths. The commit body says so, from reading the object diff. A step that adds work per pixel is still timed, and it reverts if a CLI workload is slower beyond the A/A noise.
- (Owner, 2026-12-07 night: "ok, sounds like we should skip them", to PR #148's question 2 after being told that the kernel headers' remaining findings sit in OpenCL kernel source held in string literals) **(2) The 16 `accelerate-kernels-*-private.h` headers below 10 are final plateaus.** Their findings (kernel arguments, kernel complexity) can only be fixed by editing the OpenCL source, which is a literal; re-cutting them into more fragment files (M152 lane a, branch `campaign/M152-a`, not merged) raises the mean but leaves every finding in place, so it is not done. A later round may reopen them only if the owner allows kernel-source edits and an OpenCL runtime proves the kernels' output unchanged.
- (Owner, 2026-12-07 night: "we accept that yes", to PR #148's question 3) **(3) Campaign B may time the reassigned headers' per-pixel steps by wall clock instead of campaign A's callgrind rule** (inclusive Ir at most +0.01 %), since the Mac has no valgrind. The protocol is the one the 2026-11-17 ruling names: OpenMP -O2 gcc builds, 41 alternating rounds per order (AB and BA) beside an A/A run, at 1 and 4 threads, on CLI workloads that reach the step. A step that is slower beyond the A/A noise in both orders is reverted, or amended under the 2026-12-04 ruling. The 2026-12-04 rule on when to time (only when the object code does more work per iteration) applies unchanged.
- (Owner, 2026-12-10 evening: "B and C are ok for sure", to PR #150's timing questions B and C) **(B) `modulate:colorspace=HCLp` +1.2 % at 1 thread (+0.2-0.4 % at 4) from the `XYZToRGBTarget` adapter steps on `colorspace-hcl-to-rgb-private.h` (`43c25ba660`, `9755ee00ca`, `d46de73916`, `1bf6459db8`) and (C) +0.1-0.8 % on the composite Hue, Lab Hue, Modulate and Modulate-with-args workloads from the per-call `GenericToRGBContext` stores (`2acb08f0d`, `8294b0d86`, `b83c7c26ea`) are accepted**; the steps stay. Question A (DivideSrc +1.5-3.2 % from the `CompositeChannelColor` range split) is open: the owner asked for a new fix rather than the revert.
- (Owner, 2026-12-11: "We can accept some slowdowns to get this done. It's now more important to reach ten than saving the secondary performance, unless the effect is ridiculously large.") **From 2026-12-11 Code Health 10 takes priority over secondary performance: a step that reaches or approaches 10 is kept even when timing shows a slowdown, unless the slowdown is very large** (read as more than 10 % wall clock on a CLI workload at 1 or 4 threads; such a step goes to the owner before it is kept). Slowdowns below that are measured and reported, not reverted. This supersedes the no-slowdown rule of 2026-12-03/05 for the remaining work. It answers PR #150's question A: the `CompositeChannelColor` range split stays as at `a3e5d9a7d0` (DivideSrc fixed; Dst +6.7 %, SrcOut +5.2 %, Mathematics +4.0 %, LinearBurn +3.0 %, MinusDst +2.2 %, Exclusion +2.0 %, ModulusAdd +1.0 % at 1 thread accepted), and it opens route (a) of question 5 (target-only method types for the colorspace converter tables). The rulings on public signatures and on the OpenCL kernels are unchanged.
- (Owner, 2026-12-11 afternoon, in the session after PR #151: "no, then we leave it!", asked whether `pixel-accessor.h` should reach 10 by changing `GetPixelInfoRGBA` to four arguments) **`pixel-accessor.h` stays at 9.68.** `GetPixelInfoRGBA` is a `static inline` function of an installed header, so its signature is public API under the 2026-12-04 ruling (q11, q12) and does not change. In the same exchange `colorspace-convert.c` and `enhance-color.c` were confirmed as held at 9.68 by `MagickExport` signatures (`ConvertHSLToRGB`, `ConvertRGBToHSL`, `SigmoidalContrastImage`) and recorded as final plateaus in the close-out ledger.
- (Owner, 2026-12-09: "yes to that question", asked whether campaign B may bundle the arguments of the two `MagickPrivate` functions that alone hold their files at 9.68) **`colorspace-generic-rgb.c`'s `ConvertGenericToRGB` and `xwindow-free.c`'s `XFreeResources` may take a Recipe B bundle of their arguments**, every caller inside MagickCore changed in the same commit (they are hidden-visibility, declared in the non-installed `colorspace-private.h` and `xwindow-private.h`), as the 2026-12-06 rulings allowed for `cache.c` and `profile-property.c`. `ConvertGenericToRGB` runs per pixel (the composite hue operators), so the 2026-12-04 timing rule applies to it. `xwindow-free.c` is campaign A's X11 file; campaign B makes this one step there, checked in the wide build. The other 69 `.c` files at 9.68 are held by `MagickExport` signatures and stay final plateaus.
- Modify a `static const` data table.
- Fix a bug you noticed. Report it.

## Verification sequence

### Before you start on a function

The oracle only protects code its cases reach and check. Find out which level of evidence
the function is at, then decide:

```bash
python3 tools/oracle/casemap.py <Function>     # which cases execute it
```

- **some case executes it**: oracle-verified; the whole playbook applies. Do not run
  mutation testing first (owner's decision, 2026-10-27): the harness is finished, and
  its cases are the protection.
- **no case executes it**: guard-verified; only recipes E, G and P,
  with `refactor_guard.py --calls` reporting `OK`, and every argument of every call you
  add checked against its parameter by reading; and Recipe D's *Unreached functions*
  form, whose proof is `tools/obj_identical.sh` printing `IDENTICAL` for the whole
  object file (owner, 2026-10-30), or `tools/reuse_check.py` with
  `tools/obj_modulo.sh` (owner, 2026-11-10); and Recipes B and N with the playbook's
  *Unreached functions: B and N* checks (`tools/struct_fill_check.py`,
  `tools/obj_modulo.sh`; owner, 2026-11-10); and Recipe I with its
  *Unreached functions: Recipe I* checks (`tools/targets_fill_check.py`,
  `tools/obj_modulo.sh`; owner, 2026-11-10); and Recipe SD with its *Unreached functions:
  Recipe SD* checks (`tools/switch_split_check.py`, `tools/obj_modulo.sh`,
  `refactor_guard.py --calls`; **the agent's addition of 2026-11-13 under the owner's OK of
  2026-11-10 to evolve the recipes, for the owner's confirmation**); and Recipe WP's step 8
  for a wrapper no code calls (`tools/obj_modulo.sh`, `refactor_guard.py --calls`; **the
  agents' addition of 2026-11-15 under the same OK, for the owner's confirmation**).

The rules are in the playbook, *Two levels of evidence*; the reasoning and the measured
results are in [`docs/refactoring/VERIFICATION.md`](docs/refactoring/VERIFICATION.md).
Say in the commit message which level verified the step. When a function is not ready
and a few cases would change that, report the gap: adding cases beats refactoring on the
guard alone.

### After every commit

Run all four, in this order:

```bash
# 1. it still builds, also under ImageMagick's own CI warnings (macOS -Werror, MSVC)
tools/oracle/build.sh cand
tools/ci_warnings.sh <the file you changed>
tools/cxx_warnings.sh <the file you changed>   # as C++: MSVC's bool/enum, shadowing

# 2. no constant was removed or altered (add --calls after an extract or split)
python3 tools/refactor_guard.py <the file you changed>

# 3. behaviour is byte-identical on every case that reaches the function - seconds
python3 tools/oracle/oracle.py run --function <Function>

# 4. the metric improved
python3 tools/ch.py --review <the file you changed>
```

For step 3, name the function you refactored, not a helper you just extracted from it:
the case map knows the original names, and the original still calls the helper.

`refactor_guard.py` reports one of three things:

| Outcome | Meaning |
| --- | --- |
| `OK` | No literal changed. |
| `FAIL` | A value vanished, or a count dropped while another rose: a substituted constant or deleted logic. |
| `WARN` | Counts only dropped with every value still present (deduplication), or only rose (a new guard clause with its own `return`). A request for a second look, not a pass. |

If the guard fails or the oracle diverges, revert immediately:

```bash
git checkout -- <file>
```

### Before pushing a branch

```bash
python3 tools/oracle/oracle.py run              # the whole catalogue, ~2 minutes warm
```

## CodeScene

Code Health is measured with CodeScene, through its MCP server (`cs-mcp`) where the
harness has one, or through `tools/ch.py`, which talks to the same server. Do not use the
`cs` command-line tool for measurement.

- After changing code, run `code_health_review` (or `tools/ch.py --review`) on each changed
  file. If Code Health drops, fix the issues, review again, and confirm the result with
  `code_health_score`.
- Before finishing, run `pre_commit_code_health_safeguard` (or
  `tools/codescene_precommit.py`), and stop only when it passes.
- This applies to the campaign's own tools in `tools/` as well as to ImageMagick's
  sources. For ImageMagick, the playbook's rules still decide which changes are allowed.

## Commits

- One recipe, one function, one commit.
- Message format: `refactor(<file>): simplify <function>`, e.g.
  `refactor(MagickCore/resize.c): simplify ScaleImage`, a body that says what moved, and
  two trailers: `Recipe: <code>` (a code in the playbook) and `Verified: oracle` or
  `Verified: guard`. `python3 tools/check_trailers.py` checks them.
- Never squash several functions into one commit. The campaign relies on being able to
  revert a single step.
- The CodeScene gate, `tools/codescene_precommit.py`, checks what is staged: no library
  file may lose Code Health, and a genuinely new one must score 10.0. Code that only
  moves is held to what it scored before: a file split off another (Recipe S) must
  score at least what its original scored, and in a merge a file identical to the
  merged branch's version is skipped (owner, 2026-10-30). `.githooks/pre-commit` runs
  it on every commit once the clone is set up with `git config core.hooksPath .githooks`.
  It needs `cs-mcp` on the `PATH` (or `CS_MCP_BINARY_PATH`) and `CS_ACCESS_TOKEN`. Do not
  bypass it with `--no-verify`; when it refuses, stop and report, as the playbook says.

## Git remotes and pull requests

This checkout is a **fork**, and the two remotes are easy to confuse:

| Remote | Repository | Use |
| --- | --- | --- |
| `origin` | `empear-analytics/ImageMagick-uplift` | **The target for everything.** |
| `upstream` | `ImageMagick/ImageMagick` | The public project. Fetch only. |

> [!WARNING]
> **Every pull request must target `empear-analytics/ImageMagick-uplift`.** Never open one against
> `ImageMagick/ImageMagick`.

GitHub's "Compare & pull request" button and `gh pr create` both default the base to the
**upstream parent** when the repository is a fork, so the wrong target is the default.
Always name it:

```bash
gh pr create --repo empear-analytics/ImageMagick-uplift --base main
```

`upstream` has its push URL set to `DISABLED`, so a push to it fails rather than
succeeds. Keep it that way. This work is private research, not a contribution.

## When to stop

Stop and report, rather than pressing on, whenever:

- No case executes the function you want to change.
- The build fails and the fix is not obvious.
- The guard fails, or the oracle diverges, and you do not understand why.
- A function's control flow is too tangled to transform confidently.
- The change would touch OpenMP, a public symbol, or code this build does not compile (beyond
  what the 2026-11-30 ruling (c) allows).
- You want to make a change the playbook does not cover and cannot add as a recipe.

**An unfinished task is an acceptable outcome. A silently changed image library is not.**
Reporting "I completed 2 of 5 steps and stopped because step 3 was unclear" is a good
result.
