// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/identity/startup_screen.h"

#include "chrome/browser/ui/views/design_system/base_styles.h"
#include "chrome/browser/ui/views/design_system/design_tokens.h"
#include "chrome/browser/ui/views/design_system/theme_engine.h"
#include "chrome/browser/ui/views/identity/browser_identity.h"
#include "ui/base/interaction/element_identifier.h"
#include "ui/views/controls/label.h"
#include "ui/views/layout/box_layout.h"
#include "ui/views/layout/fill_layout.h"
#include "ui/views/layout/table_layout.h"

namespace oint {

StartupScreen::StartupScreen() {
  SetIdentifier(kStartupScreenElementId);
  CreateLayout();
}

StartupScreen::~StartupScreen() = default;

void StartupScreen::Layout() {
  views::View::Layout();
}

void StartupScreen::ButtonPressed(views::Button* sender,
                                  const ui::Event& event) {
  if (sender == get_started_button_) {
    // TODO: Save preferences and close startup screen
    // For now, just hide the view
    SetVisible(false);
  }
}

void StartupScreen::OnComboboxChanged(views::Combobox* combobox) {
  if (combobox == theme_combobox_) {
    selected_theme_ = combobox->GetSelectedIndex();
    ApplyTheme(selected_theme_);
  } else if (combobox == layout_combobox_) {
    selected_layout_ = combobox->GetSelectedIndex();
    ApplyLayoutStyle(selected_layout_);
  }
}

void StartupScreen::CreateLayout() {
  SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(kSpacingXxl),
      kSpacingLg));

  // Title
  title_label_ = AddChildView(std::make_unique<views::Label>(
      BrowserIdentity::GetBrowserName()));
  title_label_->SetTextStyle(views::Label::Style::kPrimary);
  title_label_->SetFontList(
      gfx::FontList().DeriveWithWeight(kFontWeightBold));
  title_label_->SetHorizontalAlignment(gfx::ALIGN_LEFT);

  // Subtitle
  subtitle_label_ = AddChildView(std::make_unique<views::Label>(
      BrowserIdentity::GetDescription()));
  subtitle_label_->SetTextStyle(views::Label::Style::kSecondary);
  subtitle_label_->SetFontList(
      gfx::FontList().DeriveWithSize(kFontSizeLg));
  subtitle_label_->SetHorizontalAlignment(gfx::ALIGN_LEFT);

  // Add spacing
  auto* spacer1 = AddChildView(std::make_unique<views::View>());
  spacer1->SetPreferredSize(gfx::Size(0, kSpacingXl));

  // Theme selector
  layout_label_ = AddChildView(std::make_unique<views::Label>(u"Theme:"));
  layout_label_->SetTextStyle(views::Label::Style::kSecondary);
  layout_label_->SetFontList(
      gfx::FontList().DeriveWithSize(kFontSizeMd));
  layout_label_->SetHorizontalAlignment(gfx::ALIGN_LEFT);

  // TODO: Create proper combobox with theme options
  // For now, create a simple placeholder
  auto* theme_container = AddChildView(std::make_unique<views::View>());
  theme_container->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kHorizontal,
      gfx::Insets(),
      kSpacingSm));

  // Add spacing
  auto* spacer2 = AddChildView(std::make_unique<views::View>());
  spacer2->SetPreferredSize(gfx::Size(0, kSpacingXl));

  // Layout selector
  layout_label_ = AddChildView(std::make_unique<views::Label>(u"Tab Layout:"));
  layout_label_->SetTextStyle(views::Label::Style::kSecondary);
  layout_label_->SetFontList(
      gfx::FontList().DeriveWithSize(kFontSizeMd));
  layout_label_->SetHorizontalAlignment(gfx::ALIGN_LEFT);

  // TODO: Create proper combobox with layout options

  // Add spacing
  auto* spacer3 = AddChildView(std::make_unique<views::View>());
  spacer3->SetPreferredSize(gfx::Size(0, kSpacingXxl));

  // Get Started button
  auto button_style = GetPrimaryButtonStyle();
  get_started_button_ = AddChildView(std::make_unique<views::Button>(
      this, u"Get Started"));
  get_started_button_->SetPreferredSize(gfx::Size(200, 48));
  get_started_button_->SetBackground(views::CreateSolidBackground(
      button_style.background));
  get_started_button_->SetBorder(views::CreateSolidSidedBorder(
      0, 0, 0, 0, button_style.border));
  get_started_button_->SetEnabledTextColors(button_style.foreground);

  // Copyright at bottom
  auto* copyright_label = AddChildView(std::make_unique<views::Label>(
      BrowserIdentity::GetCopyright()));
  copyright_label->SetTextStyle(views::Label::Style::kTertiary);
  copyright_label->SetFontList(
      gfx::FontList().DeriveWithSize(kFontSizeSm));
  copyright_label->SetHorizontalAlignment(gfx::ALIGN_LEFT);
}

void StartupScreen::ApplyTheme(int theme_index) {
  ThemeMode mode;
  switch (theme_index) {
    case 0:
      mode = ThemeMode::kDark;
      break;
    case 1:
      mode = ThemeMode::kLight;
      break;
    case 2:
    default:
      mode = ThemeMode::kSystem;
      break;
  }
  ThemeEngine::Get()->SetThemeMode(mode);
}

void StartupScreen::ApplyLayoutStyle(int style_index) {
  // TODO: Store layout preference
  // This will be used when the main browser UI is created
}

}  // namespace oint
