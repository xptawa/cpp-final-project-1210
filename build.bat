@echo off
rem ============================================================
rem  Campus Parcel Station Management System - build script
rem  Usage: run build.bat in the project root
rem  Note : g++ on Windows does NOT expand src\*.cpp wildcards,
rem         so source files are listed explicitly below.
rem ============================================================

setlocal

set "GPP="
if exist "D:\yezi\Dev-Cpp\MinGW64\bin\g++.exe" set "GPP=D:\yezi\Dev-Cpp\MinGW64\bin\g++.exe"
if not defined GPP if exist "C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe" set "GPP=C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe"
if not defined GPP if exist "C:\Program Files\Dev-Cpp\MinGW64\bin\g++.exe" set "GPP=C:\Program Files\Dev-Cpp\MinGW64\bin\g++.exe"
if not defined GPP set "GPP=g++"

echo Compiler: %GPP%
echo Building...

"%GPP%" -std=c++11 -Wall -O2 -o parcel.exe src\business.cpp src\feature.cpp src\file.cpp src\list.cpp src\main.cpp src\query.cpp src\sort.cpp src\stat.cpp src\ui.cpp

if errorlevel 1 goto fail

echo.
echo [OK] parcel.exe generated
echo Run it from the project root, otherwise data\parcels.txt cannot be found.
goto end

:fail
echo.
echo [FAILED] see the errors above
exit /b 1

:end
endlocal
