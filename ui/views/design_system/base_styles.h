// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_DESIGN_SYSTEM_BASE_STYLES_H_
#define CHROME_BROWSER_UI_VIEWS_DESIGN_SYSTEM_BASE_STYLES_H_

#include "third_party/skia/include/core/SkColor.h"
#include "ui/views/background.h"
#include "ui/views/border.h"
#include "ui/views/controls/button/button.h"
#include "ui/views/controls/textfield/textfield.h"

namespace oint {

// =============================================================================
// Button Styles
// =============================================================================

struct ButtonStyle {
  SkColor background;
  SkColor background_hover;
  SkColor background_pressed;
  SkColor foreground;
  SkColor border;
  int border_radius;
  int padding_horizontal;
  int padding_vertical;
  int font_size;
  int font_weight;
};

// Get default button style
ButtonStyle GetPrimaryButtonStyle();
ButtonStyle GetSecondaryButtonStyle();
ButtonStyle GetGhostButtonStyle();

// =============================================================================
// Input Styles
// =============================================================================

struct InputStyle {
  SkColor background;
  SkColor background_disabled;
  SkColor foreground;
  SkColor foreground_placeholder;
  SkColor border;
  SkColor border_focus;
  int border_radius;
  int padding_horizontal;
  int padding_vertical;
  int font_size;
};

// Get default input style
InputStyle GetTextInputStyle();
InputStyle GetSearchInputStyle();

// =============================================================================
// Panel Styles
// =============================================================================

struct PanelStyle {
  SkColor background;
  SkColor border;
  int border_radius;
  int padding;
  int elevation;
};

// Get default panel styles
PanelStyle GetCardStyle();
PanelStyle GetDialogStyle();
PanelStyle GetSidebarStyle();

// =============================================================================
// Tab Styles
// =============================================================================

struct TabStyle {
  SkColor background_active;
  SkColor background_inactive;
  SkColor background_hover;
  SkColor foreground_active;
  SkColor foreground_inactive;
  int height;
  int border_radius;
  int padding_horizontal;
};

// Get default tab style
TabStyle GetVerticalTabStyle();
TabStyle GetHorizontalTabStyle();

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_DESIGN_SYSTEM_BASE_STYLES_H_
