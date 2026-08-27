@echo off
REM Oint Browser - Windows Build Script
REM This script builds Oint Browser for Windows x64

echo ========================================
echo Oint Browser - Windows Build Script
echo ========================================
echo.

REM Check if depot_tools is in PATH
where gn >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: depot_tools not found in PATH
    echo Please run: setup.bat first
    pause
    exit /b 1
)

REM Check if we're in the right directory
if not exist "src\chrome\browser\oint" (
    echo ERROR: Not in Thorium source directory
    echo Please run this script from the thorium root directory
    pause
    exit /b 1
)

echo [1/6] Setting up build environment...
echo.

REM Create output directory
if not exist "out\Oint" mkdir out\Oint

echo [2/6] Configuring build with GN...
echo.

REM Generate build files
gn gen out\Oint --args="target_os=\"win\" target_cpu=\"x64\" is_official_build=true is_debug=false enable_nacl=false proprietary_codecs=true ffmpeg_branding=\"Chrome\" use_vaapi=true enable_hevc_parser_and_hw_decoder=true"

if %errorlevel% neq 0 (
    echo ERROR: GN generation failed
    pause
    exit /b 1
)

echo [3/6] Building Oint Browser...
echo.

REM Build the browser
ninja -C out\Oint chrome -j%NUMBER_OF_PROCESSORS%

if %errorlevel% neq 0 (
    echo ERROR: Build failed
    pause
    exit /b 1
)

echo [4/6] Building additional components...
echo.

REM Build other components
ninja -C out\Oint chrome_renderer -j%NUMBER_OF_PROCESSORS%
ninja -C out\Oint chrome_gpu -j%NUMBER_OF_PROCESSORS%
ninja -C out\Oint chrome Utility -j%NUMBER_OF_PROCESSORS%

echo [5/6] Creating build summary...
echo.

REM Create build summary
echo Oint Browser Build Summary > out\Oint\BUILD_SUMMARY.txt
echo Build Date: %date% %time% >> out\Oint\BUILD_SUMMARY.txt
echo Target: Windows x64 >> out\Oint\BUILD_SUMMARY.txt
echo Build Type: Official Release >> out\Oint\BUILD_SUMMARY.txt
echo. >> out\Oint\BUILD_SUMMARY.txt
echo Build Output: >> out\Oint\BUILD_SUMMARY.txt
echo - chrome.exe (Main browser executable) >> out\Oint\BUILD_SUMMARY.txt
echo - chrome.dll (Browser library) >> out\Oint\BUILD_SUMMARY.txt
echo - chrome_100_percent.pak (Resources) >> out\Oint\BUILD_SUMMARY.txt
echo - v8_context_snapshot.bin (V8 snapshot) >> out\Oint\BUILD_SUMMARY.txt
echo. >> out\Oint\BUILD_SUMMARY.txt
echo To run: >> out\Oint\BUILD_SUMMARY.txt
echo out\Oint\chrome.exe >> out\Oint\BUILD_SUMMARY.txt

echo [6/6] Build complete!
echo.
echo ========================================
echo Build successful!
echo.
echo Output directory: out\Oint
echo To run: out\Oint\chrome.exe
echo ========================================
echo.
pause
