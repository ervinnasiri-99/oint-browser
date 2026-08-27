// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_CUSTOMIZATION_CUSTOMIZATION_PANEL_H_
#define CHROME_BROWSER_UI_VIEWS_CUSTOMIZATION_CUSTOMIZATION_PANEL_H_

#include <memory>
#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "ui/views/controls/button/button.h"
#include "ui/views/controls/color_selector_view.h"
#include "ui/views/controls/slider.h"
#include "ui/views/view.h"

namespace oint {

// Customization category
enum class CustomizationCategory {
  kAppearance,
  kLayout,
  kColors,
  kTypography,
  kAnimations,
  kAdvanced,
};

// Customization option
struct CustomizationOption {
  std::string id;
  std::u16string name;
  std::u16string description;
  std::string type;  // "toggle", "slider", "color", "select"
  std::string value;
  std::vector<std::string> options;  // For select type
};

// Customization panel for browser personalization
class CustomizationPanel : public views::View,
                           public views::ButtonListener,
                           public views::SliderListener {
 public:
  CustomizationPanel();
  ~CustomizationPanel() override;

  // views::ButtonListener
  void ButtonPressed(views::Button* sender, const ui::Event& event) override;

  // views::SliderListener
  void OnSliderValueChanged(views::Slider* sender, float value) override;

  // views::View
  void Layout() override;

  // Set active category
  void SetActiveCategory(CustomizationCategory category);

  // Get active category
  CustomizationCategory GetActiveCategory() const;

  // Get customization options for category
  std::vector<CustomizationOption> GetOptions(
      CustomizationCategory category) const;

  // Set option value
  void SetOptionValue(const std::string& option_id,
                      const std::string& value);

  // Get option value
  std::string GetOptionValue(const std::string& option_id) const;

  // Reset to defaults
  void ResetToDefaults();

  // Export customization settings
  std::string ExportSettings() const;

  // Import customization settings
  void ImportSettings(const std::string& json);

 private:
  void CreateLayout();
  void CreateCategoryTabs();
  void CreateAppearancePanel();
  void CreateLayoutPanel();
  void CreateColorsPanel();
  void CreateTypographyPanel();
  void CreateAnimationsPanel();
  void CreateAdvancedPanel();
  void UpdatePanel();

  // UI elements
  raw_ptr<views::View> category_tabs_ = nullptr;
  raw_ptr<views::View> content_panel_ = nullptr;
  raw_ptr<views::Button> reset_button_ = nullptr;
  raw_ptr<views::Button> export_button_ = nullptr;
  raw_ptr<views::Button> import_button_ = nullptr;

  // Category panels
  std::map<CustomizationCategory, raw_ptr<views::View>> category_panels_;

  // Current category
  CustomizationCategory current_category_ = CustomizationCategory::kAppearance;

  // Customization state
  std::map<std::string, std::string> option_values_;

  // Default values
  std::map<std::string, std::string> default_values_;

  // Element identifiers
  static constexpr int kCategoryTabsElementId = 8001;
  static constexpr int kContentPanelElementId = 8002;
  static constexpr int kResetButtonElementId = 8003;
  static constexpr int kExportButtonElementId = 8004;
  static constexpr int kImportButtonElementId = 8005;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_CUSTOMIZATION_CUSTOMIZATION_PANEL_H_
