# MSVC checks for campaign B's Windows-only branches

Owner's ruling, 2026-12-03 (`AGENTS.md`): code in campaign B's files that only Windows
compiles (`MAGICKCORE_WINDOWS_SUPPORT`, `_WIN32`, `_MSC_VER`, ...) may change by a
catalogue recipe, proven by an MSVC build of base and candidate and an object comparison.
The Mac session (campaign B) writes the steps; the Windows machine checks them. This file
is the contract between the two sessions.

## Who does what

- **Mac session (B)** commits each Windows-branch step on `campaign/M147-win`, one recipe
  per commit, with the usual `Recipe:` trailer, `Verified: guard` (the hook accepts only `oracle` or
  `guard`) and a body line `MSVC CHECK PENDING`. It pushes the
  branch and appends a line per commit to the queue below.
- **Windows session** pulls `campaign/M147-win`, checks every queued commit as described
  below, and pushes its verdicts back in this file's *Results* table (a docs-only commit on
  the same branch). It does not change source files. A step that fails is reported, not
  fixed.
- The Mac session then names each passed commit's MSVC result in the PR (and in a
  follow-up note commit), drops failed steps, and merges the branch into `campaign/M147`.

## The check, per commit `C`

Configuration: the Windows CI job (`.github/workflows/main.yml`, `build_windows`):
`Configure.Release.x64.exe /noWizard /VS2026 /x64 /static`, Release, x64, the
`windows-x64-static-openMP` dependencies. Build that configuration once; then for each
commit only the changed MagickCore files need recompiling.

1. Compile each `.c` file the commit changes (and each `.c` that includes a changed
   header) at `C^` (base) and at `C` (candidate), with exactly the compiler flags the
   solution uses for that file.
2. **Warnings**: the candidate must add no warning over the base for that file (the CI
   level, plus `/W4` as a stricter look; report any new `/W4` warning even if CI would
   pass).
3. **Objects**: compare `dumpbin /disasm /relocations` of the two `.obj` files, after
   removing what is expected to differ: `__LINE__` immediates, `__FILE__`/string-pool
   symbol names, section/COMDAT ordering, timestamps. Report one of
   - `IDENTICAL` (byte or normalised-disassembly identical),
   - `MODULO-IDENTICAL` (same instructions per function once functions are matched by
     name; a moved static helper may be inlined or emitted separately: say which),
   - `DIFFERENT`, with the differing functions and a short excerpt.
4. Repeat 1-3 for `x86` if the commit touches code under `_WIN64`/pointer-size
   conditionals; otherwise x64 alone is enough.
5. **Compiled arm**: an object comparison proves something only when the arm the
   commit touches is compiled in this configuration. Say, per commit, whether it is (the
   candidate object holds the new helper's symbol or the moved code; `dumpbin /symbols`,
   or a planted `#error` in the arm). An arm the configuration leaves out (for example
   `MAGICKCORE_MODULES_SUPPORT` or `MAGICKCORE_INSTALLED_SUPPORT` code in a `/static`
   build, `_MAGICKDLL_` code) is reported `NOT COMPILED`, which is not a pass; name the
   configuration that would compile it if you know one.

Write the comparison as a reusable script, `tools/win/msvc_obj_compare.ps1` (or `.cmd`),
taking the commit and the file list, and commit it with your first results; first prove it
on a commit that changes only a comment (expect `IDENTICAL`) and on one that changes a
literal (expect `DIFFERENT`).

## Questions for the Windows session (Mac asks; answer in a Results note)

- Which of these does the `/static` x64 configuration define in its
  `magick-baseconfig.h` (or the project's preprocessor definitions)?
  `MAGICKCORE_INSTALLED_SUPPORT`, `MAGICKCORE_WINGDI32_DELEGATE`,
  `MAGICKCORE_EXCLUDE_DEPRECATED`, `MAGICKCORE_CONFIGURE_PATH`,
  `MAGICKCORE_SHARE_PATH`, `_MAGICKDLL_`, `_DLL`, `_LIB`. The answer decides whether
  `configure-paths.c`'s registry arm (`MAGICKCORE_WINDOWS_SUPPORT &&
  !(MAGICKCORE_CONFIGURE_PATH || MAGICKCORE_SHARE_PATH)` under
  `MAGICKCORE_INSTALLED_SUPPORT`) and `deprecate.c`'s GDI functions are compiled in CI.

## Owner ruling, 2026-12-03 evening: code-generation differences are accepted

"don't be too strict now, better to reach 10" (recorded in AGENTS.md on campaign/M147).
A step whose MSVC objects differ only in code generation passes: a helper emitted out of
line and called instead of inlined, a different inlining decision for an existing callee,
register allocation or instruction scheduling, provided the step is a catalogue recipe
whose equivalence was checked by reading, the Mac checks passed and MSVC adds no warning.
A difference in what the code computes (a changed constant, a dropped or added call or
memory access, a changed branch condition) still fails it. **Windows lane: do not revert a
step for a code-generation-only DIFFERENT verdict.** Checker: please say in Notes which
kind of difference you saw (as you did).

On that ruling `0701302fd`, `22c26a2a3`, `9c280ebba` (and `938b36e87`, which the revert
chain took with them) are ACCEPTED and reapplied on this branch (reverts of the reverts
`ff9338a25`, `b29923292`, `42f685d40`, `1e828b3d9`).

## Queue (Mac appends)

| Commit | File(s) | Recipe | Windows-only code touched |
|---|---|---|---|
| `5fd4dc808` | `MagickCore/configure-paths.c` | E (x2) | `MAGICKCORE_WINDOWS_SUPPORT` (DLL and PerlMagick module paths), `MAGICKCORE_WINDOWS_SUPPORT \|\| __MINGW32__` (home fallback) |
| `0701302fd` | `MagickCore/deprecate.c` | P | `MAGICKCORE_WINGDI32_DELEGATE` (`CropImageToHBITMAP`: new `IsCropGeometryOutsideImage`) |
| `b519c69e8` | `MagickCore/deprecate.c` | E | `MAGICKCORE_WINGDI32_DELEGATE` (`CropImageToHBITMAP`: new `ClipCropGeometryToImage`) |
| `22c26a2a3` | `MagickCore/deprecate.c` | E | `MAGICKCORE_WINGDI32_DELEGATE` (`CropImageToHBITMAP`: new `CopyCropPixelsToBitmap`, a row loop; say if the objects differ) |
| `9c280ebba` | `MagickCore/deprecate.c` | E | `MAGICKCORE_WINGDI32_DELEGATE` (`ImageToHBITMAP`: new `CopyImagePixelsToBitmap`, a row loop; say if the objects differ) |
| `938b36e87` | `MagickCore/deprecate.c` | DT | `MAGICKCORE_WINGDI32_DELEGATE` (`IsCropGeometryOutsideImage`: ternary dropped; the recipe needs IDENTICAL objects) |
| `0a06d2ecd` | `MagickCore/deprecate.c` | P | `MAGICKCORE_WINGDI32_DELEGATE` (`CropImageToHBITMAP`: new `IsCropPageEmpty`) |
| `51d467238` | `MagickCore/module.c`, new `MagickCore/module-registry-path-private.h` | UB (arm form) | `MAGICKCORE_WINDOWS_SUPPORT` arm of `GetMagickModulePath` (inside `MAGICKCORE_MODULES_SUPPORT` and `MAGICKCORE_INSTALLED_SUPPORT`): moved verbatim into a fragment; `/static` does not define `MAGICKCORE_MODULES_SUPPORT` (studio.h: `_DLL && !_LIB`), so NOT COMPILED is expected there; UB's textual proof is the evidence; a dynamic build with installed support would compile it |
| `045603626` | `MagickCore/configure-paths.c`, new `MagickCore/configure-paths-registry-private.h` | UB (arm form) | `MAGICKCORE_WINDOWS_SUPPORT && !(MAGICKCORE_CONFIGURE_PATH \|\| MAGICKCORE_SHARE_PATH)` arm under `MAGICKCORE_INSTALLED_SUPPORT` in `GetConfigurePaths`, moved verbatim into a fragment: NOT COMPILED expected in `/static` (`MAGICKCORE_INSTALLED_SUPPORT` is `#undef`); a variant with it defined would compile it |
| `d52b2d65b` | `MagickCore/token-glob.c` | E (step 7, returning form) | on branch campaign/M148-d. `!MAGICKCORE_WINDOWS_SUPPORT \|\| __CYGWIN__` arm (the `'\\'` case of `GlobExpression_`'s switch): the loop moves whole and unedited into the new static `MatchGlobPattern` (owner ruling (3), 2026-12-04 afternoon); in the MSVC build the arm is absent, so the check is the rest of the moved loop; a helper kept out of line instead of inlined is code generation only (owner 2026-12-03 evening); the Mac object is IDENTICAL |
| `c10ed65e9` | `MagickCore/token-glob.c`, new `MagickCore/token-glob-loop-private.h` | OH (Form A, mid-file) | on branch campaign/M148-d. Moves `MatchGlobPattern` (with the same arm) verbatim into a header named where it stood; compare at `c10ed65e9` against `d52b2d65b` (IDENTICAL expected; the Mac pp and object are IDENTICAL) |
| `69d07963e` | new `MagickCore/log-event.c` (from `log.c`), new `MagickCore/log-info-private.h` | S (argument-count form) | on `main` (M148). `log-write-private.h`'s two `MAGICKCORE_WINDOWS_SUPPORT` arms, unedited, now compile in `log-event.c`'s unit instead of `log.c`'s. Compare `log.obj` at `69d07963e^` against `log.obj` + `log-event.obj` at `69d07963e` (functions matched by name; `GetLogInfo` loses `static`). New .c file: the project may need regenerating. |
| `d243987bf` | new `MagickCore/utility-expand.c` (from `utility.c`) | S (ratio-finding chain form) | on `main` (M148). `utility-expand-private.h`'s `getcwd_utf8` `#if !MAGICKCORE_WINDOWS_SUPPORT \|\| __CYGWIN__` / `#else` arm (`_wgetcwd`, `WideCharToMultiByte`), unedited, now compiles in `utility-expand.c`'s unit. Compare `utility.obj` at `d243987bf^` against `utility.obj` + `utility-expand.obj` at `d243987bf`. |
| `3f7a7d260` | new `MagickCore/module-filter.c` (from `module.c`), new `MagickCore/module-filter-private.h` | S (argument-count form, both arms) | on `main` (M148). `InvokeDynamicImageFilter`, both arms of `MAGICKCORE_MODULES_SUPPORT`; the `/static` CI build compiles the `#else` (static-filter) arm. `TagToFilterModuleName` and `FindImageFilterModule` lose `static` (loader arm only). Compare `module.obj` at `3f7a7d260^` against `module.obj` + `module-filter.obj` at `3f7a7d260`; say which arm compiled. |
| `2d4c9871f` | `MagickCore/configure-paths.c`, new `MagickCore/configure-paths-module-private.h` | UB (Windows-compiled arm form, PLAYBOOK `f08a4d9f9`) | on branch `campaign/M150`. The body of `GetConfigurePaths`'s `#if defined(MAGICKCORE_WINDOWS_SUPPORT)` module-path arm moves byte for byte into a fragment included in its place. **The form needs IDENTICAL with the arm shown compiled** (planted `#error` in the fragment); the nested `_MAGICKDLL_` block is expected NOT COMPILED in /static. |
| `c380b975c` | `MagickCore/configure-paths.c`, new `MagickCore/configure-paths-home-private.h` | UB (Windows-compiled arm form) | on branch `campaign/M150`. The body of the `#if defined(MAGICKCORE_WINDOWS_SUPPORT) \|\| defined(__MINGW32__)` LOCALAPPDATA/APPDATA/USERPROFILE fallback moves byte for byte into a fragment. Needs IDENTICAL with the arm shown compiled. |
| `036f5168d` | `MagickCore/delegate-private.h`, `coders/pdf.c`, `coders/video.c` | B (header form, coder callers) | on branch `campaign/M150` (merged from `campaign/M149-h`). `FormatSanitizedDelegateOption`'s two format parameters become `const SanitizedDelegateOptionFormats *formats`, in both the `MAGICKCORE_WINDOWS_SUPPORT` arm and the other; the four call sites in pdf.c and video.c pass file-scope structs. Compare pdf.obj and video.obj (and delegate.obj) at `036f5168d^` and `036f5168d`; code-generation-only differences pass. Owner ruling (9) 2026-12-05 needs only a green Windows CI run, so this check is extra evidence. |
| `802262b93` | `MagickCore/utility.c`, new `MagickCore/utility-windows-template-private.h` | UB (Windows-compiled arm form) | on branch `campaign/M150`. The body of `GetPathTemplate`'s `#if defined(MAGICKCORE_WINDOWS_SUPPORT)` arm (backslash-to-slash loop) moves byte for byte into a fragment. Needs IDENTICAL with the arm shown compiled. |
| `b25242a50..abbe87b84` | `MagickCore/token-glob.c` (via `token-glob-loop-private.h`) | EX, P, RC, RC, none (chain of 5: `3c77c8af5` `2f3cfd1d9` `f3661636e` `b4d453181` `abbe87b84`) | on branch `campaign/M150`. `MatchGlobPattern`'s switch, holding the `!MAGICKCORE_WINDOWS_SUPPORT \|\| __CYGWIN__` `'\\'` case, moves a second time into a step function `MatchGlobStep` reporting exits by a result code. Compare token-glob.obj at `b25242a50` (base) against `abbe87b84` (whole chain at once); code generation only expected. Say whether the Windows `#else` side of the arm is what MSVC compiles. |
| `6d330a30c..dd3b45f15` | `MagickCore/distribute-cache.c` (and its new headers `distribute-cache-receive-stubs-private.h`, `distribute-cache-registry*-private.h`, `distribute-cache-siphash-private.h`) | W, BF, E, N, O, LC, OH, EX, TC, UB arm form, DX (24 steps, M151) | on branch `campaign/M151` (pushed). The owner lifted the write-off on 2026-12-06; no oracle case reaches the file, so the MSVC object comparison is the proof for its Windows arms. Please compare `distribute-cache.obj` at `dd3b45f15` against `6d330a30c` (whole chain), and say which of these arms the `/static` x64 build compiles (planted `#error`) and whether `distribute-cache.c` is compiled at all there (DPC support, `MAGICKCORE_HAVE_WINSOCK2`): `04bd9d5c5` the `_MSC_VER` arms (`DWORD threadID;`, the `CreateThread` branch) moved verbatim into the new `ServeDPCConnections`; `fcd541ac7` `InitializeWinsock2` split, new `LockWinsock2Semaphore` (`MAGICKCORE_HAVE_WINSOCK2`); `7e7366534` the WINSOCK2 error tests moved from `dpc_receive` into `AdvanceDPCReceive`; `5c5add599` those tests moved into `ClassifyDPCReceiveError`; `5e1266504` `dpc_receive_deadline`'s WINSOCK2 arm replaced by a call of `AdvanceDPCReceive` (the two arms were the same 75-token sequence); `54bc86828` the `continue;` after the `CreateThread` failure in the `_MSC_VER` arm deleted (TC; IDENTICAL expected). If the whole-chain objects differ, a per-commit comparison of those six is welcome; DIFFERENT with code generation only passes (2026-12-03 ruling); anything else, say which function. |

## Mac follow-up (Mac appends)

- 2026-12-03 22:17: the steps reported DIFFERENT are reverted on this branch, as the
  lane's rule asks: `9c280ebba` (1e828b3d9), `22c26a2a3` (b29923292), `0701302fd`
  (ff9338a25), and `938b36e87` (42f685d40), which was IDENTICAL but edits the predicate
  `0701302fd` created. Kept: `5fd4dc808`, `b519c69e8`, `0a06d2ecd` (IDENTICAL),
  `51d467238` (UB, textual proof). The macro answer makes
  `045603626` (UB) possible.
- 2026-12-07 (Mac): **owner ruling, please read before any campaign A work.** The owner
  reassigned campaign A's 36 headers below 10.0 (`accelerate-kernels-*`, `colorspace-*`,
  `compare-similarity-*`, `composite-*`, `fx-execute-private.h`) to campaign B: "Sure, you
  can tell windows that you take over these? Go for it". Recorded in AGENTS.md (`ac42d19fd`,
  branch `campaign/M151`, PR #146). Please do not change those headers from now on; campaign
  A keeps its `.c` files. The MSVC check queued above for distribute-cache.c (M151) is still
  wanted.

## Results (Windows appends)

| Commit | x64 objects | x86 objects | New warnings | MSVC version | Notes |
|---|---|---|---|---|---|
| `5fd4dc808` | IDENTICAL (normalised; 2 `__LINE__` immediates) | not needed (no pointer-size code) | none (0 / 0) | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | All 3 hunks compiled (planted `#error` fired). Both new helpers are inlined into `GetConfigurePaths`: no separate symbol in the candidate object. |
| `0701302fd` | NOT COMPILED | not needed | none | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | CI config: `NOT COMPILED` (the `/static` `magick-baseconfig.h` defines `MAGICKCORE_EXCLUDE_DEPRECATED`, so deprecate.c compiles to an empty object). Variant with `-Config MAGICKCORE_EXCLUDE_DEPRECATED=off` (every hunk compiled): `DIFFERENT`: `IsCropGeometryOutsideImage` is inlined, but `CropImageToHBITMAP` is register-allocated differently (`push r14` becomes `push rbp`, `r8`/`r9` swap; 240 vs 242 instructions). |
| `b519c69e8` | NOT COMPILED | not needed | none | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | CI config: `NOT COMPILED` (the `/static` `magick-baseconfig.h` defines `MAGICKCORE_EXCLUDE_DEPRECATED`, so deprecate.c compiles to an empty object). Variant with `-Config MAGICKCORE_EXCLUDE_DEPRECATED=off` (every hunk compiled): `IDENTICAL` (3 `__LINE__` immediates; `ClipCropGeometryToImage` inlined). |
| `22c26a2a3` | NOT COMPILED | not needed | none | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | CI config: `NOT COMPILED` (the `/static` `magick-baseconfig.h` defines `MAGICKCORE_EXCLUDE_DEPRECATED`, so deprecate.c compiles to an empty object). Variant with `-Config MAGICKCORE_EXCLUDE_DEPRECATED=off` (every hunk compiled): `DIFFERENT`: `CopyCropPixelsToBitmap` is emitted as its own function and called; `CropImageToHBITMAP` drops from 242 to 190 instructions; `ScaleQuantumToChar`, out of line in the base, is now inlined into the helper. |
| `9c280ebba` | NOT COMPILED | not needed | none | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | CI config: `NOT COMPILED` (the `/static` `magick-baseconfig.h` defines `MAGICKCORE_EXCLUDE_DEPRECATED`, so deprecate.c compiles to an empty object). Variant with `-Config MAGICKCORE_EXCLUDE_DEPRECATED=off` (every hunk compiled): `DIFFERENT`: `CopyImagePixelsToBitmap` is emitted as its own function and called; `ImageToHBITMAP` drops from 199 to 88 instructions. |
| `938b36e87` | NOT COMPILED | not needed | none | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | CI config: `NOT COMPILED` (the `/static` `magick-baseconfig.h` defines `MAGICKCORE_EXCLUDE_DEPRECATED`, so deprecate.c compiles to an empty object). Variant with `-Config MAGICKCORE_EXCLUDE_DEPRECATED=off` (every hunk compiled): `IDENTICAL` (no normalisation needed), which is what Recipe DT asks for. |
| `0a06d2ecd` | NOT COMPILED | not needed | none | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | CI config: `NOT COMPILED` (the `/static` `magick-baseconfig.h` defines `MAGICKCORE_EXCLUDE_DEPRECATED`, so deprecate.c compiles to an empty object). Variant with `-Config MAGICKCORE_EXCLUDE_DEPRECATED=off` (every hunk compiled): `IDENTICAL` (3 `__LINE__` immediates; `IsCropPageEmpty` inlined). |
| `51d467238` | NOT COMPILED | not needed | none | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | Planted `#error` fires neither in `module-registry-path-private.h` nor at the `#include` in `module.c`: `MAGICKCORE_MODULES_SUPPORT` needs `_DLL && !_LIB`, and the project passes `/D _LIB`; `MAGICKCORE_INSTALLED_SUPPORT` is also `#undef`. The objects are IDENTICAL (6 `__LINE__` immediates), but that proves nothing for this arm. A dynamic build (`Configure /dynamic`, so no `_LIB`) with `MAGICKCORE_INSTALLED_SUPPORT` defined would compile it. |
| `045603626` | NOT COMPILED | not needed | none (0 / 0) | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | CI config: planted `#error` fires neither in `configure-paths-registry-private.h` nor at the `#include` in `configure-paths.c` (`MAGICKCORE_INSTALLED_SUPPORT` is `#undef`); objects IDENTICAL, which proves nothing for the arm. Variant `-Config MAGICKCORE_INSTALLED_SUPPORT=on`: both hunks compiled, objects `IDENTICAL` (1 `__LINE__` immediate), no new warning. |
| `d52b2d65b` | DIFFERENT, code generation only | not needed | none (0 / 0) | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | Against `8e2a18bb5`. All 3 hunks compiled (the `!MAGICKCORE_WINDOWS_SUPPORT` arm is absent, as expected). With the CI flags, `MatchGlobPattern` is emitted as its own function and called. `GlobExpression_` drops from 294 to 78 instructions, and the existing `CheckGlobSubimagePath` and `IsGlobPatternMatchingAll` are now out of line, where the base inlined them. `GlobStar` and `GlobBraceAlternatives` differ only in register allocation and stack-slot order. Extra evidence: `-ExtraFlags /Ob0` (no inlining), where every function except `GlobExpression_` is IDENTICAL and the one new function is `MatchGlobPattern`. So the differences are inlining decisions and register allocation, which the 2026-12-03 evening ruling accepts. |
| `c10ed65e9` | IDENTICAL | not needed | none (0 / 0) | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | Against `d52b2d65b`. Both hunks compiled: the planted `#error` fires in `token-glob-loop-private.h` and at its `#include` in `token-glob.c`. |
| `69d07963e` | DIFFERENT, code generation only | not needed | none (0 / 0) | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | `-Split`: `log.obj` at C^ against `log.obj` + `log-event.obj` at C, 30 functions matched by name. Windows arms compiled: planted `#error` fires at `log-write-private.h`:32 (`OutputDebugString`) and :39 (`NTReportEvent`), in `log-event.c`'s unit. `GetLogInfo` losing `static`: its code and all 8 callers are identical once its C++ decoration is dropped (the `extern "C"` MagickPrivate declaration changes its symbol name only). The one differing function is `FormatLogSpecifier`, which inlined `GetLogName` (`lea rdx,[log_name]`) and now calls it across units. With `-ExtraFlags /Ob0`, all 72 functions are IDENTICAL. Project: no regeneration needed for CI. Configure lists no MagickCore files (`Configs/MagickCore/Config.txt`) and scans the directory: the generated `CORE_MagickCore.vcxproj` holds exactly the tree's 291 `.c` files, and CI runs Configure on every build. The check compiles the new file directly with the project's flags. |
| `d243987bf` | DIFFERENT, code generation only | not needed | none (0 / 0) | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | `-Split` over `utility.c`, `utility-path.c` (which includes the changed `utility-directory-private.h`) and the new `utility-expand.c`. Windows arm compiled: planted `#error` fires at `utility-expand-private.h`:73 (`_wgetcwd`), and the POSIX arm (:67) is NOT COMPILED, as expected. Differences are inlining: utility-expand.c's copy of the static `IsPathDirectory` calls `GetPathAttributes` (now in another unit), where utility.c's copy inlined it through to `NTStatWide`. `ListFiles` now inlines `IsPathDirectory`. `ListArgumentFiles`, `ListWildcardFiles` and `CollectArgumentFiles` swap between inlined and out of line, and `ExpandFilenames` gets different registers. With `-ExtraFlags /Ob0`, all 89 functions are IDENTICAL. Project: no regeneration needed for CI. Configure lists no MagickCore files (`Configs/MagickCore/Config.txt`) and scans the directory: the generated `CORE_MagickCore.vcxproj` holds exactly the tree's 291 `.c` files, and CI runs Configure on every build. The check compiles the new file directly with the project's flags. |
| `3f7a7d260` | IDENTICAL | not needed | none (0 / 0) | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | `-Split`: `module.obj` at C^ against `module.obj` + `module-filter.obj` at C, IDENTICAL (6 `__LINE__` immediates). The `#else` (static-filter) arm of `MAGICKCORE_MODULES_SUPPORT` is the one compiled: `#error` fires at `module-filter.c`:259 and :282. The loader arm is NOT COMPILED (`module-filter.c`:77, `module-filter-private.h`, and module.c's loader-arm hunks). So `TagToFilterModuleName` and `FindImageFilterModule` losing `static` cannot be observed in `/static`: they live in the loader arm only. A dynamic build (no `_LIB`) would compile it. Project: no regeneration needed for CI. Configure lists no MagickCore files (`Configs/MagickCore/Config.txt`) and scans the directory: the generated `CORE_MagickCore.vcxproj` holds exactly the tree's 291 `.c` files, and CI runs Configure on every build. The check compiles the new file directly with the project's flags. |
| `2d4c9871f` | IDENTICAL | not needed | none (0 / 0) | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | Windows-compiled arm form. The objects are IDENTICAL (1 `__LINE__` immediate). The arm is compiled: planted `#error` fires in `configure-paths-module-private.h` at line 22 (the hunk's first line) and at line 45 (`NTGetModulePath("Magick.dll",...)`), and at the `#include` in `configure-paths.c`. The nested `_MAGICKDLL_` block (line 27) is NOT COMPILED in `/static`, as expected. |
| `c380b975c` | IDENTICAL | not needed | none (0 / 0) | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | Windows-compiled arm form. The objects are IDENTICAL (1 `__LINE__` immediate). The arm is compiled: planted `#error` fires in `configure-paths-home-private.h` at lines 22 and 23 (`LOCALAPPDATA`), and at the `#include` in `configure-paths.c`. |
| `036f5168d` | DIFFERENT, code generation only | not needed | none (0 / 0) | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | Compared at C^ against C: `coders/pdf.c`, `coders/video.c`, and all 15 MagickCore and 3 other coder files that include `delegate-private.h`. `delegate.c`, `delegate-invoke.c`, `magick.c`, the 12 `accelerate*.c`, `ps.c`, `svg.c` and `xps.c` are IDENTICAL. In `pdf.obj`, `WritePDFImage` has, besides `__LINE__` immediates, only the operand order of one commutative `add` swapped (`[rbp]` and `[rbp-10h]`). In `video.obj` the code is IDENTICAL; the file-scope `SanitizedDelegateOptionFormats` structs are emitted as `.rdata` (six string pointers), while the inlined `FormatSanitizedDelegateOption` loads the strings directly. The Windows arm of `FormatSanitizedDelegateOption` is compiled (`#error` at `delegate-private.h`:130) and the non-Windows arm is not (:143). The coders were compiled with `CORE_coders`'s flags, taken from `msbuild CORE_coders.vcxproj /t:ClCompile /p:SelectedFiles=coders\pdf.c`. |
| `802262b93` | IDENTICAL | not needed | none (0 / 0) | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | Windows-compiled arm form, against `79fee0e6b`. The objects are IDENTICAL (9 functions, no normalisation needed). The arm is compiled: planted `#error` fires in `utility-windows-template-private.h` at lines 22 and 30 (the backslash loop), and at the `#include` in `utility.c`. |
| `b25242a50..abbe87b84` | code generation only (DIFFERENT in `MatchGlobPattern` alone) | DIFFERENT (`MatchGlobPattern` alone; 23 -> 28 functions, the new step helpers emitted) | none (0 / 0) | MSVC 14.44.35207 (cl 19.44.35215), VS 2022 Build Tools 17.14, `/VS2022` instead of `/VS2026` | Whole chain at once, `token-glob.c` against `b25242a50`. 13 functions on each side. Only `MatchGlobPattern` differs (397 -> 255 instructions): `MatchGlobStep` and the other step helpers are inlined into it. It calls the same callees (`FindGlobBraceEnd`, `GlobBraceAlternatives`, `GlobCharacterClass`, `GlobExpressionTail`, `GlobStar`, `GetUTFCode`, `GetUTFOctets`, `tolower`). Only the inlining of the UTF decoders changes: `GetUTFOctets` is called out of line 4 times instead of 2, and there are 7 inlined `errno` reads instead of 13. That is code generation. **Arm:** MSVC compiles neither side of the `'\\'` case. `MAGICKCORE_WINDOWS_SUPPORT` is defined and `__CYGWIN__` is not, so `!defined(MAGICKCORE_WINDOWS_SUPPORT) \|\| defined(__CYGWIN__)` is false. The arm has no `#else`, so the backslash branch is simply absent. The planted `#error` at candidate `token-glob-loop-private.h:64` and at the base switch's case (line 54) does not fire; the 8 other code hunks are compiled. |

**Method (all rows above).** `tools/win/msvc_obj_compare.ps1`. These are file-level compiles of each changed MagickCore `.c`, at `C^` and at `C`, with the flags of the generated `CORE_MagickCore` project. The tree was set up by `Configure.Release.x64.exe /noWizard /VS2022 /x64 /static` (Configure 2026.09.21.1729) against the `windows-x64-static-openMP` dependencies (2026.09.26.1516), and the whole `CORE_MagickCore` library was built once, clean. Two flags are dropped: `/Z7`, which only adds debug info, and `/WX`, so that an object is produced even with warnings. The CI warning level is already `/W4`, so the CI-level check and the `/W4` check are the same compile. The project compiles MagickCore as C++ (`/TP /std:c++20`). Arms were checked with a planted `#error` per diff hunk. Before use, the script was tested on two local probe commits that were never pushed: a comment-only change came out IDENTICAL, and `NewLinkedList(0)` changed to `NewLinkedList(1)` came out DIFFERENT, with the hunk compiled.

**Answer to the macro question (`/static` x64, `magick-baseconfig.h` plus the project's `/D` flags).** Defined: `MAGICKCORE_WINGDI32_DELEGATE`, `MAGICKCORE_EXCLUDE_DEPRECATED` and `_LIB` (`/D _LIB /D _MAGICKLIB_`). `_DLL` is also defined, because the compiler sets it for `/MD`. Not defined: `MAGICKCORE_INSTALLED_SUPPORT` (explicit `#undef`), `MAGICKCORE_CONFIGURE_PATH` (absent), `MAGICKCORE_SHARE_PATH` (commented out), and `_MAGICKDLL_` (`method-attribute.h` defines it only when `!_LIB`). So `MAGICKCORE_MODULES_SUPPORT` is off; the `configure-paths.c` registry arm (under `MAGICKCORE_INSTALLED_SUPPORT`) and all of `deprecate.c` (under `!MAGICKCORE_EXCLUDE_DEPRECATED`) are not compiled in CI; the GDI functions only compile once deprecated code is included.
