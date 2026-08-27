@echo off
REM Oint Browser - Windows Development Build Script
REM This script builds Oint Browser for Windows x64 (Development mode)
REM Faster build, includes debug symbols

echo ========================================
echo Oint Browser - Windows Dev Build Script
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

echo [1/6] Setting up development build environment...
echo.

REM Create output directory
if not exist "out\Oint-Dev" mkdir out\Oint-Dev

echo [2/6] Configuring development build with GN...
echo.

REM Generate build files (development mode)
gn gen out\Oint-Dev --args="target_os=\"win\" target_cpu=\"x64\" is_official_build=false is_debug=true symbol_level=1 enable_nacl=false proprietary_codecs=true ffmpeg_branding=\"Chrome\" use_vaapi=true enable_hevc_parser_and_hw_decoder=true dcheck_always_on=true"

if %errorlevel% neq 0 (
    echo ERROR: GN generation failed
    pause
    exit /b 1
)

echo [3/6] Building Oint Browser (Development)...
echo.

REM Build the browser (parallel jobs)
ninja -C out\Oint-Dev chrome -j%NUMBER_OF_PROCESSORS%

if %errorlevel% neq 0 (
    echo ERROR: Build failed
    pause
    exit /b 1
)

echo [4/6] Building test components...
echo.

REM Build test components
ninja -C out\Oint-Dev unit_tests -j%NUMBER_OF_PROCESSORS%
ninja -C out\Oint-Dev browser_tests -j%NUMBER_OF_PROCESSORS%

echo [5/6] Running Oint Browser tests...
echo.

REM Run tests
echo Running design system tests...
out\Oint-Dev\unit_tests --gtest_filter="OintDesignSystem*"

echo.
echo Running accessibility tests...
out\Oint-Dev\unit_tests --gtest_filter="OintAccessibility*"

echo.
echo Running animation tests...
out\Oint-Dev\unit_tests --gtest_filter="OintAnimation*"

echo [6/6] Development build complete!
echo.
echo ========================================
echo Development build successful!
echo.
echo Output directory: out\Oint-Dev
echo To run: out\Oint-Dev\chrome.exe
echo To run tests: out\Oint-Dev\unit_tests
echo.
echo Build includes:
echo - Debug symbols
echo - DCHECK enabled
echo - Test binaries
echo ========================================
echo.
pause
