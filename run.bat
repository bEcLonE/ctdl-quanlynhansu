@echo off
setlocal
title QUAN LY NHAN SU - MINGW BUILD VA RUN
cd /d "%~dp0"

echo ==========================================
echo       QUAN LY NHAN SU - MINGW BUILD
echo ==========================================
echo.

REM Them cac thu muc MSYS2 pho bien vao PATH neu ton tai
if exist "C:\msys64\ucrt64\bin\g++.exe" set "PATH=C:\msys64\ucrt64\bin;%PATH%"
if exist "C:\msys64\mingw64\bin\g++.exe" set "PATH=C:\msys64\mingw64\bin;%PATH%"

where cmake >nul 2>nul
if errorlevel 1 (
    echo [LOI] Khong tim thay CMake. Hay cai dat CMake va them vao PATH.
    goto :failed
)

where g++ >nul 2>nul
if errorlevel 1 (
    echo [LOI] Khong tim thay g++.
    echo Hay cai dat GCC trong MSYS2 UCRT64 hoac MinGW va them thu muc bin vao PATH.
    goto :failed
)

where mingw32-make >nul 2>nul
if errorlevel 1 (
    echo [LOI] Khong tim thay mingw32-make.
    echo Trong MSYS2 UCRT64, hay cai dat goi mingw-w64-ucrt-x86_64-make.
    goto :failed
)

if not exist "CMakeLists.txt" (
    echo [LOI] Khong tim thay CMakeLists.txt.
    echo Hay dat run.bat cung thu muc voi CMakeLists.txt.
    goto :failed
)

echo [1/3] Xoa cache build cu neu co (cache NMake khong dung)...
if exist "build\CMakeCache.txt" (
    cmake -E rm -rf build
    if errorlevel 1 (
        echo [LOI] Khong the xoa thu muc build. Hay dong cac tien trinh dang dung file trong build.
        goto :failed
    )
)

echo.
echo [2/3] Cau hinh voi MinGW Makefiles...
cmake -S . -B build -G "MinGW Makefiles"
if errorlevel 1 (
    echo.
    echo [LOI] CMake cau hinh that bai.
    goto :failed
)

echo.
echo [3/3] Bien dich target personnel...
cmake --build build --target personnel
if errorlevel 1 (
    echo.
    echo [LOI] Bien dich that bai. Hay doc thong bao loi phia tren.
    goto :failed
)

if not exist "build\personnel.exe" (
    echo [LOI] Khong tim thay build\personnel.exe sau khi bien dich.
    goto :failed
)

echo.
echo ==========================================
echo          KHOI DONG CHUONG TRINH
echo ==========================================
"build\personnel.exe"

echo.
echo ==========================================
echo          CHUONG TRINH DA KET THUC
echo ==========================================
pause
exit /b 0

:failed
echo.
echo Qua trinh that bai. Hay chup anh loi phia tren gui de kiem tra.
pause
exit /b 1
