<#
.SYNOPSIS
  MSVC object comparison of a commit against its parent (campaign B's Windows-only
  steps; contract in docs/refactoring/WINDOWS-MSVC-CHECK.md).

.DESCRIPTION
  For each changed MagickCore .c file (and each MagickCore .c that includes a changed
  header) the script compiles the file at the base (C^ unless -Base is given) and at the
  candidate C with the flags the generated CORE_MagickCore project uses, then reports:

  - warnings: the compile runs at the solution's level (/W4, which is also the CI level;
    CI adds /WX, which the script drops so that an object is produced either way) and
    lists every warning the candidate adds over the base (line numbers ignored);
  - objects: byte comparison (COFF timestamp zeroed), then `dumpbin /disasm
    /relocations`, normalised: addresses and code bytes dropped, functions (COMDATs)
    matched by name and sorted, relocation symbol indexes and section numbers dropped,
    $SG/$LN label numbers and the length/hash part of string-pool names (??_C@...) masked
    (the readable content prefix is kept, so a changed literal still shows), and an
    immediate is accepted as a __LINE__ shift when the base and candidate source lines
    it names carry the same text (or are mapped onto each other by the diff) and a
    __LINE__ user (GetMagickModule, Throw*Exception, ...) sits on that line or up to
    three lines above;
  - verdict: IDENTICAL (bytes, or normalised disassembly and relocations), MODULO-
    IDENTICAL (every function present on both sides is identical, the function sets
    differ: a helper emitted separately or folded away), or DIFFERENT (the differing
    functions, with an excerpt);
  - compiled arm: for every diff hunk an `#error` is planted at the hunk's first code
    line (the candidate's side, or the base's for a deletion) and the affected .c files
    are compiled; the hunk is "compiled" when the planted error fires, otherwise
    "NOT COMPILED" (or "comment-only" when the hunk has no code line).

  The objects for comparison are compiled without /Z7 (debug info does not change the
  code MSVC generates and only adds line tables); warnings come from the same compile.

  Setup, once: a build root holding the Windows CI layout (Configure, Artifacts,
  ProjectFiles, ImageMagick), where ImageMagick is a git worktree of this repository,
  `Configure.Release.x64.exe /noWizard /VS2022 /x64 /static` has been run, and the
  CORE_MagickCore project has been built with a detailed log in <root>\core_build.log
  (the script takes the compiler flags from that log). The ImageMagick worktree must be
  clean: the script checks out base and candidate there (detached) and restores the
  starting commit at the end.

.PARAMETER Commit
  The candidate commit C.
.PARAMETER Files
  Repository-relative files to check (default: the .c/.h files C changes).
.PARAMETER Base
  The base commit (default C^).
.PARAMETER Config
  Optional variant of magick-baseconfig.h for the duration of the run, as NAME=on,
  NAME=off or NAME=value (for example MAGICKCORE_EXCLUDE_DEPRECATED=off to compile an
  arm the CI configuration leaves out). The file is restored afterwards.
.PARAMETER ExtraFlags
  Optional compiler flags appended after the solution's (for example /Ob0 to separate inlining
  decisions from what the code computes). Reported as a variant.
.PARAMETER Split
  Recipe S (a split into a new .c file): compare all sources as one unit, the objects at
  the base against the objects at the candidate, functions matched by name across them.
.PARAMETER ArmProbe
  path:line at the candidate where an #error is planted (an arm in a file the commit does
  not change, for example a header the split moves into a new unit); reported compiled or
  NOT COMPILED like the per-hunk check.
.PARAMETER BuildRoot
  The build root (default $env:IM_MSVC_ROOT, else F:\Code\refactoring_cases\im-msvc).

.EXAMPLE
  powershell -NoProfile -File tools\win\msvc_obj_compare.ps1 -Commit 5fd4dc808
.EXAMPLE
  powershell -NoProfile -File tools\win\msvc_obj_compare.ps1 -Commit 0701302fd -Config MAGICKCORE_EXCLUDE_DEPRECATED=off
#>
[CmdletBinding()]
param(
  [Parameter(Mandatory = $true, Position = 0)][string]$Commit,
  [Parameter(Position = 1)][string[]]$Files,
  [string]$Base,
  [string[]]$Config = @(),
  [string]$BuildRoot = $env:IM_MSVC_ROOT,
  [string]$OutDir,
  [string]$VcVars = 'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat',
  [switch]$NoArmCheck,
  [string[]]$ExtraFlags = @(),
  [switch]$Split,
  [string[]]$ArmProbe = @()
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version 2
# powershell -File passes a list as one comma-separated string: accept both forms
$Files = @($Files | ForEach-Object { $_ -split ',' } | Where-Object { $_ })
$Config = @($Config | ForEach-Object { $_ -split ',' } | Where-Object { $_ })
$ExtraFlags = @($ExtraFlags | ForEach-Object { $_ -split ',' } | Where-Object { $_ })
$ArmProbe = @($ArmProbe | ForEach-Object { $_ -split ',' } | Where-Object { $_ })
if (-not $BuildRoot) { $BuildRoot = 'F:\Code\refactoring_cases\im-msvc' }
$Repo = Join-Path $BuildRoot 'ImageMagick'
$PlantTag = 'PLANTED_ARM_CHECK_7f3c'
$LineUsers = 'GetMagickModule|__LINE__|Throw\w*(Exception|Warning)|LogMagickEvent|CheckMagickCoreCompatibility'

# ---------------------------------------------------------------- process helpers

function Invoke-Tool([string]$Exe, [string]$ArgLine, [string]$WorkDir = $Repo) {
  $psi = New-Object System.Diagnostics.ProcessStartInfo $Exe, $ArgLine
  $psi.UseShellExecute = $false
  $psi.RedirectStandardOutput = $true
  $psi.RedirectStandardError = $true
  $psi.CreateNoWindow = $true
  $psi.WorkingDirectory = $WorkDir
  $p = [System.Diagnostics.Process]::Start($psi)
  $so = $p.StandardOutput.ReadToEndAsync()
  $se = $p.StandardError.ReadToEndAsync()
  $p.WaitForExit()
  $text = $so.Result + $se.Result
  [pscustomobject]@{ Exit = $p.ExitCode; Lines = @($text -split "`r?`n" | Where-Object { $_ -ne '' }) }
}

function Import-VcEnvironment {
  if ($env:VCToolsVersion) { return }
  $tmp = Join-Path $env:TEMP ("vcenv_{0}.cmd" -f $PID)
  Set-Content -Path $tmp -Encoding ASCII -Value "@call `"$VcVars`" >nul 2>&1`r`n@set"
  $lines = & cmd.exe /c $tmp
  Remove-Item $tmp
  foreach ($l in $lines) {
    if ($l -match '^([^=]+)=(.*)$') { Set-Item -Path ("env:" + $Matches[1]) -Value $Matches[2] }
  }
  if (-not $env:VCToolsVersion) { throw "vcvars did not set up MSVC ($VcVars)" }
}

function Invoke-Git([string]$ArgLine) {
  $r = Invoke-Tool $script:GitExe $ArgLine
  if ($r.Exit -ne 0) { throw "git $ArgLine failed: $($r.Lines -join "`n")" }
  return $r.Lines
}

function Get-GitText([string]$Rev, [string]$Path) {
  # raw read (Invoke-Tool drops empty lines, which would shift line numbers)
  $psi = New-Object System.Diagnostics.ProcessStartInfo $script:GitExe, "show ${Rev}:$Path"
  $psi.UseShellExecute = $false; $psi.RedirectStandardOutput = $true; $psi.RedirectStandardError = $true; $psi.CreateNoWindow = $true
  $psi.WorkingDirectory = $Repo
  $p = [System.Diagnostics.Process]::Start($psi)
  $e = $p.StandardError.ReadToEndAsync(); $t = $p.StandardOutput.ReadToEnd(); $p.WaitForExit(); [void]$e.Result
  if ($p.ExitCode -ne 0) { return $null }
  return , ($t -split "`r?`n")
}

# ---------------------------------------------------------------- flags

# project per source directory, and the detailed msbuild log its flags come from
# (coders: msbuild CORE_coders.vcxproj /t:ClCompile /p:SelectedFiles=<one coder>)
$Projects = [ordered]@{ 'MagickCore/' = 'core_build.log'; 'coders/' = 'coders_build.log' }

function Get-SolutionFlags([string]$LogName) {
  $log = Join-Path $BuildRoot $LogName
  if (-not (Test-Path $log)) { throw "no ${log}: build CORE_MagickCore with a detailed file log first" }
  $hit = Select-String -Path $log -Pattern 'CL\.exe /c ' | Select-Object -First 1
  if (-not $hit) { throw "no CL.exe command line in $log" }
  $cmd = $hit.Line.Substring($hit.Line.IndexOf('CL.exe /c ') + 7)
  $flags = New-Object System.Collections.Generic.List[string]
  $dropped = New-Object System.Collections.Generic.List[string]
  foreach ($m in [regex]::Matches($cmd, '"[^"]*"|\S+')) {
    $t = $m.Value
    if ($t -match '^"' -and $t -match '\.(c|cpp)"$') { break }
    if ($t -match '^/(MP\d*|Fo|Fd|WX$|Z7$|Zi$|errorReport)') { $dropped.Add($t); continue }
    $flags.Add($t)
  }
  [pscustomobject]@{ Flags = $flags; Dropped = $dropped }
}

# ---------------------------------------------------------------- dumps

function ConvertTo-NormalSymbols([string]$s) {
  # C++ decoration dropped: a function that loses `static` and gains an extern "C"
  # declaration (MagickPrivate) keeps its code but changes its decorated name
  $s = $s -replace '(?<![?\w])\?([A-Za-z_]\w*)@@[0-9A-Za-z_@$?]+', '$1'
  $s = $s -replace '\?\?_C@_[01](?:[0-9]|[A-P]+@)[A-P]+@', '??_C@_'
  $s = $s -replace '\$SG\d+', '$SG' -replace '\$LN\d+', '$LN'
  return $s
}

function Read-Dump([string]$Obj) {
  $r = Invoke-Tool $script:DumpbinExe "/nologo /disasm /relocations `"$Obj`""
  $funcs = [ordered]@{}
  $relocs = New-Object System.Collections.Generic.List[string]
  $cur = $null; $mode = 'none'; $block = $null
  foreach ($l in $r.Lines) {
    if ($l -match '^Dump of file|^File Type:') { continue }
    if ($l -match '^\s*Summary\s*$') { break }
    if ($l -match '^RELOCATIONS #') {
      if ($block) { $relocs.Add(($block -join "`n")) }
      $block = New-Object System.Collections.Generic.List[string]; $mode = 'reloc'; continue
    }
    if ($mode -eq 'disasm' -and $l -match '^\$LN\d+:\s*$') { $funcs[$cur].Add('$LN:'); continue }
    if ($l -match '^(\S.*):\s*$') {
      $name = ConvertTo-NormalSymbols ($Matches[1] -replace ' \(.*\)$', ''); $k = $name; $n = 2
      while ($funcs.Contains($k)) { $k = "$name#$n"; $n++ }
      $cur = $k; $funcs[$cur] = New-Object System.Collections.Generic.List[string]; $mode = 'disasm'; continue
    }
    if ($mode -eq 'disasm') {
      if ($l -match '^\s+[0-9A-F]{8,16}:\s(?:[0-9A-F]{2} )+\s*(\S.*)$') {
        $funcs[$cur].Add((ConvertTo-NormalSymbols (($Matches[1].Trim()) -replace '\s+', ' ')))
      }
    } elseif ($mode -eq 'reloc') {
      $t = $l.Trim() -split '\s+'
      if ($t.Count -ge 5 -and $t[0] -match '^[0-9A-F]{8}$') {
        $block.Add(("{0} {1} {2} {3}" -f $t[0], $t[1], $t[2], (ConvertTo-NormalSymbols ($t[4..($t.Count - 1)] -join ' '))))
      }
    }
  }
  if ($block) { $relocs.Add(($block -join "`n")) }
  [pscustomobject]@{ Funcs = $funcs; Relocs = @($relocs | Sort-Object) }
}

function Merge-Dumps([string[]]$Objs) {
  # one function table over several objects (a split): an identical COMDAT emitted by
  # more than one unit counts once; a same-named function with another body is kept as #n
  if ($Objs.Count -eq 1) { return (Read-Dump $Objs[0]) }
  $funcs = [ordered]@{}; $relocs = @()
  foreach ($o in $Objs) {
    $d = Read-Dump $o
    foreach ($k in $d.Funcs.Keys) {
      $name = $k -replace '#\d+$', ''; $key = $name; $n = 2; $dup = $false
      while ($funcs.Contains($key)) {
        if ((($funcs[$key]) -join "`n") -ceq (($d.Funcs[$k]) -join "`n")) { $dup = $true; break }
        $key = "$name#$n"; $n++
      }
      if (-not $dup) { $funcs[$key] = $d.Funcs[$k] }
    }
    $relocs += $d.Relocs
  }
  [pscustomobject]@{ Funcs = $funcs; Relocs = @($relocs | Sort-Object) }
}

function Test-ObjBytes([string]$A, [string]$B) {
  $x = [IO.File]::ReadAllBytes($A); $y = [IO.File]::ReadAllBytes($B)
  if ($x.Length -ne $y.Length) { return $false }
  for ($i = 4; $i -lt 8; $i++) { $x[$i] = 0; $y[$i] = 0 }
  for ($i = 0; $i -lt $x.Length; $i++) { if ($x[$i] -ne $y[$i]) { return $false } }
  return $true
}

# ---------------------------------------------------------------- __LINE__ normalisation

function Get-LineMap([string]$Path) {
  # base line -> candidate line for lines outside the diff's hunks
  $hunks = @()
  foreach ($l in (Invoke-Git "diff -U0 $BaseRev $CandRev -- `"$Path`"")) {
    if ($l -match '^@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@') {
      $a = [int]$Matches[1]; $b = 1; if ($Matches[2]) { $b = [int]$Matches[2] }
      $c = [int]$Matches[3]; $d = 1; if ($Matches[4]) { $d = [int]$Matches[4] }
      $hunks += , @($a, $b, $c, $d)
    }
  }
  return , $hunks
}

function Get-MappedLine($Hunks, [int]$L) {
  $shift = 0
  foreach ($h in $Hunks) {
    $a = $h[0]; $b = $h[1]; $d = $h[3]
    $start = $a; if ($b -eq 0) { $start = $a + 1 }
    if ($b -gt 0 -and $L -ge $a -and $L -lt $a + $b) { return -1 }
    if ($L -ge $start) { $shift += $d - $b }
  }
  return $L + $shift
}

function Test-LineUser($Text, [int]$L) {
  if (-not $Text) { return $false }
  for ($i = [Math]::Max(1, $L - 3); $i -le $L; $i++) {
    if ($i -le $Text.Count -and $Text[$i - 1] -match $LineUsers) { return $true }
  }
  return $false
}

function Test-LineShift([int]$Vb, [int]$Vc) {
  foreach ($f in $script:LineFiles) {
    if ($f.Map -and (Get-MappedLine $f.Map $Vb) -eq $Vc -and (Test-LineUser $f.BaseText $Vb)) { return $true }
  }
  foreach ($fb in $script:LineFiles) {
    if (-not $fb.BaseText -or $Vb -gt $fb.BaseText.Count -or -not (Test-LineUser $fb.BaseText $Vb)) { continue }
    foreach ($fc in $script:LineFiles) {
      if (-not $fc.CandText -or $Vc -gt $fc.CandText.Count -or -not (Test-LineUser $fc.CandText $Vc)) { continue }
      if ($fb.BaseText[$Vb - 1].Trim() -eq $fc.CandText[$Vc - 1].Trim()) { return $true }
    }
  }
  return $false
}

function ConvertFrom-Imm([string]$s) {
  if ($s -match '^([0-9][0-9A-F]*)h$') { return [Convert]::ToInt64($Matches[1], 16) }
  return [int64]$s
}

$NumRx = '\b(?:[0-9][0-9A-F]*h|[0-9]{1,8})\b'

function Compare-Instr([string]$A, [string]$B) {
  # returns -1 when the instructions differ, else the number of __LINE__ immediates accepted
  if ($A -ceq $B) { return 0 }
  if (([regex]::Replace($A, $NumRx, '#')) -cne ([regex]::Replace($B, $NumRx, '#'))) { return -1 }
  $na = [regex]::Matches($A, $NumRx); $nb = [regex]::Matches($B, $NumRx)
  $count = 0
  for ($i = 0; $i -lt $na.Count; $i++) {
    if ($na[$i].Value -ceq $nb[$i].Value) { continue }
    $vb = ConvertFrom-Imm $na[$i].Value; $vc = ConvertFrom-Imm $nb[$i].Value
    if ($vb -lt 1 -or $vc -lt 1 -or $vb -gt 200000 -or $vc -gt 200000) { return -1 }
    if (-not (Test-LineShift ([int]$vb) ([int]$vc))) { return -1 }
    $count++
  }
  return $count
}

function Compare-Function($A, $B) {
  if ($A.Count -ne $B.Count) { return -1 }
  $total = 0
  for ($i = 0; $i -lt $A.Count; $i++) {
    $r = Compare-Instr $A[$i] $B[$i]
    if ($r -lt 0) { return -1 }
    $total += $r
  }
  return $total
}

function Get-DiffExcerpt([string]$Name, $A, $B, [int]$Max = 24) {
  $da = Join-Path $script:Work 'fa.txt'; $db = Join-Path $script:Work 'fb.txt'
  [IO.File]::WriteAllLines($da, [string[]]$A); [IO.File]::WriteAllLines($db, [string[]]$B)
  $r = Invoke-Tool $script:GitExe "diff --no-index --no-color -U1 `"$da`" `"$db`""
  return @($r.Lines | Where-Object { $_ -notmatch '^(diff --git|index |--- |\+\+\+ )' } | Select-Object -First $Max)
}

# ---------------------------------------------------------------- compile

function Invoke-Compile([string]$Src, [string]$Obj) {
  $rel = $Src.Substring($Repo.Length + 1).Replace('\', '/')
  $rsp = $null
  foreach ($k in $script:Rsps.Keys) { if ($rel.StartsWith($k)) { $rsp = $script:Rsps[$k] } }
  if (-not $rsp) { throw "no project flags for $rel" }
  $r = Invoke-Tool $script:ClExe "@$rsp /c `"/Fo$Obj`" `"$Src`""
  [pscustomobject]@{ Ok = ($r.Exit -eq 0); Lines = $r.Lines }
}

function Get-Warnings($Lines) {
  @($Lines | Where-Object { $_ -match ': warning C\d+' } |
    ForEach-Object { ($_ -replace '^(.*?)\(\d+(?:,\d+)?\)\s*:', '$1:').Trim() })
}

function Get-AddedWarnings($BaseW, $CandW) {
  $left = New-Object System.Collections.Generic.List[string]
  foreach ($w in $BaseW) { $left.Add($w) }
  $added = @()
  foreach ($w in $CandW) { if (-not $left.Remove($w)) { $added += $w } }
  return , $added
}

function Get-IncludingSources([string]$Header, [string]$Rev) {
  $leaf = [IO.Path]::GetFileName($Header)
  $rx = '#[[:space:]]*include[[:space:]]*["<](MagickCore/)?' + [regex]::Escape($leaf).Replace('\-', '-') + '[">]'
  $r = Invoke-Tool $script:GitExe ("grep -l -E `"" + $rx.Replace('"', '\"') + "`" $Rev -- " + (($Projects.Keys | ForEach-Object { "$($_)*.c" }) -join ' '))
  @($r.Lines | ForEach-Object { $_ -replace "^${Rev}:", '' })
}

function Set-Checkout([string]$Rev) { Invoke-Git "checkout --quiet --detach $Rev" | Out-Null }

# ---------------------------------------------------------------- arm check

function Get-PlantPoints([string]$Path) {
  $points = @()
  foreach ($h in (Get-LineMap $Path)) {
    $a = $h[0]; $b = $h[1]; $c = $h[2]; $d = $h[3]
    if ($d -gt 0) { $side = 'cand'; $from = $c; $count = $d } else { $side = 'base'; $from = $a; $count = $b }
    $points += , [pscustomobject]@{ Path = $Path; Side = $side; From = $from; Count = $count; Hunk = "-$a,$b +$c,$d" }
  }
  return , $points
}

function Test-Arm($Point, $Sources) {
  $rev = $CandRev; if ($Point.Side -eq 'base') { $rev = $BaseRev }
  Set-Checkout $rev
  $file = Join-Path $Repo $Point.Path
  $text = [IO.File]::ReadAllLines($file)
  $at = -1; $inComment = $false
  for ($i = 1; $i -lt $Point.From; $i++) {
    $s = $text[$i - 1]
    if ($s -match '/\*' -and $s -notmatch '\*/') { $inComment = $true } elseif ($s -match '\*/') { $inComment = $false }
  }
  for ($i = $Point.From; $i -lt $Point.From + $Point.Count -and $i -le $text.Count; $i++) {
    $s = $text[$i - 1].Trim()
    $opens = ($s -match '/\*' -and $s -notmatch '\*/')
    $closes = ($s -match '\*/')
    $prev = ''; if ($i -gt 1) { $prev = $text[$i - 2] }
    if (-not $inComment -and $s -ne '' -and ($s -notmatch '^(/\*|\*|//|#)' -or $s -match '^#\s*include\b') -and $prev -notmatch '\\\s*$') { $at = $i; break }
    if ($opens) { $inComment = $true } elseif ($closes) { $inComment = $false }
  }
  if ($Point.PSObject.Properties['Force'] -and $Point.Force) { $at = $Point.From }
  if ($at -lt 0) { return 'comment-only' }
  $orig = [IO.File]::ReadAllBytes($file)
  try {
    $new = New-Object System.Collections.Generic.List[string]
    if ($at -gt 1) { $new.AddRange([string[]]$text[0..($at - 2)]) }
    $new.Add("#error $PlantTag")
    $new.AddRange([string[]]$text[($at - 1)..($text.Count - 1)])
    [IO.File]::WriteAllLines($file, [string[]]$new)
    foreach ($src in $Sources) {
      $c = Invoke-Compile (Join-Path $Repo $src) (Join-Path $script:Work 'plant.obj')
      if (@($c.Lines | Where-Object { $_ -match $PlantTag }).Count -gt 0) { return "compiled (line $at)" }
    }
    return "NOT COMPILED (line $at)"
  } finally {
    [IO.File]::WriteAllBytes($file, $orig)
  }
}

# ---------------------------------------------------------------- main

$script:GitExe = (Get-Command git.exe).Source
Import-VcEnvironment
$script:ClExe = (Get-Command cl.exe).Source
$script:DumpbinExe = (Get-Command dumpbin.exe).Source
$clVersion = ((Invoke-Tool $script:ClExe '' $BuildRoot).Lines | Where-Object { $_ -match 'Version' } | Select-Object -First 1)

$CandRev = @(Invoke-Git "rev-parse --verify $Commit^{commit}")[0]
if ($Base) { $BaseRev = @(Invoke-Git "rev-parse --verify $Base^{commit}")[0] } else { $BaseRev = @(Invoke-Git "rev-parse --verify $CandRev^")[0] }
$short = $CandRev.Substring(0, 9)
if (-not $OutDir) { $OutDir = Join-Path $BuildRoot ("compare\" + $short) }
if ($Config.Count -gt 0 -or $ExtraFlags.Count -gt 0) { $OutDir += '-variant' }
New-Item -ItemType Directory -Force $OutDir | Out-Null
$script:Work = $OutDir

if ((Invoke-Tool $script:GitExe 'status --porcelain --untracked-files=no').Lines.Count -gt 0) { throw "$Repo has local changes" }
$startHead = @(Invoke-Git 'rev-parse HEAD')[0]

if (-not $Files -or $Files.Count -eq 0) {
  $Files = @(Invoke-Git "diff --name-only $BaseRev $CandRev" | Where-Object { $_ -match '\.(c|h)$' })
}
$inProject = { param($f) foreach ($k in $Projects.Keys) { if ($f.StartsWith($k)) { return $true } }; return $false }
$skipped = @($Files | Where-Object { -not (& $inProject $_) })
$Files = @($Files | Where-Object { & $inProject $_ })

$sources = New-Object System.Collections.Generic.List[string]
foreach ($f in $Files) {
  if ($f -match '\.c$') { if (-not $sources.Contains($f)) { $sources.Add($f) } }
  else {
    foreach ($rev in @($BaseRev, $CandRev)) {
      foreach ($s in (Get-IncludingSources $f $rev)) { if (-not $sources.Contains($s)) { $sources.Add($s) } }
    }
  }
}

$script:Rsps = [ordered]@{}; $flagText = @()
foreach ($k in $Projects.Keys) {
  if (-not (@($sources) | Where-Object { $_.StartsWith($k) })) { continue }
  $flags = Get-SolutionFlags $Projects[$k]
  $rsp = Join-Path $OutDir ("flags." + $k.TrimEnd('/') + ".rsp")
  [IO.File]::WriteAllText($rsp, ((@($flags.Flags) + @($ExtraFlags)) -join ' '))
  $script:Rsps[$k] = $rsp
  $flagText += "flags ($k): $($flags.Flags -join ' ')"
}

$script:LineFiles = @()
foreach ($f in (@($Files) + @($sources) | Select-Object -Unique)) {
  $script:LineFiles += [pscustomobject]@{
    Path = $f; Map = (Get-LineMap $f); BaseText = (Get-GitText $BaseRev $f); CandText = (Get-GitText $CandRev $f)
  }
}

$baseCfg = Join-Path $Repo 'MagickCore\magick-baseconfig.h'
$cfgOrig = [IO.File]::ReadAllBytes($baseCfg)
$report = New-Object System.Collections.Generic.List[string]
$report.Add("MSVC object comparison  candidate $CandRev  base $BaseRev")
$report.Add("compiler: $clVersion  (VCToolsVersion $env:VCToolsVersion)")
foreach ($t in $flagText) { $report.Add($t) }
$report.Add("dropped from the solution's command line: $($flags.Dropped -join ' ')  (CI compiles with /W4 /WX)")
if ($ExtraFlags.Count -gt 0) { $report.Add("VARIANT extra flags: $($ExtraFlags -join ' ')  (not the CI flags)") }
if ($Config.Count -gt 0) { $report.Add("VARIANT magick-baseconfig.h: $($Config -join ', ')  (not the CI configuration)") }
if ($skipped.Count -gt 0) { $report.Add("not checked (outside MagickCore): $($skipped -join ', ')") }
$verdicts = @(); $armResults = @()
try {
  if ($Config.Count -gt 0) {
    $text = [IO.File]::ReadAllText($baseCfg)
    foreach ($c in $Config) {
      $name, $val = $c -split '=', 2
      $rx = "(?m)^[ \t]*(?://[ \t]*)?#[ \t]*(?:define|undef)[ \t]+$name\b.*$"
      if (-not [regex]::IsMatch($text, $rx)) { throw "magick-baseconfig.h has no line for $name" }
      if ($val -eq 'off') { $line = "#undef $name" } elseif ($val -eq 'on') { $line = "#define $name" } else { $line = "#define $name $val" }
      $text = [regex]::Replace($text, $rx, $line)
    }
    [IO.File]::WriteAllText($baseCfg, $text, (New-Object System.Text.UTF8Encoding $false))
  }

  $res = @{}
  foreach ($side in @('base', 'cand')) {
    $rev = $BaseRev; if ($side -eq 'cand') { $rev = $CandRev }
    Set-Checkout $rev
    foreach ($s in $sources) {
      $leaf = [IO.Path]::GetFileNameWithoutExtension($s)
      $obj = Join-Path $OutDir "$leaf.$side.obj"
      if (-not (Test-Path (Join-Path $Repo $s))) { $res["$s|$side"] = $null; continue }
      $c = Invoke-Compile (Join-Path $Repo $s) $obj
      [IO.File]::WriteAllLines((Join-Path $OutDir "$leaf.$side.cl.txt"), [string[]]$c.Lines)
      if (-not $c.Ok) { throw "compile failed at $side for ${s}:`n$($c.Lines -join "`n")" }
      $res["$s|$side"] = [pscustomobject]@{ Obj = $obj; Warn = @(Get-Warnings $c.Lines) }
    }
  }

  $units = @()
  if ($Split) {
    $units += [pscustomobject]@{ Name = ($sources -join ' + '); Leaf = 'split'
      Base = @($sources | ForEach-Object { $res["$_|base"] } | Where-Object { $_ })
      Cand = @($sources | ForEach-Object { $res["$_|cand"] } | Where-Object { $_ }) }
  } else {
    foreach ($s in $sources) {
      $units += [pscustomobject]@{ Name = $s; Leaf = [IO.Path]::GetFileNameWithoutExtension($s)
        Base = @($res["$s|base"] | Where-Object { $_ }); Cand = @($res["$s|cand"] | Where-Object { $_ }) }
    }
  }

  foreach ($u in $units) {
    $report.Add(''); $report.Add("== $($u.Name)")
    if ($u.Base.Count -eq 0 -or $u.Cand.Count -eq 0) { $report.Add('file missing on one side; no comparison (a split needs -Split)'); $verdicts += 'DIFFERENT'; continue }
    $bw = @($u.Base | ForEach-Object { $_.Warn }); $cw = @($u.Cand | ForEach-Object { $_.Warn })
    $added = Get-AddedWarnings $bw $cw
    $report.Add("warnings (/W4 = CI level): base $($bw.Count), candidate $($cw.Count), added $($added.Count)")
    foreach ($w in $added) { $report.Add("  + $w") }

    if ($u.Base.Count -eq 1 -and $u.Cand.Count -eq 1 -and (Test-ObjBytes $u.Base[0].Obj $u.Cand[0].Obj)) {
      $report.Add('objects: byte-identical (COFF timestamp aside)'); $report.Add('VERDICT: IDENTICAL'); $verdicts += 'IDENTICAL'; continue
    }
    $db = Merge-Dumps @($u.Base | ForEach-Object { $_.Obj }); $dc = Merge-Dumps @($u.Cand | ForEach-Object { $_.Obj })
    if ($Split) { $report.Add("split: base objects $($u.Base.Count), candidate objects $($u.Cand.Count); functions matched by name across objects, identical COMDAT copies counted once") }
    $leaf = $u.Leaf
    foreach ($pair in @(@('base', $db), @('cand', $dc))) {
      $lines = foreach ($k in ($pair[1].Funcs.Keys | Sort-Object)) { "${k}:"; $pair[1].Funcs[$k] }
      [IO.File]::WriteAllLines((Join-Path $OutDir "$leaf.$($pair[0]).dis.txt"), [string[]](@($lines) + @('RELOCATIONS') + @($pair[1].Relocs)))
    }
    $onlyB = @($db.Funcs.Keys | Where-Object { -not $dc.Funcs.Contains($_) })
    $onlyC = @($dc.Funcs.Keys | Where-Object { -not $db.Funcs.Contains($_) })
    $differ = @(); $lineImm = 0
    foreach ($k in $db.Funcs.Keys) {
      if (-not $dc.Funcs.Contains($k)) { continue }
      $r = Compare-Function $db.Funcs[$k] $dc.Funcs[$k]
      if ($r -lt 0) { $differ += $k } else { $lineImm += $r }
    }
    $relocSame = (($db.Relocs -join "`n`n") -ceq ($dc.Relocs -join "`n`n"))
    if ($Split -and -not $relocSame -and $differ.Count -eq 0 -and $onlyB.Count -eq 0 -and $onlyC.Count -eq 0) {
      # objects split in two carry their own .pdata/.xdata/data sections; the code matched
      $relocSame = $true; $report.Add('relocation tables regrouped by the split (not compared)')
    }
    $report.Add("functions: base $($db.Funcs.Count), candidate $($dc.Funcs.Count); __LINE__ immediates normalised: $lineImm")
    if ($onlyB.Count) { $report.Add("  only in base: $($onlyB -join ', ')") }
    if ($onlyC.Count) { $report.Add("  only in candidate: $($onlyC -join ', ')") }
    if ($differ.Count -eq 0 -and $onlyB.Count -eq 0 -and $onlyC.Count -eq 0 -and $relocSame) {
      $v = 'IDENTICAL'; $report.Add('objects: normalised disassembly and relocations identical')
    } elseif ($differ.Count -eq 0 -and $onlyB.Count -eq 0 -and $onlyC.Count -eq 0) {
      # relocation tables differ while every function's code is the same; relocation
      # offsets of a function follow its code, so a __LINE__ immediate cannot explain it
      $v = 'DIFFERENT'; $report.Add('objects: code identical, relocation tables differ (see *.dis.txt)')
    } elseif ($differ.Count -eq 0) {
      $v = 'MODULO-IDENTICAL'
      $report.Add('objects: every function present on both sides is identical; the function sets differ')
    } else {
      $v = 'DIFFERENT'
      $report.Add("differing functions: $($differ -join ', ')")
      foreach ($k in $differ) {
        $report.Add("  -- $k (base $($db.Funcs[$k].Count) / candidate $($dc.Funcs[$k].Count) instructions)")
        foreach ($l in (Get-DiffExcerpt $k $db.Funcs[$k] $dc.Funcs[$k])) { $report.Add("     $l") }
      }
    }
    $report.Add("VERDICT: $v"); $verdicts += $v
  }

  if (-not $NoArmCheck) {
    $report.Add(''); $report.Add('== compiled arm (planted #error per hunk)')
    foreach ($f in $Files) {
      $srcs = @($sources | Where-Object { $_ -eq $f }); if ($f -match '\.h$') { $srcs = @($sources) }
      foreach ($p in (Get-PlantPoints $f)) {
        $arm = Test-Arm $p $srcs
        $armResults += $arm
        $report.Add(("  {0} hunk {1} ({2}): {3}" -f $f, $p.Hunk, $p.Side, $arm))
      }
    }
  }
  if ($ArmProbe.Count -gt 0) {
    $report.Add(''); $report.Add('== arm probes (planted #error at a given candidate line)')
    foreach ($a in $ArmProbe) {
      $path, $line = $a -split ':(?=\d+$)', 2
      $p = [pscustomobject]@{ Path = $path; Side = 'cand'; From = [int]$line; Count = 1; Hunk = "probe $a"; Force = $true }
      $arm = Test-Arm $p @($sources)
      $armResults += $arm
      $report.Add(("  {0}: {1}" -f $a, $arm))
    }
  }
} finally {
  [IO.File]::WriteAllBytes($baseCfg, $cfgOrig)
  Set-Checkout $startHead
}

$order = @('DIFFERENT', 'MODULO-IDENTICAL', 'IDENTICAL')
$overall = 'NO SOURCES COMPILED'
foreach ($o in $order) { if ($verdicts -contains $o) { $overall = $o; break } }
$codeArms = @($armResults | Where-Object { $_ -ne 'comment-only' })
$notCompiled = @($codeArms | Where-Object { $_ -like 'NOT COMPILED*' })
if ($codeArms.Count -gt 0 -and $notCompiled.Count -eq $codeArms.Count) {
  $overall = "NOT COMPILED (objects $overall, which proves nothing for the touched code)"
} elseif ($notCompiled.Count -gt 0) {
  $overall = "$overall; PARTLY NOT COMPILED ($($notCompiled.Count) of $($codeArms.Count) code hunks)"
}
$report.Add(''); $report.Add("OVERALL: $overall")
[IO.File]::WriteAllLines((Join-Path $OutDir 'report.txt'), [string[]]$report)
$report
