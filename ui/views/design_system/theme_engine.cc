// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/design_system/theme_engine.h"

#include "base/no_destructor.h"
#include "chrome/browser/ui/views/design_system/color_palette.h"

namespace oint {

// Static instance
ThemeEngine* ThemeEngine::instance_ = nullptr;

ThemeEngine::ThemeEngine() {
  instance_ = this;
  UpdatePalette();
}

ThemeEngine::~ThemeEngine() {
  instance_ = nullptr;
}

// Static getter
ThemeEngine* ThemeEngine::Get() {
  if (!instance_) {
    static base::NoDestructor<ThemeEngine> instance;
    instance_ = instance.get();
  }
  return instance_;
}

const ColorPalette& ThemeEngine::GetPalette() const {
  return *current_palette_;
}

ThemeMode ThemeEngine::GetThemeMode() const {
  return theme_mode_;
}

void ThemeEngine::SetThemeMode(ThemeMode mode) {
  if (theme_mode_ != mode) {
    theme_mode_ = mode;
    UpdatePalette();
    NotifyThemeChanged();
  }
}

void ThemeEngine::SetAccentColor(SkColor color) {
  if (custom_accent_color_ != color) {
    custom_accent_color_ = color;
    UpdatePalette();
    NotifyThemeChanged();
  }
}

SkColor ThemeEngine::GetAccentColor() const {
  if (custom_accent_color_ != SK_ColorTRANSPARENT) {
    return custom_accent_color_;
  }
  return current_palette_->accent;
}

void ThemeEngine::SetWorkspaceTheme(const std::string& workspace_id,
                                    ThemeMode mode) {
  workspace_themes_[workspace_id] = mode;
}

ThemeMode ThemeEngine::GetWorkspaceTheme(const std::string& workspace_id) const {
  auto it = workspace_themes_.find(workspace_id);
  if (it != workspace_themes_.end()) {
    return it->second;
  }
  return theme_mode_;
}

void ThemeEngine::AddObserver(Observer* observer) {
  observers_.AddObserver(observer);
}

void ThemeEngine::RemoveObserver(Observer* observer) {
  observers_.RemoveObserver(observer);
}

void ThemeEngine::UpdatePalette() {
  switch (theme_mode_) {
    case ThemeMode::kLight:
      current_palette_ = std::make_unique<ColorPalette>(
          ColorPalette::GetLightPalette());
      break;
    case ThemeMode::kDark:
    case ThemeMode::kSystem:
    default:
      current_palette_ = std::make_unique<ColorPalette>(
          ColorPalette::GetDarkPalette());
      break;
  }

  // Apply custom accent color if set
  if (custom_accent_color_ != SK_ColorTRANSPARENT) {
    current_palette_->accent = custom_accent_color_;
    // Derive hover and active states
    // Simple brightness adjustment for hover/active
    current_palette_->accent_hover = SkColorSetRGB(
        SkColorGetR(custom_accent_color_) + 10,
        SkColorGetG(custom_accent_color_) + 10,
        SkColorGetB(custom_accent_color_) + 10);
    current_palette_->accent_active = SkColorSetRGB(
        SkColorGetR(custom_accent_color_) - 10,
        SkColorGetG(custom_accent_color_) - 10,
        SkColorGetB(custom_accent_color_) - 10);
  }
}

void ThemeEngine::NotifyThemeChanged() {
  for (Observer& observer : observers_) {
    observer.OnThemeChanged(*current_palette_);
  }
}

}  // namespace oint
