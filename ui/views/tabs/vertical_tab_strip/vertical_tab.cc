// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/tabs/vertical_tab_strip/vertical_tab.h"

#include "chrome/browser/ui/views/design_system/base_styles.h"
#include "chrome/browser/ui/views/design_system/design_tokens.h"
#include "chrome/browser/ui/views/design_system/theme_engine.h"
#include "ui/base/interaction/element_identifier.h"
#include "ui/views/controls/button/md_text_button.h"
#include "ui/views/layout/box_layout.h"

namespace oint {

VerticalTab::VerticalTab() {
  SetIdentifier(kVerticalTabElementId);
  CreateLayout();
}

VerticalTab::~VerticalTab() = default;

void VerticalTab::SetTitle(const std::u16string& title) {
  title_ = title;
  title_label_->SetText(title);
  UpdateAppearance();
}

void VerticalTab::SetFavicon(const gfx::Image& favicon) {
  favicon_ = favicon;
  favicon_view_->SetImage(favicon);
  UpdateAppearance();
}

void VerticalTab::SetActive(bool active) {
  if (active_ != active) {
    active_ = active;
    UpdateAppearance();
  }
}

void VerticalTab::SetPinned(bool pinned) {
  if (pinned_ != pinned) {
    pinned_ = pinned;
    UpdateAppearance();
  }
}

void VerticalTab::SetLoading(bool loading) {
  if (loading_ != loading) {
    loading_ = loading;
    UpdateAppearance();
  }
}

void VerticalTab::SetAudioIndicator(bool playing) {
  if (audio_playing_ != playing) {
    audio_playing_ = playing;
    audio_indicator_->SetVisible(playing);
    UpdateAppearance();
  }
}

const std::u16string& VerticalTab::GetTitle() const {
  return title_;
}

bool VerticalTab::IsActive() const {
  return active_;
}

bool VerticalTab::IsPinned() const {
  return pinned_;
}

void VerticalTab::ButtonPressed(views::Button* sender, const ui::Event& event) {
  if (sender == close_button_) {
    CloseTab();
  } else if (sender == audio_indicator_) {
    // TODO: Toggle audio mute
  }
}

void VerticalTab::Layout() {
  views::View::Layout();
}

void VerticalTab::OnMouseEntered(const ui::MouseEvent& event) {
  hovered_ = true;
  UpdateAppearance();
}

void VerticalTab::OnMouseExited(const ui::MouseEvent& event) {
  hovered_ = false;
  UpdateAppearance();
}

void VerticalTab::CreateLayout() {
  SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kHorizontal,
      gfx::Insets(kSpacingSm),
      kSpacingSm));

  // Favicon
  favicon_view_ = AddChildView(std::make_unique<views::ImageView>());
  favicon_view_->SetIdentifier(kFaviconElementId);
  favicon_view_->SetImageSize(gfx::Size(16, 16));
  favicon_view_->SetPreferredSize(gfx::Size(16, 16));

  // Title
  title_label_ = AddChildView(std::make_unique<views::Label>());
  title_label_->SetIdentifier(kTitleElementId);
  title_label_->SetTextStyle(views::Label::Style::kPrimary);
  title_label_->SetFontList(
      gfx::FontList().DeriveWithSize(kFontSizeSm));
  title_label_->SetHorizontalAlignment(gfx::ALIGN_LEFT);
  title_label_->SetElideBehavior(gfx::ELIDE_TAIL);
  title_label_->SetMaximumWidth(150);

  // Audio indicator (hidden by default)
  audio_indicator_ = AddChildView(
      std::make_unique<views::Button>(this));
  audio_indicator_->SetIdentifier(kAudioIndicatorElementId);
  audio_indicator_->SetPreferredSize(gfx::Size(16, 16));
  audio_indicator_->SetVisible(false);
  audio_indicator_->SetTooltipText(u"Audio playing");
  audio_indicator_->SetBackground(views::CreateSolidBackground(SK_ColorTRANSPARENT));

  // Close button (shown on hover)
  close_button_ = AddChildView(
      std::make_unique<views::MdTextButton>(this, u"×"));
  close_button_->SetIdentifier(kCloseButtonElementId);
  close_button_->SetPreferredSize(gfx::Size(16, 16));
  close_button_->SetVisible(false);
  close_button_->SetTooltipText(u"Close tab");
  close_button_->SetBackground(views::CreateSolidBackground(SK_ColorTRANSPARENT));

  UpdateAppearance();
}

void VerticalTab::UpdateAppearance() {
  const auto& palette = ThemeEngine::Get()->GetPalette();

  // Set background color
  SkColor bg_color;
  if (active_) {
    bg_color = palette.tab_active;
  } else if (hovered_) {
    bg_color = palette.tab_hover;
  } else {
    bg_color = palette.tab_inactive;
  }
  SetBackground(views::CreateSolidBackground(bg_color));

  // Set text color
  SkColor text_color = active_ ? palette.foreground_primary
                               : palette.foreground_secondary;
  title_label_->SetEnabledTextColors(text_color);

  // Show/hide close button on hover
  close_button_->SetVisible(hovered_ && !pinned_);
}

void VerticalTab::ShowContextMenu(const ui::MouseEvent& event) {
  // TODO: Implement tab context menu
  // Should include:
  // - Close tab
  // - Duplicate tab
  // - Pin tab
  // - Mute tab
  // - Move to workspace
  // - etc.
}

void VerticalTab::CloseTab() {
  // TODO: Signal to parent to close this tab
  // This will be implemented when we integrate with the tab strip model
}

}  // namespace oint
