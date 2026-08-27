// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/design_system/base_styles.h"

#include "chrome/browser/ui/views/design_system/design_tokens.h"
#include "chrome/browser/ui/views/design_system/theme_engine.h"

namespace oint {

// =============================================================================
// Helper Functions
// =============================================================================

namespace {

// Get current palette from theme engine
const ColorPalette& GetPalette() {
  return ThemeEngine::Get()->GetPalette();
}

}  // namespace

// =============================================================================
// Button Styles
// =============================================================================

ButtonStyle GetPrimaryButtonStyle() {
  return {
      .background = GetPalette().accent,
      .background_hover = GetPalette().accent_hover,
      .background_pressed = GetPalette().accent_active,
      .foreground = kColorForegroundPrimary,
      .border = SK_ColorTRANSPARENT,
      .border_radius = kBorderRadiusMd,
      .padding_horizontal = kSpacingLg,
      .padding_vertical = kSpacingSm,
      .font_size = kFontSizeMd,
      .font_weight = kFontWeightMedium,
  };
}

ButtonStyle GetSecondaryButtonStyle() {
  return {
      .background = SK_ColorTRANSPARENT,
      .background_hover = GetPalette().background_tertiary,
      .background_pressed = GetPalette().background_elevated,
      .foreground = GetPalette().foreground_primary,
      .border = GetPalette().border,
      .border_radius = kBorderRadiusMd,
      .padding_horizontal = kSpacingLg,
      .padding_vertical = kSpacingSm,
      .font_size = kFontSizeMd,
      .font_weight = kFontWeightMedium,
  };
}

ButtonStyle GetGhostButtonStyle() {
  return {
      .background = SK_ColorTRANSPARENT,
      .background_hover = GetPalette().background_tertiary,
      .background_pressed = GetPalette().background_elevated,
      .foreground = GetPalette().foreground_secondary,
      .border = SK_ColorTRANSPARENT,
      .border_radius = kBorderRadiusMd,
      .padding_horizontal = kSpacingMd,
      .padding_vertical = kSpacingSm,
      .font_size = kFontSizeMd,
      .font_weight = kFontWeightNormal,
  };
}

// =============================================================================
// Input Styles
// =============================================================================

InputStyle GetTextInputStyle() {
  return {
      .background = GetPalette().background_secondary,
      .background_disabled = GetPalette().background_tertiary,
      .foreground = GetPalette().foreground_primary,
      .foreground_placeholder = GetPalette().foreground_tertiary,
      .border = GetPalette().border,
      .border_focus = GetPalette().accent,
      .border_radius = kBorderRadiusMd,
      .padding_horizontal = kSpacingMd,
      .padding_vertical = kSpacingSm,
      .font_size = kFontSizeMd,
  };
}

InputStyle GetSearchInputStyle() {
  return {
      .background = GetPalette().background_tertiary,
      .background_disabled = GetPalette().background_elevated,
      .foreground = GetPalette().foreground_primary,
      .foreground_placeholder = GetPalette().foreground_secondary,
      .border = SK_ColorTRANSPARENT,
      .border_focus = GetPalette().accent,
      .border_radius = kBorderRadiusFull,
      .padding_horizontal = kSpacingLg,
      .padding_vertical = kSpacingSm,
      .font_size = kFontSizeMd,
  };
}

// =============================================================================
// Panel Styles
// =============================================================================

PanelStyle GetCardStyle() {
  return {
      .background = GetPalette().background_elevated,
      .border = GetPalette().border,
      .border_radius = kBorderRadiusLg,
      .padding = kSpacingLg,
      .elevation = kElevationSm,
  };
}

PanelStyle GetDialogStyle() {
  return {
      .background = GetPalette().background_elevated,
      .border = GetPalette().border,
      .border_radius = kBorderRadiusXl,
      .padding = kSpacingXl,
      .elevation = kElevationLg,
  };
}

PanelStyle GetSidebarStyle() {
  return {
      .background = GetPalette().background_secondary,
      .border = GetPalette().border,
      .border_radius = kBorderRadiusNone,
      .padding = kSpacingSm,
      .elevation = kElevationNone,
  };
}

// =============================================================================
// Tab Styles
// =============================================================================

TabStyle GetVerticalTabStyle() {
  return {
      .background_active = GetPalette().tab_active,
      .background_inactive = GetPalette().tab_inactive,
      .background_hover = GetPalette().tab_hover,
      .foreground_active = kColorForegroundPrimary,
      .foreground_inactive = GetPalette().foreground_secondary,
      .height = kTabHeight,
      .border_radius = kBorderRadiusMd,
      .padding_horizontal = kSpacingMd,
  };
}

TabStyle GetHorizontalTabStyle() {
  return {
      .background_active = GetPalette().tab_active,
      .background_inactive = GetPalette().tab_inactive,
      .background_hover = GetPalette().tab_hover,
      .foreground_active = kColorForegroundPrimary,
      .foreground_inactive = GetPalette().foreground_secondary,
      .height = kTabHeight,
      .border_radius = kBorderRadiusMd,
      .padding_horizontal = kSpacingLg,
  };
}

}  // namespace oint
