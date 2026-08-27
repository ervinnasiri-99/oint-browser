@echo off
REM Push Oint Browser to GitHub
REM Run this script after creating a new repository on GitHub

echo ========================================
echo Oint Browser - Push to GitHub
echo ========================================
echo.

REM Check if gh CLI is installed
where gh >nul 2>&1
if %errorlevel% neq 0 (
    echo GitHub CLI not found!
    echo.
    echo Option 1: Install GitHub CLI
    echo   winget install GitHub.cli
    echo.
    echo Option 2: Create repo manually at https://github.com/new
    echo   Then run: git remote add oint https://github.com/YOUR_USERNAME/oint-browser.git
    echo.
    pause
    exit /b 1
)

echo [1/3] Creating GitHub repository...
echo.

REM Create repository using GitHub CLI
gh repo create oint-browser --public --source=. --remote=oint --push --description "Oint Browser - Next-generation productivity browser built on Thorium"

if %errorlevel% neq 0 (
    echo.
    echo ERROR: Failed to create repository
    echo Make sure you're logged in: gh auth login
    pause
    exit /b 1
)

echo [2/3] Repository created successfully!
echo.

echo [3/3] Setting up GitHub Actions...
echo.

REM The workflows are already in .github/workflows/
echo GitHub Actions workflows are ready:
echo   - build-demo.yml (Fast demo build)
echo   - build-windows.yml (Full Chromium build)
echo.

echo ========================================
echo SUCCESS!
echo.
echo Your repository is now on GitHub!
echo.
echo Next steps:
echo   1. Go to your repository on GitHub
echo   2. Actions tab will show running workflows
echo   3. Wait for build to complete
echo   4. Download artifacts from Actions
echo.
echo Repository URL:
gh repo view --json url -q .url
echo ========================================
echo.
pause
