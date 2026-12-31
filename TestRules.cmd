@echo off
setlocal
cd /d "%~dp0"
call "%ProgramFiles%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" -vcvars_ver=14.44 || exit /b 1
if not exist Saved\Tests mkdir Saved\Tests
cl /std:c++17 /EHsc /W4 /WX Tests\Rules.cpp /FoSaved\Tests\Rules.obj /FeSaved\Tests\Rules.exe || exit /b 1
Saved\Tests\Rules.exe || exit /b 1
echo Rules passed.
