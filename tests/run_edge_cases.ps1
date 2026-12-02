param(
    [string]$OutDir = "."
)

$ErrorActionPreference = "Stop"
$ProjectRoot = Split-Path -Parent $PSScriptRoot
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

function Invoke-CompileAndRun {
    param(
        [string]$ExeName,
        [string[]]$Sources
    )
    $exePath = Join-Path $OutDir $ExeName
    & gcc -std=c11 -Wall -Wextra -Werror @Sources -o $exePath
    if ($LASTEXITCODE -ne 0) {
        throw "Compilation failed for $ExeName"
    }
    & $exePath
    if ($LASTEXITCODE -ne 0) {
        throw "Execution failed for $ExeName"
    }
}

Push-Location $ProjectRoot
try {
    Write-Host "=== 1. Compiling and running C test suites ==="
    Invoke-CompileAndRun "test_ds.exe" @("tests/test_ds.c", "src/deque.c", "src/hashtable.c", "src/normalizer.c")
    Invoke-CompileAndRun "test_similarity.exe" @("tests/test_similarity.c", "src/similarity.c", "src/hashtable.c")
    Invoke-CompileAndRun "test_e2e.exe" @("tests/test_e2e.c", "src/normalizer.c", "src/deque.c", "src/hashtable.c", "src/similarity.c")
    Invoke-CompileAndRun "test_edge_cases.exe" @("tests/test_edge_cases.c", "src/normalizer.c", "src/deque.c", "src/hashtable.c", "src/similarity.c")

    $codeguard = Join-Path $OutDir "codeguard.exe"
    & gcc -std=c11 -Wall -Wextra -Werror src/main.c src/normalizer.c src/deque.c src/hashtable.c src/similarity.c -o $codeguard
    if ($LASTEXITCODE -ne 0) {
        throw "Compilation failed for codeguard.exe"
    }

    Write-Host "=== 2. Running CLI adversarial edge-case scenarios ==="
    $emptyFile = Join-Path $OutDir "adv_empty.c"
    $bigFile = Join-Path $OutDir "adv_big.c"
    "" | Set-Content -NoNewline -Path $emptyFile
    ("int x = 1; " * 2500) | Set-Content -NoNewline -Path $bigFile

    $cliCommands = New-Object System.Collections.Generic.List[string]

    # Empty corpus checks across Options 2, 3, 4, 5, 6 + invalid menu choices
    $cliCommands.AddRange([string[]]@("abc", "99", "2", "3", "4", "5", "6"))

    # Empty file + missing file + comment-only inline paste + too-short inline paste
    $cliCommands.AddRange([string[]]@(
        "1", "10", "empty.c", "1", $emptyFile,
        "1", "11", "missing.c", "1", "does_not_exist_12345.c",
        "1", "12", "comments.c", "2", "// only comment", "/* block */", "END",
        "1", "13", "short.c", "2", "int a;", "END"
    ))

    # Truncated oversized file (> MAX_TOKENS) + duplicate ID + duplicate name + Not Found checks
    # Note: Option 4 returns immediately when corpus_count < 2, so test Option 4 Not Found after registering ID 2.
    $cliCommands.AddRange([string[]]@(
        "1", "1", "big.c", "1", $bigFile,
        "1", "1", "dup_id.c",
        "1", "2", "big.c",
        "3", "999",
        "4",
        "6", "999"
    ))

    # Register ID 2 (s1_original.c), test Option 4 Not Found & valid compare, then Option 8 invalid configs
    $cliCommands.AddRange([string[]]@(
        "1", "2", "s1_original.c", "1", "samples/s1_original.c",
        "4", "999",
        "4", "1",
        "8", "1", "0", "5", "4097", "4", "150", "60",
        "8", "1", "64", "4096", "60"
    ))

    # Fill remaining capacity up to 128 submissions, then attempt 129th ([Full])
    for ($id = 3; $id -le 128; $id++) {
        $cliCommands.AddRange([string[]]@("1", "$id", "s_$id.c", "1", "samples/s1_original.c"))
    }
    $cliCommands.AddRange([string[]]@("1", "129", "overflow_129.c", "1", "samples/s1_original.c", "0"))

    $cliOutput = ($cliCommands -join "`n") | & $codeguard
    if ($LASTEXITCODE -ne 0) {
        throw "codeguard.exe exited with non-zero code $LASTEXITCODE"
    }
    $joined = $cliOutput -join "`n"

    $expectedPatterns = @(
        "\[Invalid Input\] Enter an integer in \[0, 8\]",
        "\[Empty\] Corpus is empty",
        "\[Empty\] Need at least 2 submissions",
        "\[Empty\] Submission has no code tokens",
        "\[Not Found\] Could not open or read file",
        "\[Invalid Input\] Too few tokens",
        "\[Full/Truncated\] Token limit \(8191\) reached",
        "\[Duplicate\] Submission ID 1 is already registered",
        "\[Duplicate\] Submission name ""big.c"" is already registered",
        "\[Not Found\] Submission ID 999 does not exist",
        "\[Invalid Input\] Enter an integer in \[1, 64\]",
        "\[Invalid Input\] Enter an integer in \[1, 4096\]",
        "\[Invalid Input\] Enter a number in \[0\.0, 100\.0\]",
        "\[Invalid Input\] Submission ID 2 \(s1_original\.c\) has only 224 tokens",
        "\[Full\] Corpus capacity \(128 submissions\) reached",
        "Memory freed cleanly\. Goodbye!"
    )

    foreach ($pat in $expectedPatterns) {
        if ($joined -notmatch $pat) {
            throw "Expected CLI output pattern not found: $pat"
        }
    }

    Remove-Item -Force -ErrorAction SilentlyContinue $emptyFile, $bigFile
    Write-Host "ALL PHASE 3 EDGE-CASE CHECKS PASSED (empty, full, not found, duplicate, invalid input)."
} finally {
    Pop-Location
}
