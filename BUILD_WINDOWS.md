# Oint Browser - Windows Build Guide

## Prerequisites

### Required Software

1. **Visual Studio 2019 or 2022**
   - With C++ desktop development workload
   - Windows 10 SDK

2. **Python 3.8+**
   - Required for build scripts

3. **Git**
   - For version control

4. **depot_tools**
   - Chromium's build toolchain
   - Download from: https://chromium.googlesource.com/chromium/tools/depot_tools.git

### System Requirements

- **OS:** Windows 10/11 (64-bit)
- **RAM:** 16GB minimum (32GB recommended)
- **Disk:** 100GB+ free space
- **CPU:** Multi-core processor (8+ cores recommended)

## Setup

### 1. Install depot_tools

```bash
# Clone depot_tools
git clone https://chromium.googlesource.com/chromium/tools/depot_tools.git

# Add to PATH
set PATH=%PATH%;C:\path\to\depot_tools

# Or add permanently via System Properties > Environment Variables
```

### 2. Fetch Chromium Source

```bash
# Create working directory
mkdir chromium
cd chromium

# Fetch source (this takes a while)
gclient
fetch --nohooks chromium
cd src
git checkout main
gclient runhooks
```

### 3. Apply Thorium Patches

```bash
# Clone Thorium
git clone https://github.com/Alex313031/thorium.git

# Copy Thorium modifications to Chromium source
xcopy /E /I thorium\src\* src\
```

## Building Oint Browser

### Option 1: Production Build

```batch
# Run production build script
build_oint.bat
```

This will:
1. Configure build with GN
2. Build Chrome browser
3. Build additional components
4. Create build summary

**Output:** `out\Oint\chrome.exe`

### Option 2: Development Build

```batch
# Run development build script
build_oint_dev.bat
```

This will:
1. Configure development build
2. Build with debug symbols
3. Build test components
4. Run unit tests

**Output:** `out\Oint-Dev\chrome.exe`

### Option 3: Manual Build

```batch
# Create output directory
mkdir out\Oint

# Configure build
gn gen out\Oint --args="target_os=\"win\" target_cpu=\"x64\" is_official_build=true is_debug=false"

# Build browser
ninja -C out\Oint chrome -j%NUMBER_OF_PROCESSORS%
```

## Build Configuration

### Production Build Args

```gn
target_os = "win"
target_cpu = "x64"
is_official_build = true
is_debug = false
enable_nacl = false
proprietary_codecs = true
ffmpeg_branding = "Chrome"
use_vaapi = true
enable_hevc_parser_and_hw_decoder = true
```

### Development Build Args

```gn
target_os = "win"
target_cpu = "x64"
is_official_build = false
is_debug = true
symbol_level = 1
enable_nacl = false
proprietary_codecs = true
ffmpeg_branding = "Chrome"
dcheck_always_on = true
```

## Testing

### Run Tests

```batch
# Run test script
test_oint.bat
```

### Run Specific Tests

```batch
# Run unit tests
out\Oint-Dev\unit_tests

# Run specific test suite
out\Oint-Dev\unit_tests --gtest_filter="OintDesignSystem*"

# Run browser tests
out\Oint-Dev\browser_tests
```

### Test Categories

1. **Unit Tests**
   - Design system tests
   - Accessibility tests
   - Animation tests

2. **Integration Tests**
   - Browser integration tests
   - Window manager tests
   - Profile service tests

3. **Performance Tests**
   - Startup time
   - Memory usage
   - UI responsiveness

## Troubleshooting

### Common Issues

#### 1. GN Not Found

```
ERROR: depot_tools not found in PATH
```

**Solution:** Add depot_tools to PATH

#### 2. Build Fails

```
ERROR: Build failed
```

**Solution:**
- Check disk space
- Verify Visual Studio installation
- Run `gclient runhooks`

#### 3. Missing Dependencies

```
ERROR: Missing dependency
```

**Solution:**
```bash
gclient runhooks
gclient sync
```

#### 4. Out of Memory

```
ERROR: Out of memory
```

**Solution:**
- Reduce parallel jobs: `ninja -C out\Oint chrome -j4`
- Close other applications
- Increase virtual memory

### Build Logs

Build logs are located in:
- `out\Oint\build.ninja.d`
- `out\Oint\.ninja_log`

## Build Output

### Production Build

```
out\Oint\
├── chrome.exe              # Main browser executable
├── chrome.dll              # Browser library
├── chrome_100_percent.pak  # Resources
├── v8_context_snapshot.bin # V8 snapshot
├── BUILD_SUMMARY.txt       # Build summary
└── ...                     # Other build artifacts
```

### Development Build

```
out\Oint-Dev\
├── chrome.exe              # Main browser executable
├── chrome.dll              # Browser library
├── unit_tests.exe          # Unit test binary
├── browser_tests.exe       # Browser test binary
└── ...                     # Other build artifacts
```

## Running Oint Browser

### Production Build

```batch
# Run browser
out\Oint\chrome.exe

# Run with debug flags
out\Oint\chrome.exe --enable-logging --v=1
```

### Development Build

```batch
# Run browser
out\Oint-Dev\chrome.exe

# Run with DCHECK enabled
out\Oint-Dev\chrome.exe --enable-logging --v=1

# Run with remote debugging
out\Oint-Dev\chrome.exe --remote-debugging-port=9222
```

## Performance Optimization

### Build Optimization

```gn
# Enable LTO
use_thin_lto = true
thin_lto_enable_optimizations = true

# Enable PGO
chrome_pgo_phase = 2

# Enable ICF
use_icf = true
```

### Runtime Optimization

```batch
# Run with GPU acceleration
out\Oint\chrome.exe --enable-gpu-rasterization

# Run with hardware acceleration
out\Oint\chrome.exe --enable-hardware-acceleration
```

## Next Steps

1. **UI Polish**
   - Complete all UI components
   - Add animations
   - Polish visual details

2. **Performance**
   - Optimize startup time
   - Reduce memory usage
   - Improve responsiveness

3. **Testing**
   - Expand test coverage
   - Add performance benchmarks
   - Implement UI automation

4. **Packaging**
   - Create installer
   - Add auto-update
   - Create portable version

## Support

For issues or questions:
- Check BUILD_WINDOWS.md
- Review ARCHITECTURE.md
- Check test results

---

*Build Guide: Oint Browser for Windows*
*Version: 1.0.0*
