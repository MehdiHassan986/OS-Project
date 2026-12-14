@echo off
setlocal
pushd "%~dp0"
set CMAKE="C:\Program Files\CMake\bin\cmake.exe"
set COMPILER=C:/mingw64/bin/g++.exe
set NINJA=C:/mingw64/bin/ninja.exe
if not exist build mkdir build
%CMAKE% -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=%COMPILER% -DCMAKE_MAKE_PROGRAM=%NINJA%
if errorlevel 1 goto :fail
%CMAKE% --build build -j
if errorlevel 1 goto :fail
popd
exit /b 0
:fail
popd
exit /b 1
