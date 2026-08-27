// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/customization/customization_panel.h"

#include "chrome/browser/ui/views/design_system/base_styles.h"
#include "chrome/browser/ui/views/design_system/design_tokens.h"
#include "chrome/browser/ui/views/design_system/theme_engine.h"
#include "ui/base/interaction/element_identifier.h"
#include "ui/views/controls/button/md_text_button.h"
#include "ui/views/controls/label.h"
#include "ui/views/controls/slider.h"
#include "ui/views/controls/switch.h"
#include "ui/views/layout/box_layout.h"

namespace oint {

CustomizationPanel::CustomizationPanel() {
  SetIdentifier(kCustomizationPanelElementId);

  // Initialize default values
  default_values_["sidebar_width"] = "240";
  default_values_["tab_height"] = "36";
  default_values_["font_size"] = "14";
  default_values_["animations_enabled"] = "true";
  default_values_["compact_mode"] = "false";
  default_values_["show_tab_previews"] = "true";

  // Initialize with defaults
  option_values_ = default_values_;

  CreateLayout();
}

CustomizationPanel::~CustomizationPanel() = default;

void CustomizationPanel::ButtonPressed(views::Button* sender,
                                       const ui::Event& event) {
  if (sender == reset_button_) {
    ResetToDefaults();
  } else if (sender == export_button_) {
    // TODO: Show export dialog
  } else if (sender == import_button_) {
    // TODO: Show import dialog
  }
}

void CustomizationPanel::OnSliderValueChanged(views::Slider* sender,
                                               float value) {
  // TODO: Update option value from slider
}

void CustomizationPanel::Layout() {
  views::View::Layout();
}

void CustomizationPanel::SetActiveCategory(CustomizationCategory category) {
  if (current_category_ != category) {
    current_category_ = category;
    UpdatePanel();
  }
}

CustomizationCategory CustomizationPanel::GetActiveCategory() const {
  return current_category_;
}

std::vector<CustomizationOption> CustomizationPanel::GetOptions(
    CustomizationCategory category) const {
  std::vector<CustomizationOption> options;

  switch (category) {
    case CustomizationCategory::kAppearance:
      options.push_back({"dark_mode", u"Dark Mode",
                         u"Use dark theme", "toggle", "true", {}});
      options.push_back({"accent_color", u"Accent Color",
                         u"Primary accent color", "color", "#6C5CE7", {}});
      options.push_back({"show_bookmarks_bar", u"Show Bookmarks Bar",
                         u"Display bookmarks bar", "toggle", "true", {}});
      break;

    case CustomizationCategory::kLayout:
      options.push_back({"sidebar_width", u"Sidebar Width",
                         u"Width of the sidebar", "slider", "240", {}});
      options.push_back({"tab_height", u"Tab Height",
                         u"Height of tabs", "slider", "36", {}});
      options.push_back({"compact_mode", u"Compact Mode",
                         u"Use compact layout", "toggle", "false", {}});
      break;

    case CustomizationCategory::kColors:
      options.push_back({"background_color", u"Background Color",
                         u"Main background color", "color", "#0F0F0F", {}});
      options.push_back({"text_color", u"Text Color",
                         u"Primary text color", "color", "#FAFAFA", {}});
      break;

    case CustomizationCategory::kTypography:
      options.push_back({"font_size", u"Font Size",
                         u"Base font size", "slider", "14", {}});
      options.push_back({"font_family", u"Font Family",
                         u"UI font family", "select", "Inter",
                         {"Inter", "Roboto", "System"}});
      break;

    case CustomizationCategory::kAnimations:
      options.push_back({"animations_enabled", u"Enable Animations",
                         u"Show UI animations", "toggle", "true", {}});
      options.push_back({"animation_speed", u"Animation Speed",
                         u"Speed of animations", "slider", "1.0", {}});
      break;

    case CustomizationCategory::kAdvanced:
      options.push_back({"show_tab_previews", u"Tab Previews",
                         u"Show tab preview on hover", "toggle", "true", {}});
      options.push_back({"gpu_acceleration", u"GPU Acceleration",
                         u"Use GPU for rendering", "toggle", "true", {}});
      break;
  }

  return options;
}

void CustomizationPanel::SetOptionValue(const std::string& option_id,
                                        const std::string& value) {
  option_values_[option_id] = value;
  // TODO: Apply the setting change
}

std::string CustomizationPanel::GetOptionValue(
    const std::string& option_id) const {
  auto it = option_values_.find(option_id);
  if (it != option_values_.end()) {
    return it->second;
  }
  return "";
}

void CustomizationPanel::ResetToDefaults() {
  option_values_ = default_values_;
  UpdatePanel();
  // TODO: Apply all default settings
}

std::string CustomizationPanel::ExportSettings() const {
  // TODO: Serialize settings to JSON
  return "{}";
}

void CustomizationPanel::ImportSettings(const std::string& json) {
  // TODO: Deserialize settings from JSON
}

void CustomizationPanel::CreateLayout() {
  SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(kSpacingLg),
      kSpacingLg));

  // Title
  auto* title = AddChildView(std::make_unique<views::Label>(
      u"Customization"));
  title->SetTextStyle(views::Label::Style::kPrimary);
  title->SetFontList(
      gfx::FontList().DeriveWithWeight(kFontWeightBold));

  // Category tabs
  CreateCategoryTabs();

  // Content panel
  content_panel_ = AddChildView(std::make_unique<views::View>());
  content_panel_->SetIdentifier(kContentPanelElementId);
  content_panel_->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingMd));

  // Create all category panels
  CreateAppearancePanel();
  CreateLayoutPanel();
  CreateColorsPanel();
  CreateTypographyPanel();
  CreateAnimationsPanel();
  CreateAdvancedPanel();

  // Show initial panel
  UpdatePanel();

  // Bottom buttons
  auto* button_row = AddChildView(std::make_unique<views::View>());
  button_row->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kHorizontal,
      gfx::Insets(),
      kSpacingSm));

  reset_button_ = button_row->AddChildView(
      std::make_unique<views::MdTextButton>(this, u"Reset"));
  reset_button_->SetIdentifier(kResetButtonElementId);

  export_button_ = button_row->AddChildView(
      std::make_unique<views::MdTextButton>(this, u"Export"));
  export_button_->SetIdentifier(kExportButtonElementId);

  import_button_ = button_row->AddChildView(
      std::make_unique<views::MdTextButton>(this, u"Import"));
  import_button_->SetIdentifier(kImportButtonElementId);
}

void CustomizationPanel::CreateCategoryTabs() {
  category_tabs_ = AddChildView(std::make_unique<views::View>());
  category_tabs_->SetIdentifier(kCategoryTabsElementId);
  category_tabs_->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kHorizontal,
      gfx::Insets(),
      kSpacingSm));

  // TODO: Create category tab buttons
  // Appearance, Layout, Colors, Typography, Animations, Advanced
}

void CustomizationPanel::CreateAppearancePanel() {
  auto panel = std::make_unique<views::View>();
  panel->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingMd));

  // Dark mode toggle
  auto* dark_mode_row = panel->AddChildView(std::make_unique<views::View>());
  dark_mode_row->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kHorizontal,
      gfx::Insets(),
      kSpacingSm));

  dark_mode_row->AddChildView(std::make_unique<views::Label>(u"Dark Mode"));
  dark_mode_row->AddChildView(std::make_unique<views::Switch>());

  // Accent color selector
  auto* accent_row = panel->AddChildView(std::make_unique<views::View>());
  accent_row->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kHorizontal,
      gfx::Insets(),
      kSpacingSm));

  accent_row->AddChildView(
      std::make_unique<views::Label>(u"Accent Color"));
  // TODO: Add color picker

  category_panels_[CustomizationCategory::kAppearance] = std::move(panel);
}

void CustomizationPanel::CreateLayoutPanel() {
  auto panel = std::make_unique<views::View>();
  panel->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingMd));

  // Sidebar width slider
  auto* sidebar_row = panel->AddChildView(std::make_unique<views::View>());
  sidebar_row->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kHorizontal,
      gfx::Insets(),
      kSpacingSm));

  sidebar_row->AddChildView(
      std::make_unique<views::Label>(u"Sidebar Width"));
  auto* sidebar_slider = sidebar_row->AddChildView(
      std::make_unique<views::Slider>(this));
  sidebar_slider->SetValue(0.5f);  // 240px default

  // Tab height slider
  auto* tab_row = panel->AddChildView(std::make_unique<views::View>());
  tab_row->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kHorizontal,
      gfx::Insets(),
      kSpacingSm));

  tab_row->AddChildView(std::make_unique<views::Label>(u"Tab Height"));
  auto* tab_slider = tab_row->AddChildView(
      std::make_unique<views::Slider>(this));
  tab_slider->SetValue(0.5f);  // 36px default

  category_panels_[CustomizationCategory::kLayout] = std::move(panel);
}

void CustomizationPanel::CreateColorsPanel() {
  auto panel = std::make_unique<views::View>();
  panel->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingMd));

  // TODO: Add color customization options
  // Background color, text color, border color, etc.

  category_panels_[CustomizationCategory::kColors] = std::move(panel);
}

void CustomizationPanel::CreateTypographyPanel() {
  auto panel = std::make_unique<views::View>();
  panel->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingMd));

  // TODO: Add typography options
  // Font size, font family, line height, etc.

  category_panels_[CustomizationCategory::kTypography] = std::move(panel);
}

void CustomizationPanel::CreateAnimationsPanel() {
  auto panel = std::make_unique<views::View>();
  panel->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingMd));

  // TODO: Add animation options
  // Enable/disable animations, animation speed, etc.

  category_panels_[CustomizationCategory::kAnimations] = std::move(panel);
}

void CustomizationPanel::CreateAdvancedPanel() {
  auto panel = std::make_unique<views::View>();
  panel->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingMd));

  // TODO: Add advanced options
  // Tab previews, GPU acceleration, etc.

  category_panels_[CustomizationCategory::kAdvanced] = std::move(panel);
}

void CustomizationPanel::UpdatePanel() {
  // Clear current content
  for (auto* child : content_panel_->children()) {
    content_panel_->RemoveChildView(child);
  }

  // Show selected category panel
  auto it = category_panels_.find(current_category_);
  if (it != category_panels_.end()) {
    content_panel_->AddChildView(it->second.release());
  }
}

}  // namespace oint
