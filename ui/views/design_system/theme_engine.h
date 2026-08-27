// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_DESIGN_SYSTEM_THEME_ENGINE_H_
#define CHROME_BROWSER_UI_VIEWS_DESIGN_SYSTEM_THEME_ENGINE_H_

#include <memory>
#include <string>

#include "base/observer_list.h"
#include "base/observer_list_types.h"
#include "chrome/browser/ui/views/design_system/color_palette.h"

namespace oint {

// Theme mode options
enum class ThemeMode {
  kLight,
  kDark,
  kSystem,  // Follows OS theme
};

// Theme engine manages the current theme and notifies observers of changes
class ThemeEngine {
 public:
  class Observer : public base::CheckedObserver {
   public:
    virtual void OnThemeChanged(const ColorPalette& palette) = 0;
  };

  ThemeEngine();
  ~ThemeEngine();

  // Get the singleton instance
  static ThemeEngine* Get();

  // Get the current color palette
  const ColorPalette& GetPalette() const;

  // Get the current theme mode
  ThemeMode GetThemeMode() const;

  // Set the theme mode
  void SetThemeMode(ThemeMode mode);

  // Set a custom accent color
  void SetAccentColor(SkColor color);

  // Get the current accent color
  SkColor GetAccentColor() const;

  // Set workspace-specific theme
  void SetWorkspaceTheme(const std::string& workspace_id, ThemeMode mode);

  // Get workspace-specific theme
  ThemeMode GetWorkspaceTheme(const std::string& workspace_id) const;

  // Observer management
  void AddObserver(Observer* observer);
  void RemoveObserver(Observer* observer);

 private:
  // Update the current palette based on theme mode
  void UpdatePalette();

  // Notify observers of theme change
  void NotifyThemeChanged();

  // Current theme mode
  ThemeMode theme_mode_ = ThemeMode::kDark;

  // Current color palette
  std::unique_ptr<ColorPalette> current_palette_;

  // Custom accent color (optional)
  SkColor custom_accent_color_ = SK_ColorTRANSPARENT;

  // Workspace-specific themes
  std::map<std::string, ThemeMode> workspace_themes_;

  // Observer list
  base::ObserverList<Observer> observers_;

  // Singleton instance
  static ThemeEngine* instance_;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_DESIGN_SYSTEM_THEME_ENGINE_H_
