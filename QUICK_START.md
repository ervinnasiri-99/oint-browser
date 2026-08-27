# Oint Browser - Quick Start Guide

## 🚀 Build & Test Oint Browser on Windows

### Prerequisites

Before building, ensure you have:
- ✅ Visual Studio 2019/2022 installed
- ✅ Python 3.8+ installed
- ✅ depot_tools in PATH
- ✅ Chromium source code fetched

### Step 1: Setup Environment

```batch
# Add depot_tools to PATH (if not already)
set PATH=%PATH%;C:\path\to\depot_tools

# Navigate to Thorium directory
cd D:\Oint Browser\thorium
```

### Step 2: Choose Build Type

#### Option A: Production Build (Release)
```batch
# Run production build
build_oint.bat
```
**Output:** `out\Oint\chrome.exe`
**Time:** ~2-4 hours
**Use for:** Final testing, distribution

#### Option B: Development Build (Debug)
```batch
# Run development build
build_oint_dev.bat
```
**Output:** `out\Oint-Dev\chrome.exe`
**Time:** ~1-2 hours
**Use for:** Development, debugging

### Step 3: Run Tests

```batch
# Run comprehensive tests
test_oint.bat
```

### Step 4: Run Oint Browser

```batch
# Production build
out\Oint\chrome.exe

# Development build
out\Oint-Dev\chrome.exe
```

---

## 📋 Build Commands Reference

### Production Build

```batch
# Full production build
build_oint.bat

# Manual production build
gn gen out\Oint --args="target_os=\"win\" target_cpu=\"x64\" is_official_build=true is_debug=false"
ninja -C out\Oint chrome -j%NUMBER_OF_PROCESSORS%
```

### Development Build

```batch
# Full development build
build_oint_dev.bat

# Manual development build
gn gen out\Oint-Dev --args="target_os=\"win\" target_cpu=\"x64\" is_official_build=false is_debug=true symbol_level=1 dcheck_always_on=true"
ninja -C out\Oint-Dev chrome -j%NUMBER_OF_PROCESSORS%
```

### Testing

```batch
# Run all tests
test_oint.bat

# Run specific tests
out\Oint-Dev\unit_tests --gtest_filter="OintDesignSystem*"
out\Oint-Dev\unit_tests --gtest_filter="OintAccessibility*"
out\Oint-Dev\unit_tests --gtest_filter="OintAnimation*"
```

---

## 🔧 Troubleshooting

### Problem: GN not found
```
ERROR: depot_tools not found in PATH
```
**Fix:**
```batch
# Add depot_tools to PATH
set PATH=%PATH%;C:\path\to\depot_tools

# Or add permanently via System Properties > Environment Variables
```

### Problem: Build fails
```
ERROR: Build failed
```
**Fix:**
```batch
# Check disk space (need 100GB+)
# Run hooks
gclient runhooks

# Sync dependencies
gclient sync
```

### Problem: Out of memory
```
ERROR: Out of memory
```
**Fix:**
```batch
# Reduce parallel jobs
ninja -C out\Oint chrome -j4

# Close other applications
# Increase virtual memory
```

---

## 📊 Build Output

### Production Build (`out\Oint\`)
```
chrome.exe              # Main browser executable
chrome.dll              # Browser library
chrome_100_percent.pak  # Resources
v8_context_snapshot.bin # V8 snapshot
BUILD_SUMMARY.txt       # Build summary
```

### Development Build (`out\Oint-Dev\`)
```
chrome.exe              # Main browser executable
chrome.dll              # Browser library
unit_tests.exe          # Unit test binary
browser_tests.exe       # Browser test binary
```

---

## 🧪 Test Categories

### 1. Unit Tests
- Design system tests
- Accessibility tests
- Animation tests

### 2. Integration Tests
- Browser integration tests
- Window manager tests
- Profile service tests

### 3. Performance Tests
- Startup time
- Memory usage
- UI responsiveness

---

## 🚀 Running Oint Browser

### Production Mode
```batch
# Basic run
out\Oint\chrome.exe

# With logging
out\Oint\chrome.exe --enable-logging --v=1

# With remote debugging
out\Oint\chrome.exe --remote-debugging-port=9222
```

### Development Mode
```batch
# Basic run
out\Oint-Dev\chrome.exe

# With DCHECK enabled
out\Oint-Dev\chrome.exe --enable-logging --v=1

# With remote debugging
out\Oint-Dev\chrome.exe --remote-debugging-port=9222
```

---

## 📚 Documentation

For more details, see:
- **BUILD_WINDOWS.md** - Complete build guide
- **ARCHITECTURE.md** - System architecture
- **COMPLETE_SUMMARY.md** - Project summary

---

## 🎯 Quick Commands

```batch
# Build production
build_oint.bat

# Build development
build_oint_dev.bat

# Run tests
test_oint.bat

# Run browser
out\Oint\chrome.exe

# Run dev browser
out\Oint-Dev\chrome.exe
```

---

## ⏱️ Build Time Estimates

| Build Type | Time | Use Case |
|------------|------|----------|
| Production | 2-4 hours | Release, distribution |
| Development | 1-2 hours | Development, debugging |
| Incremental | 10-30 min | Code changes |

---

## 💡 Tips

1. **Use SSD** - Build times significantly faster
2. **16GB+ RAM** - Recommended for smooth builds
3. **Close other apps** - Free up CPU and memory
4. **Use `/MP` flag** - Enables multi-processor compilation
5. **Incremental builds** - Only rebuild changed files

---

*Quick Start: Oint Browser for Windows*
*Ready to build and test! 🚀*
