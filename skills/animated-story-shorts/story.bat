@echo off
rem story.bat : one command for everything, on Windows. Same commands as story.sh:
rem   check ^| new PROJECT [--from simple^|marathon^|otis^|emus] ^| voice PROJECT RECORDING ^| sound PROJECT ^| measure PROJECT
rem   proof PROJECT SCENE:frame,frame ^| draft PROJECT ^| final PROJECT [--only SCENE]
setlocal enabledelayedexpansion
chcp 65001 >nul
set "A=%~dp0"
if "%CXX%"=="" set "CXX=g++"
where %CXX% >nul 2>nul || set "CXX=clang++"
if "%~1"=="" goto help
if /i "%~1"=="check" goto check
if /i "%~1"=="new" goto new
set "P=%~2"
if "%P%"=="" echo ERROR: missing project folder& exit /b 1
if not exist "%P%\story.cpp" echo ERROR: could not find "%P%\story.cpp"& exit /b 1
if not exist "%P%\_work" mkdir "%P%\_work"
set "B=%P%\_work\film.exe"
set "FAZ=1"
if exist "%B%" powershell -NoProfile -Command "$b=(Get-Item -LiteralPath $env:B).LastWriteTime; $n=Get-ChildItem -LiteralPath $env:P,(Join-Path $env:A 'cpp') -File | Where-Object {$_.Extension -in '.hpp','.cpp' -and $_.LastWriteTime -gt $b}; if($n){exit 1}else{exit 0}" && set "FAZ=0"
if "%FAZ%"=="1" (
  echo    compiling...
  %CXX% -std=c++20 -O3 -march=native -ffp-contract=fast -fno-math-errno -pthread -static -I "%A%cpp" "%P%\story.cpp" -o "%B%" || exit /b 1
)
set "SKILL=%A%."
"%B%" %*
exit /b %errorlevel%
:check
where %CXX% >nul 2>nul && (echo ok       C++ compiler) || (echo MISSING  C++ compiler  -^>  winget install BrechtSanders.WinLibs.POSIX.UCRT)
where ffmpeg >nul 2>nul && (echo ok       FFmpeg) || (echo MISSING  FFmpeg  -^>  winget install Gyan.FFmpeg)
where whisper-cli >nul 2>nul && (echo ok       whisper.cpp) || (echo note     whisper.cpp is not installed. It is free and optional: it makes the word timing more accurate)
exit /b 0
:new
set "P=%~2"
set "M=simple"
if /i "%~3"=="--from" set "M=%~4"
if "%P%"=="" echo ERROR: give the project a name& exit /b 1
if exist "%P%" echo ERROR: "%P%" already exists& exit /b 1
if not exist "%A%templates\%M%" echo ERROR: there is no template %M%. Templates: simple, marathon, otis, emus& exit /b 1
xcopy /e /i /q "%A%templates\%M%" "%P%" >nul && echo created: %P%
exit /b 0
:help
findstr /b /c:"rem " "%~f0"
exit /b 0
