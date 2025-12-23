@echo off
REM --- Load MSVC environment ---
call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat"

REM --- Make output folders ---
if not exist build mkdir build
if not exist out mkdir out

REM --- Compile & link ---
cl /nologo /EHsc /std:c++17 /O2 /I src ^
  src\main.cpp src\ga.cpp src\fitness.cpp src\io.cpp src\model.cpp src\data.cpp ^
  /Fe:build\app.exe

echo.
echo ==== Build finished ====
