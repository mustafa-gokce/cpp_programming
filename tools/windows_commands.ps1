# type the commands of the lectures in Windows PowerShell 5.1 and check that they do what the lectures say
# usage: powershell -File tools\windows_commands.ps1 [-Folder C:\cpp]
#
# It is made for the Windows job of the CI. It needs WinLibs in C:\mingw64, Git, a network and a folder that is not there yet.
# A line that starts with PS is typed, its output stands below it. ok and FAILED are checks of what the lectures say, INFO is
# a fact that no lecture says yet. All of them stand together at the end, and the exit code is 1 when a check failed.
param([string] $Folder = 'C:\cpp')
$ErrorActionPreference = 'Stop'

$repository = Split-Path $PSScriptRoot
$address = 'https://github.com/mustafa-gokce/cpp_programming.git'
$part = ''
$results = @()

# type one line, show it with the last lines of its output, and return the whole output as text
function Invoke-Typed([string] $Line, [int] $Last = 1000) {
    Write-Host "PS $(Get-Location)> $Line"
    $output = @(Invoke-Expression $Line | Out-String -Stream -Width 300 | ForEach-Object { $_.TrimEnd() })
    $output | Select-Object -Last $Last | ForEach-Object { Write-Host $_ }
    $output
}

# run ./main in a new console, press keys there, show and return the output
function Invoke-Keys([string] $Keys) {
    Write-Host "PS $(Get-Location)> ./main (keys: $Keys)"
    $arguments = "-NoProfile -ExecutionPolicy Bypass -File `"$PSScriptRoot\windows_keys.ps1`" -Keys $Keys"
    $process = Start-Process powershell $arguments -WorkingDirectory (Get-Location) -WindowStyle Hidden -PassThru
    if (-not $process.WaitForExit(60000)) {
        taskkill /T /F /PID $process.Id | Out-Null
        throw 'the program still waits for input after a minute'
    }
    $output = @(Get-Content keys.txt)
    $output | ForEach-Object { Write-Host $_ }
    $output
}

# show a result and keep it for the list at the end
function Add-Result([string] $Kind, [string] $Text) {
    $result = '{0,-6} {1}: {2}' -f $Kind, $script:part, $Text
    Write-Host $result
    $script:results += $result
}

# a check of what a lecture says
function Add-Check([string] $Text, $Works) {
    Add-Result $(if ($Works) { 'ok' } else { 'FAILED' }) $Text
}

# a fact that no lecture says yet
function Add-Info([string] $Text, $Value) {
    Add-Result 'INFO' "${Text}: $Value"
}

# run the commands of one part, an error ends the part and not the script
function Invoke-Part([string] $Name, [scriptblock] $Commands) {
    $script:part = $Name
    Write-Host "`n=== $Name"
    try {
        & $Commands | Out-Null
    } catch {
        Add-Check "the part ended early: $_" $false
    }
}

Invoke-Part 'L002 folders' {
    Set-Location (Split-Path $Folder)
    $name = Split-Path $Folder -Leaf
    $output = @((Invoke-Typed "mkdir $name") -match '\S')
    Add-Info 'lines that mkdir prints, on Ubuntu none' $output.Count
    Invoke-Typed "cd $name"
    Add-Check 'pwd shows the folder' ((Invoke-Typed 'pwd') -contains $Folder)
    Invoke-Typed 'mkdir hello'
    Invoke-Typed 'cd hello'
    Add-Check 'ls prints nothing in an empty folder' (-not ((Invoke-Typed 'ls') -match '\S'))
    Copy-Item "$repository/lectures/005_first_program/main.cpp" .
    Add-Check 'ls shows the saved file' ((Invoke-Typed 'ls') -match 'main\.cpp$')
    Invoke-Typed 'cd ..'
    Add-Check 'cd .. goes back' ((Get-Location).Path -eq $Folder)
}

Invoke-Part 'L004 tools' {
    Add-Info 'PowerShell' $PSVersionTable.PSVersion
    foreach ($tool in 'g++', 'gdb', 'cmake', 'ninja') {
        Add-Info $tool (@(Invoke-Typed "$tool --version")[0])
    }
    Add-Check 'where.exe finds the g++ of C:\mingw64 first' (@(Invoke-Typed 'where.exe g++')[0] -eq 'C:\mingw64\bin\g++.exe')
}

Invoke-Part 'L005 first program' {
    Set-Location "$Folder/hello"
    Invoke-Typed 'g++ -std=c++17 main.cpp -o main -static'
    Add-Check 'the program is main.exe' ((Invoke-Typed 'ls') -match 'main\.exe$')
    Add-Check './main starts it' ((Invoke-Typed './main') -contains 'Hello, world!')
    Invoke-Typed 'g++ -std=c++17 -Wall -Wextra -g -D_GLIBCXX_ASSERTIONS -Werror=return-type main.cpp -o main -static'
    Add-Check 'the command with all flags works' ($LASTEXITCODE -eq 0)
}

Invoke-Part 'L021 exit status' {
    Copy-Item "$repository/lectures/020_cin" $Folder -Recurse
    Set-Location "$Folder/020_cin"
    Invoke-Typed 'g++ -std=c++17 -Wall -Wextra main.cpp -o main -static'

    # the text comes through a pipe here, and PowerShell 5.1 must not put a byte order mark before it
    [Console]::InputEncoding = New-Object System.Text.UTF8Encoding $false
    Invoke-Typed "'abc' | ./main"
    Add-Check '$LASTEXITCODE is 1 after return 1' ((Invoke-Typed '$LASTEXITCODE') -contains '1')
    Add-Check 'a number is doubled' ((Invoke-Typed "'21' | ./main") -match 'Twice: 42')
    Add-Check '$LASTEXITCODE is 0 after a normal end' ((Invoke-Typed '$LASTEXITCODE') -contains '0')
    Add-Info 'echo $? after return 1' ((Invoke-Typed '''abc'' | ./main; echo $?') -match '^(True|False|[0-9]+)$')
}

Invoke-Part 'L032 end of the input' {
    Copy-Item "$repository/lectures/032_break_statement" $Folder -Recurse
    Set-Location "$Folder/032_break_statement"
    Invoke-Typed 'g++ -std=c++17 -Wall -Wextra -g main.cpp -o main -static'
    Add-Check 'Ctrl+Z and Enter end the input' ((Invoke-Keys 'one,Enter,two,Enter,Ctrl+Z,Enter') -contains 'Lines: 2')
    Add-Info 'Ctrl+D and Enter end the input' ((Invoke-Keys 'one,Enter,Ctrl+D,Enter,quit,Enter') -contains 'Lines: 1')
}

Invoke-Part 'L049 L050 first test' {
    Copy-Item "$repository/lectures/049_catch" $Folder -Recurse

    # the folder as it is in these lectures, all files side by side and each header included by its name
    New-Item -ItemType Directory "$Folder/044_header_files"
    Set-Location "$Folder/044_header_files"
    foreach ($file in Get-ChildItem "$repository/lectures/044_header_files/*/*") {
        (Get-Content $file) -replace '"\.\./include/', '"' | Set-Content $file.Name -Encoding ascii
    }
    Invoke-Typed 'cd ../049_catch'
    Invoke-Typed 'g++ -std=c++17 -c catch_amalgamated.cpp'
    Add-Check 'Catch2 is built with one command' ((Invoke-Typed 'ls') -match 'catch_amalgamated\.o$')
    Invoke-Typed 'cd ../044_header_files'
    Invoke-Typed ('g++ -std=c++17 -Wall -Wextra -g -Werror=return-type -I../049_catch test_Square.cpp Square.cpp ' +
                  '../049_catch/catch_amalgamated.o -o test_Square -static')
    Add-Check './test_Square passes' ((Invoke-Typed './test_Square') -match '^All tests passed')
    Add-Check 'the short report passes' ((Invoke-Typed './test_Square -r compact --rng-seed 1') -match '^All tests passed')
}

Invoke-Part 'L064 .gdbinit' {
    New-Item -ItemType Directory "$Folder/gdb"
    Set-Location "$Folder/gdb"
    Set-Content gdbinit -Encoding ascii -Value 'set pagination off', 'skip -rfu ^std::', 'skip -rfu ^__gnu'
    if (Test-Path ~/.gdbinit) {
        throw 'there is a ~/.gdbinit already, it is not overwritten'
    }

    # HOME is no variable of Windows, so a learner does not have it
    $homeBefore = $env:HOME
    $env:HOME = $null
    try {
        Add-Info 'HOME of this computer' "'$homeBefore'"
        Invoke-Typed 'cp gdbinit ~/.gdbinit'
        Add-Info 'gdb reads ~/.gdbinit' ([bool] ((Invoke-Typed 'gdb -q -batch -ex "info skip"') -match '\^std::'))
        Invoke-Typed 'gdb --help' -Last 20
        Invoke-Typed '$env:HOME = $env:USERPROFILE'
        $output = Invoke-Typed 'gdb -q -batch -ex "info skip"'
        Add-Info 'gdb reads ~/.gdbinit when HOME is the folder of the user' ([bool] ($output -match '\^std::'))
        Invoke-Typed 'gdb --help' -Last 20
    } finally {
        Remove-Item ~/.gdbinit -Force
        $env:HOME = $null
    }

    # two ways without the folder of the user
    Invoke-Typed 'cp gdbinit .gdbinit'
    Add-Info 'gdb reads .gdbinit of this folder' ([bool] ((Invoke-Typed 'gdb -q -batch -ex "info skip"') -match '\^std::'))
    Remove-Item .gdbinit -Force
    $output = Invoke-Typed 'gdb -q -batch -x gdbinit -ex "info skip"'
    Add-Info 'gdb reads the file after -x' ([bool] ($output -match '\^std::'))
    $env:HOME = $homeBefore
}

Invoke-Part 'L066 crash in gdb' {
    New-Item -ItemType Directory "$Folder/crash"
    Set-Location "$Folder/crash"

    # the program of this lecture stands here too, a tag before L066 does not have its folder
    Set-Content main.cpp -Encoding ascii -Value @'
#include <cstddef>
#include <iostream>
#include <vector>

/*
 * Get the points of one round, the first round has the index 0.
 */
[[nodiscard]] int getRoundPoints(const std::vector<int> &points, std::size_t index);

int main()
{
    // wrong on purpose: this program crashes, and we hunt the reason
    const std::vector<int> points{7, 12, 10};

    // there are three rounds, so we ask for round 3
    std::cout << "Last round: " << getRoundPoints(points, 3) << "\n";
}

int getRoundPoints(const std::vector<int> &points, const std::size_t index)
{
    // at() checks the index, and a wrong one ends this program
    return points.at(index);
}
'@
    Invoke-Typed 'g++ -std=c++17 -Wall -Wextra -g -D_GLIBCXX_ASSERTIONS -Werror=return-type main.cpp -o main -static'
    Invoke-Typed './main'
    Add-Info 'exit status after an exception that nobody catches' $LASTEXITCODE
    $output = Invoke-Typed 'gdb -q -batch -ex "break main.cpp:16" -ex run -ex "print points" ./main'
    Add-Check 'gdb ./main stops at a line and shows a vector' ($output -match 'length 3.*\{7, 12, 10\}')

    # once with run alone, once with a stop where the exception starts
    foreach ($catch in '', '-ex "catch throw" ') {
        $output = Invoke-Typed ('gdb -q -batch -ex "set trace-commands on" ' + $catch +
                                '-ex run -ex backtrace -ex "frame function getRoundPoints" -ex "print index" -ex up ./main')
        $start = if ($catch) { 'catch throw and run' } else { 'run alone' }
        Add-Info "gdb stops at the exception after $start" ([bool] ($output -match '^#0 '))
        Add-Info "frame function getRoundPoints and print index work after $start" ([bool] ($output -match '^\$1 = 3$'))
    }
}

Invoke-Part 'L073 Git' {
    Set-Location $Folder
    Add-Info 'Git of this computer' (Invoke-Typed 'git --version')
    Add-Check 'WinLibs has no Git, a learner installs Git for Windows' (-not (Test-Path C:/mingw64/bin/git.exe))
    Invoke-Typed "git clone --recurse-submodules $address"
    Add-Check 'git clone brings the examples and Catch2' ((Test-Path cpp_programming/lectures/005_first_program/main.cpp) -and
                                                          (Test-Path cpp_programming/dep/Catch2/CMakeLists.txt))
    Invoke-Typed 'cd cpp_programming'
    $output = Invoke-Typed 'git ls-files --eol lectures/005_first_program/main.cpp'
    Add-Info 'line ends in the repository (i) and in the folder (w)' $output

    # the code of a lecture and back, when the tags are published
    if (git tag --list L005) {
        Invoke-Typed 'git checkout L005'
        Add-Check 'git checkout L005 works' ($LASTEXITCODE -eq 0)
        Invoke-Typed 'git checkout main'
        Add-Check 'git checkout main goes back' ($LASTEXITCODE -eq 0)
    } else {
        Add-Info 'git checkout L005' 'not tried, the public repository has no tag L005'
    }

    # a clone without the option has an empty folder dep/Catch2
    New-Item -ItemType Directory "$Folder/second"
    Set-Location "$Folder/second"
    Invoke-Typed "git clone $address"
    Invoke-Typed 'cd cpp_programming'
    Add-Check 'without --recurse-submodules dep/Catch2 is empty' (-not ((Invoke-Typed 'ls dep/Catch2') -match '\S'))
    Invoke-Typed 'git submodule update --init'
    Add-Check 'git submodule update --init brings Catch2' (Test-Path dep/Catch2/CMakeLists.txt)
}

Invoke-Part 'L074 CMake and ctest' {
    Set-Location "$repository/lectures/044_header_files"
    Add-Check 'cmake takes Ninja without -G' ((Invoke-Typed 'cmake -S . -B build') -match 'Building for: Ninja')
    Invoke-Typed 'cmake --build build' -Last 20
    Add-Check 'cmake --build works' ($LASTEXITCODE -eq 0)
    Add-Check './build/square starts the program' ((Invoke-Typed './build/square') -match '5 squared is 25')

    # the line of Ubuntu is refused before anything of it runs
    $message = 'no error'
    try {
        Invoke-Typed 'cd build && ctest --output-on-failure'
    } catch {
        $message = "$_"
        Write-Host $message
    }
    Add-Check 'cd build and ctest are two lines, && is an error' ($message -match '&&')

    # the test joins the project in L074, before that ctest has nothing to run
    if (-not (Select-String -Path CMakeLists.txt -Pattern 'add_test' -Quiet)) {
        Add-Info 'ctest' 'not tried, the project has no test yet'
        return
    }

    Invoke-Typed 'cd build'
    Add-Check 'ctest --output-on-failure passes' ((Invoke-Typed 'ctest --output-on-failure') -match '^100% tests passed')
}

Invoke-Part 'L177 loop' {
    Set-Location "$Folder/044_header_files"
    $output = Invoke-Typed 'foreach ($run in 1..100) { ./test_Square -r compact; if ($LASTEXITCODE -ne 0) { break } }' -Last 3
    Add-Check 'a test that passes runs 100 times' (@($output -match '^All tests passed').Count -eq 100)

    # a test with a wrong value ends the loop in its first round
    (Get-Content test_Square.cpp) -replace '== 9', '== 6' | Set-Content test_Wrong.cpp -Encoding ascii
    Invoke-Typed ('g++ -std=c++17 -Wall -Wextra -g -Werror=return-type -I../049_catch test_Wrong.cpp Square.cpp ' +
                  '../049_catch/catch_amalgamated.o -o test_Wrong -static')
    $output = Invoke-Typed 'foreach ($run in 1..100) { ./test_Wrong -r compact; if ($LASTEXITCODE -ne 0) { break } }' -Last 12
    Add-Check 'a test that fails ends the loop' (@($output -match 'failed: .* == 6').Count -eq 1)
}

Invoke-Part 'L180 own project' {
    Set-Location $Folder
    Invoke-Typed 'mkdir my_project'
    Invoke-Typed 'cp -r 049_catch my_project/catch'
    Add-Check 'cp -r copies the folder 049_catch' (Test-Path my_project/catch/catch2/catch_all.hpp)

    # the object file of a Debug build has more parts than the normal format of Windows can hold
    Invoke-Typed 'cd 049_catch'
    Invoke-Typed 'g++ -std=c++17 -g -c catch_amalgamated.cpp -o debug.o'
    Add-Info 'exit status of Catch2 with -g' $LASTEXITCODE
    Invoke-Typed 'g++ -std=c++17 -g "-Wa,-mbig-obj" -c catch_amalgamated.cpp -o debug.o'
    Add-Info 'exit status of Catch2 with -g and -Wa,-mbig-obj' $LASTEXITCODE
}

# the whole list once more, with the failed checks at the end
Set-Location $repository
$failed = @($results -match '^FAILED')
Write-Host "`n=== What the lectures say"
$results -match '^ok' | ForEach-Object { Write-Host $_ }
$failed | ForEach-Object { Write-Host $_ }
Write-Host "`n=== What no lecture says yet"
$results -match '^INFO' | ForEach-Object { Write-Host $_ }
Write-Host "`n$($failed.Count) of $(@($results -notmatch '^INFO').Count) checks failed"
exit [int] ($failed.Count -gt 0)
