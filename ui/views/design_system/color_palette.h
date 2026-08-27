// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_DESIGN_SYSTEM_COLOR_PALETTE_H_
#define CHROME_BROWSER_UI_VIEWS_DESIGN_SYSTEM_COLOR_PALETTE_H_

#include "third_party/skia/include/core/SkColor.h"

namespace oint {

// Color role identifiers for dynamic color lookup
enum class ColorRole {
  kBackgroundPrimary,
  kBackgroundSecondary,
  kBackgroundTertiary,
  kBackgroundElevated,
  kForegroundPrimary,
  kForegroundSecondary,
  kForegroundTertiary,
  kForegroundDisabled,
  kAccent,
  kAccentHover,
  kAccentActive,
  kBorder,
  kBorderHover,
  kBorderFocus,
  kSuccess,
  kWarning,
  kError,
  kTabActive,
  kTabInactive,
  kTabHover,
};

// Color palette structure containing all theme colors
struct ColorPalette {
  ColorPalette();
  ~ColorPalette();

  // Get palette for specific theme
  static const ColorPalette& GetDarkPalette();
  static const ColorPalette& GetLightPalette();

  // Get color by role
  SkColor GetColor(ColorRole role) const;

  // Background colors
  SkColor background_primary;
  SkColor background_secondary;
  SkColor background_tertiary;
  SkColor background_elevated;

  // Foreground colors
  SkColor foreground_primary;
  SkColor foreground_secondary;
  SkColor foreground_tertiary;
  SkColor foreground_disabled;

  // Accent colors
  SkColor accent;
  SkColor accent_hover;
  SkColor accent_active;

  // Border colors
  SkColor border;
  SkColor border_hover;
  SkColor border_focus;

  // State colors
  SkColor success;
  SkColor warning;
  SkColor error;

  // Tab colors
  SkColor tab_active;
  SkColor tab_inactive;
  SkColor tab_hover;

  // Workspace colors
  SkColor workspace_personal;
  SkColor workspace_work;
  SkColor workspace_development;
  SkColor workspace_research;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_DESIGN_SYSTEM_COLOR_PALETTE_H_
