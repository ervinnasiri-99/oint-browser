// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/design_system/color_palette.h"

#include "chrome/browser/ui/views/design_system/design_tokens.h"

namespace oint {

// =============================================================================
// Dark Theme Palette (Default)
// =============================================================================

const ColorPalette& ColorPalette::GetDarkPalette() {
  static const ColorPalette kDarkPalette = {
      // Backgrounds
      .background_primary = kColorBackgroundPrimary,
      .background_secondary = kColorBackgroundSecondary,
      .background_tertiary = kColorBackgroundTertiary,
      .background_elevated = kColorBackgroundElevated,

      // Foregrounds
      .foreground_primary = kColorForegroundPrimary,
      .foreground_secondary = kColorForegroundSecondary,
      .foreground_tertiary = kColorForegroundTertiary,
      .foreground_disabled = kColorForegroundDisabled,

      // Accent
      .accent = kColorAccent,
      .accent_hover = kColorAccentHover,
      .accent_active = kColorAccentActive,

      // Borders
      .border = kColorBorder,
      .border_hover = kColorBorderHover,
      .border_focus = kColorBorderFocus,

      // States
      .success = kColorSuccess,
      .warning = kColorWarning,
      .error = kColorError,

      // Tabs
      .tab_active = kColorTabActive,
      .tab_inactive = kColorTabInactive,
      .tab_hover = kColorTabHover,

      // Workspaces
      .workspace_personal = kColorWorkspacePersonal,
      .workspace_work = kColorWorkspaceWork,
      .workspace_development = kColorWorkspaceDevelopment,
      .workspace_research = kColorWorkspaceResearch,
  };
  return kDarkPalette;
}

// =============================================================================
// Light Theme Palette
// =============================================================================

const ColorPalette& ColorPalette::GetLightPalette() {
  static const ColorPalette kLightPalette = {
      // Backgrounds
      .background_primary = SkColorSetRGB(0xFF, 0xFF, 0xFF),      // #FFFFFF
      .background_secondary = SkColorSetRGB(0xF5, 0xF5, 0xF5),   // #F5F5F5
      .background_tertiary = SkColorSetRGB(0xEB, 0xEB, 0xEB),    // #EBEBEB
      .background_elevated = SkColorSetRGB(0xFF, 0xFF, 0xFF),     // #FFFFFF

      // Foregrounds
      .foreground_primary = SkColorSetRGB(0x0F, 0x0F, 0x0F),     // #0F0F0F
      .foreground_secondary = SkColorSetRGB(0x60, 0x60, 0x60),   // #606060
      .foreground_tertiary = SkColorSetRGB(0x90, 0x90, 0x90),    // #909090
      .foreground_disabled = SkColorSetRGB(0xC0, 0xC0, 0xC0),    // #C0C0C0

      // Accent
      .accent = SkColorSetRGB(0x6C, 0x5C, 0xE7),                 // #6C5CE7
      .accent_hover = SkColorSetRGB(0x5A, 0x4B, 0xD6),           // #5A4BD6
      .accent_active = SkColorSetRGB(0x4A, 0x3B, 0xC6),          // #4A3BC6

      // Borders
      .border = SkColorSetRGB(0xE0, 0xE0, 0xE0),                 // #E0E0E0
      .border_hover = SkColorSetRGB(0xD0, 0xD0, 0xD0),           // #D0D0D0
      .border_focus = SkColorSetRGB(0x6C, 0x5C, 0xE7),           // #6C5CE7

      // States
      .success = SkColorSetRGB(0x00, 0xA8, 0x6B),                // #00A86B
      .warning = SkColorSetRGB(0xE6, 0xB8, 0x5E),                // #E6B85E
      .error = SkColorSetRGB(0xE0, 0x5B, 0x5B),                  // #E05B5B

      // Tabs
      .tab_active = SkColorSetRGB(0x6C, 0x5C, 0xE7),            // #6C5CE7
      .tab_inactive = SkColorSetRGB(0xF5, 0xF5, 0xF5),           // #F5F5F5
      .tab_hover = SkColorSetRGB(0xEB, 0xEB, 0xEB),              // #EBEBEB

      // Workspaces
      .workspace_personal = SkColorSetRGB(0x6C, 0x5C, 0xE7),    // #6C5CE7
      .workspace_work = SkColorSetRGB(0x00, 0x9B, 0x7D),        // #009B7D
      .workspace_development = SkColorSetRGB(0xE0, 0x69, 0x62),  // #E06962
      .workspace_research = SkColorSetRGB(0xE0, 0xBB, 0x5E),     // #E0BB5E
  };
  return kLightPalette;
}

// =============================================================================
// Color Palette Implementation
// =============================================================================

ColorPalette::ColorPalette() = default;

ColorPalette::~ColorPalette() = default;

SkColor ColorPalette::GetColor(ColorRole role) const {
  switch (role) {
    case ColorRole::kBackgroundPrimary:
      return background_primary;
    case ColorRole::kBackgroundSecondary:
      return background_secondary;
    case ColorRole::kBackgroundTertiary:
      return background_tertiary;
    case ColorRole::kBackgroundElevated:
      return background_elevated;
    case ColorRole::kForegroundPrimary:
      return foreground_primary;
    case ColorRole::kForegroundSecondary:
      return foreground_secondary;
    case ColorRole::kForegroundTertiary:
      return foreground_tertiary;
    case ColorRole::kForegroundDisabled:
      return foreground_disabled;
    case ColorRole::kAccent:
      return accent;
    case ColorRole::kAccentHover:
      return accent_hover;
    case ColorRole::kAccentActive:
      return accent_active;
    case ColorRole::kBorder:
      return border;
    case ColorRole::kBorderHover:
      return border_hover;
    case ColorRole::kBorderFocus:
      return border_focus;
    case ColorRole::kSuccess:
      return success;
    case ColorRole::kWarning:
      return warning;
    case ColorRole::kError:
      return error;
    case ColorRole::kTabActive:
      return tab_active;
    case ColorRole::kTabInactive:
      return tab_inactive;
    case ColorRole::kTabHover:
      return tab_hover;
    default:
      return foreground_primary;
  }
}

}  // namespace oint
