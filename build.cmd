@echo off
setlocal
pushd "%~dp0"
if /i "%~1"=="ninja" goto ninja
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
if errorlevel 1 goto ninja
cmake --build build --config Release --target PackDLLs --parallel 6
goto done
:ninja
where cl >nul 2>&1 || (echo Run build.cmd ninja from an x64 Native Tools Command Prompt with Ninja on PATH. & exit /b 1)
cmake -S . -B build-ninja -G Ninja -DCMAKE_C_COMPILER=cl -DCMAKE_CXX_COMPILER=cl -DCMAKE_NINJA_CMCLDEPS_RC=OFF -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 exit /b 1
cmake --build build-ninja --target PackDLLs --parallel 8
:done
set "rc=%errorlevel%"
popd
exit /b %rc%

