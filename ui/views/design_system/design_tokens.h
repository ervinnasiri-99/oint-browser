// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_DESIGN_SYSTEM_DESIGN_TOKENS_H_
#define CHROME_BROWSER_UI_VIEWS_DESIGN_SYSTEM_DESIGN_TOKENS_H_

#include "third_party/skia/include/core/SkColor.h"

namespace oint {

// Design token system for Oint Browser
// Provides semantic color, spacing, and typography tokens

// =============================================================================
// Color Tokens
// =============================================================================

// Background colors
constexpr SkColor kColorBackgroundPrimary = SkColorSetRGB(0x0F, 0x0F, 0x0F);    // #0F0F0F - Main background
constexpr SkColor kColorBackgroundSecondary = SkColorSetRGB(0x1A, 0x1A, 0x1A);  // #1A1A1A - Secondary background
constexpr SkColor kColorBackgroundTertiary = SkColorSetRGB(0x25, 0x25, 0x25);   // #252525 - Tertiary background
constexpr SkColor kColorBackgroundElevated = SkColorSetRGB(0x2D, 0x2D, 0x2D);  // #2D2D2D - Elevated surfaces

// Foreground colors
constexpr SkColor kColorForegroundPrimary = SkColorSetRGB(0xFA, 0xFA, 0xFA);    // #FAFAFA - Primary text
constexpr SkColor kColorForegroundSecondary = SkColorSetRGB(0xA0, 0xA0, 0xA0);  // #A0A0A0 - Secondary text
constexpr SkColor kColorForegroundTertiary = SkColorSetRGB(0x70, 0x70, 0x70);   // #707070 - Tertiary text
constexpr SkColor kColorForegroundDisabled = SkColorSetRGB(0x50, 0x50, 0x50);  // #505050 - Disabled text

// Accent colors
constexpr SkColor kColorAccent = SkColorSetRGB(0x6C, 0x5C, 0xE7);             // #6C5CE7 - Primary accent
constexpr SkColor kColorAccentHover = SkColorSetRGB(0x7D, 0x6E, 0xF0);        // #7D6EF0 - Accent hover
constexpr SkColor kColorAccentActive = SkColorSetRGB(0x5A, 0x4B, 0xD6);       // #5A4BD6 - Accent active

// Border colors
constexpr SkColor kColorBorder = SkColorSetRGB(0x33, 0x33, 0x33);             // #333333 - Default border
constexpr SkColor kColorBorderHover = SkColorSetRGB(0x44, 0x44, 0x44);        // #444444 - Border hover
constexpr SkColor kColorBorderFocus = SkColorSetRGB(0x6C, 0x5C, 0xE7);       // #6C5CE7 - Focus border

// State colors
constexpr SkColor kColorSuccess = SkColorSetRGB(0x00, 0xD2, 0x7A);            // #00D27A - Success
constexpr SkColor kColorWarning = SkColorSetRGB(0xFD, 0xCB, 0x6E);           // #FDCB6E - Warning
constexpr SkColor kColorError = SkColorSetRGB(0xFF, 0x6B, 0x6B);             // #FF6B6B - Error

// Tab colors
constexpr SkColor kColorTabActive = SkColorSetRGB(0x6C, 0x5C, 0xE7);         // #6C5CE7 - Active tab
constexpr SkColor kColorTabInactive = SkColorSetRGB(0x1A, 0x1A, 0x1A);      // #1A1A1A - Inactive tab
constexpr SkColor kColorTabHover = SkColorSetRGB(0x25, 0x25, 0x25);         // #252525 - Tab hover

// Workspace colors
constexpr SkColor kColorWorkspacePersonal = SkColorSetRGB(0x6C, 0x5C, 0xE7); // #6C5CE7 - Personal
constexpr SkColor kColorWorkspaceWork = SkColorSetRGB(0x00, 0xB8, 0x94);     // #00B894 - Work
constexpr SkColor kColorWorkspaceDevelopment = SkColorSetRGB(0xFD, 0x79, 0x72); // #FD7972 - Development
constexpr SkColor kColorWorkspaceResearch = SkColorSetRGB(0xFD, 0xCB, 0x6E); // #FDCB6E - Research

// =============================================================================
// Spacing Tokens
// =============================================================================

constexpr int kSpacingUnit = 4;       // Base unit (4px)
constexpr int kSpacingXxs = 2;        // 2px
constexpr int kSpacingXs = 4;         // 4px
constexpr int kSpacingSm = 8;         // 8px
constexpr int kSpacingMd = 12;        // 12px
constexpr int kSpacingLg = 16;        // 16px
constexpr int kSpacingXl = 24;        // 24px
constexpr int kSpacingXxl = 32;       // 32px
constexpr int kSpacingXxxl = 48;      // 48px

// =============================================================================
// Border Radius Tokens
// =============================================================================

constexpr int kBorderRadiusNone = 0;
constexpr int kBorderRadiusSm = 4;    // 4px - Small elements
constexpr int kBorderRadiusMd = 8;    // 8px - Medium elements
constexpr int kBorderRadiusLg = 12;   // 12px - Large elements
constexpr int kBorderRadiusXl = 16;   // 16px - XL elements
constexpr int kBorderRadiusFull = 9999; // Full circle/pill

// =============================================================================
// Typography Tokens
// =============================================================================

// Font families
constexpr const char kFontFamilyPrimary[] = "Inter, -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif";
constexpr const char kFontFamilyMonospace[] = "'JetBrains Mono', 'Fira Code', 'SF Mono', Consolas, monospace";

// Font sizes (in pixels)
constexpr int kFontSizeXs = 11;
constexpr int kFontSizeSm = 12;
constexpr int kFontSizeMd = 14;
constexpr int kFontSizeLg = 16;
constexpr int kFontSizeXl = 20;
constexpr int kFontSizeXxl = 24;
constexpr int kFontSizeXxxl = 32;

// Font weights
constexpr int kFontWeightNormal = 400;
constexpr int kFontWeightMedium = 500;
constexpr int kFontWeightSemibold = 600;
constexpr int kFontWeightBold = 700;

// Line heights
constexpr float kLineHeightTight = 1.2f;
constexpr float kLineHeightNormal = 1.5f;
constexpr float kLineHeightRelaxed = 1.75f;

// =============================================================================
// Elevation Tokens
// =============================================================================

// Shadow definitions for elevation
constexpr int kElevationNone = 0;
constexpr int kElevationSm = 1;
constexpr int kElevationMd = 2;
constexpr int kElevationLg = 4;
constexpr int kElevationXl = 8;

// =============================================================================
// Animation Tokens
// =============================================================================

constexpr int kAnimationDurationFast = 100;    // 100ms
constexpr int kAnimationDurationNormal = 200;  // 200ms
constexpr int kAnimationDurationSlow = 300;    // 300ms

// =============================================================================
// Component Tokens
// =============================================================================

// Sidebar
constexpr int kSidebarWidthCollapsed = 48;
constexpr int kSidebarWidthExpanded = 240;
constexpr int kSidebarWidthMax = 320;

// Tab
constexpr int kTabHeight = 36;
constexpr int kTabHeightCompact = 28;
constexpr int kTabHeightMinimal = 24;
constexpr int kTabWidthMin = 60;
constexpr int kTabWidthMax = 240;

// Toolbar
constexpr int kToolbarHeight = 48;
constexpr int kToolbarHeightCompact = 40;

// Command Palette
constexpr int kCommandPaletteWidth = 560;
constexpr int kCommandPaletteMaxHeight = 400;

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_DESIGN_SYSTEM_DESIGN_TOKENS_H_
