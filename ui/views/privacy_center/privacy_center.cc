// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/privacy_center/privacy_center.h"

#include "chrome/browser/ui/views/design_system/base_styles.h"
#include "chrome/browser/ui/views/design_system/design_tokens.h"
#include "chrome/browser/ui/views/design_system/theme_engine.h"
#include "ui/base/interaction/element_identifier.h"
#include "ui/views/controls/button/md_text_button.h"
#include "ui/views/controls/label.h"
#include "ui/views/controls/switch.h"
#include "ui/views/layout/box_layout.h"

namespace oint {

PrivacyCenter::PrivacyCenter() {
  SetIdentifier(kPrivacyCenterElementId);

  // Initialize default tracker categories
  TrackerCategory analytics;
  analytics.id = "analytics";
  analytics.name = u"Analytics Trackers";
  analytics.description = u"Website analytics and statistics";
  analytics.blocked = true;
  tracker_categories_.push_back(analytics);

  TrackerCategory advertising;
  advertising.id = "advertising";
  advertising.name = u"Advertising Trackers";
  advertising.description = u"Ad networks and targeting";
  advertising.blocked = true;
  tracker_categories_.push_back(advertising);

  TrackerCategory social;
  social.id = "social";
  social.name = u"Social Media Trackers";
  social.description = u"Social media widgets and buttons";
  social.blocked = false;
  tracker_categories_.push_back(social);

  TrackerCategory fingerprinting;
  fingerprinting.id = "fingerprinting";
  fingerprinting.name = u"Fingerprinting";
  fingerprinting.description = u"Browser fingerprinting attempts";
  fingerprinting.blocked = true;
  tracker_categories_.push_back(fingerprinting);

  TrackerCategory cryptomining;
  cryptomining.id = "cryptomining";
  cryptomining.name = u"Cryptomining";
  cryptomining.description = u"Cryptocurrency mining scripts";
  cryptomining.blocked = true;
  tracker_categories_.push_back(cryptomining);

  CreateLayout();
}

PrivacyCenter::~PrivacyCenter() = default;

void PrivacyCenter::ButtonPressed(views::Button* sender,
                                  const ui::Event& event) {
  if (sender == clear_data_button_) {
    ClearBrowsingData(true, true, false);
  }
}

void PrivacyCenter::OnComboboxChanged(views::Combobox* combobox) {
  if (combobox == mode_combobox_) {
    int index = combobox->GetSelectedIndex();
    PrivacyMode mode = static_cast<PrivacyMode>(index);
    SetPrivacyMode(mode);
  }
}

void PrivacyCenter::OnSwitchChanged(views::Switch* sender) {
  // Find which tracker category switch was toggled
  // TODO: Match sender to tracker category and update state
}

void PrivacyCenter::Layout() {
  views::View::Layout();
}

void PrivacyCenter::SetPrivacyMode(PrivacyMode mode) {
  if (current_mode_ != mode) {
    current_mode_ = mode;
    ApplyPrivacyMode(mode);
    UpdateTrackerList();
  }
}

PrivacyMode PrivacyCenter::GetPrivacyMode() const {
  return current_mode_;
}

std::vector<TrackerCategory> PrivacyCenter::GetTrackerCategories() const {
  return tracker_categories_;
}

std::vector<SitePermission> PrivacyCenter::GetSitePermissions() const {
  return site_permissions_;
}

void PrivacyCenter::SetTrackerCategoryBlocked(const std::string& category_id,
                                              bool blocked) {
  for (auto& category : tracker_categories_) {
    if (category.id == category_id) {
      category.blocked = blocked;
      UpdateTrackerList();
      break;
    }
  }
}

void PrivacyCenter::ClearBrowsingData(bool cookies,
                                      bool cache,
                                      bool history) {
  // TODO: Implement browsing data clearing
  // This should call into the browser's data clearing API
}

int PrivacyCenter::GetTrackersBlockedCount() const {
  return trackers_blocked_;
}

int PrivacyCenter::GetCookiesBlockedCount() const {
  return cookies_blocked_;
}

int PrivacyCenter::GetFingerprintsBlockedCount() const {
  return fingerprints_blocked_;
}

void PrivacyCenter::CreateLayout() {
  SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(kSpacingLg),
      kSpacingLg));

  // Title
  title_label_ = AddChildView(std::make_unique<views::Label>(
      u"Privacy Center"));
  title_label_->SetIdentifier(kTitleElementId);
  title_label_->SetTextStyle(views::Label::Style::kPrimary);
  title_label_->SetFontList(
      gfx::FontList().DeriveWithWeight(kFontWeightBold));
  title_label_->SetHorizontalAlignment(gfx::ALIGN_LEFT);

  // Privacy mode selector
  auto* mode_label = AddChildView(std::make_unique<views::Label>(
      u"Privacy Mode"));
  mode_label->SetTextStyle(views::Label::Style::kSecondary);

  // TODO: Create proper combobox with privacy mode options
  // For now, create a placeholder

  // Add spacing
  auto* spacer1 = AddChildView(std::make_unique<views::View>());
  spacer1->SetPreferredSize(gfx::Size(0, kSpacingMd));

  // Tracker categories section
  auto* tracker_header = AddChildView(std::make_unique<views::Label>(
      u"Tracker Protection"));
  tracker_header->SetTextStyle(views::Label::Style::kPrimary);
  tracker_header->SetFontList(
      gfx::FontList().DeriveWithWeight(kFontWeightMedium));

  tracker_list_ = AddChildView(std::make_unique<views::View>());
  tracker_list_->SetIdentifier(kTrackerListElementId);
  tracker_list_->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingSm));

  UpdateTrackerList();

  // Add spacing
  auto* spacer2 = AddChildView(std::make_unique<views::View>());
  spacer2->SetPreferredSize(gfx::Size(0, kSpacingMd));

  // Site permissions section
  auto* permission_header = AddChildView(std::make_unique<views::Label>(
      u"Site Permissions"));
  permission_header->SetTextStyle(views::Label::Style::kPrimary);
  permission_header->SetFontList(
      gfx::FontList().DeriveWithWeight(kFontWeightMedium));

  permission_list_ = AddChildView(std::make_unique<views::View>());
  permission_list_->SetIdentifier(kPermissionListElementId);
  permission_list_->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingSm));

  UpdatePermissionList();

  // Add spacing
  auto* spacer3 = AddChildView(std::make_unique<views::View>());
  spacer3->SetPreferredSize(gfx::Size(0, kSpacingMd));

  // Privacy stats panel
  stats_panel_ = AddChildView(std::make_unique<views::View>());
  stats_panel_->SetIdentifier(kStatsPanelElementId);
  stats_panel_->SetBackground(views::CreateSolidBackground(
      GetPalette().background_secondary));
  stats_panel_->SetBorder(views::CreateSolidSidedBorder(
      0, 0, 0, 0, GetPalette().border));

  UpdatePrivacyStats();

  // Add spacing
  auto* spacer4 = AddChildView(std::make_unique<views::View>());
  spacer4->SetPreferredSize(gfx::Size(0, kSpacingMd));

  // Clear data button
  clear_data_button_ = AddChildView(
      std::make_unique<views::MdTextButton>(this, u"Clear Browsing Data"));
  clear_data_button_->SetIdentifier(kClearDataButtonElementId);
  clear_data_button_->SetPreferredSize(gfx::Size(200, 40));
}

void PrivacyCenter::UpdateTrackerList() {
  // Clear existing content
  for (auto* child : tracker_list_->children()) {
    tracker_list_->RemoveChildView(child);
  }

  // Add tracker categories with switches
  for (const auto& category : tracker_categories_) {
    auto* row = tracker_list_->AddChildView(std::make_unique<views::View>());
    row->SetLayoutManager(std::make_unique<views::BoxLayout>(
        views::BoxLayout::kHorizontal,
        gfx::Insets(kSpacingSm),
        kSpacingSm));

    // Category name
    auto* name_label = row->AddChildView(
        std::make_unique<views::Label>(category.name));
    name_label->SetTextStyle(views::Label::Style::kPrimary);
    name_label->SetFontList(gfx::FontList().DeriveWithSize(kFontSizeMd));

    // Description
    auto* desc_label = row->AddChildView(
        std::make_unique<views::Label>(category.description));
    desc_label->SetTextStyle(views::Label::Style::kSecondary);
    desc_label->SetFontList(gfx::FontList().DeriveWithSize(kFontSizeSm));

    // Switch
    auto* toggle = row->AddChildView(std::make_unique<views::Switch>());
    toggle->SetChecked(category.blocked);
    toggle->SetListener(this);
  }
}

void PrivacyCenter::UpdatePermissionList() {
  // Clear existing content
  for (auto* child : permission_list_->children()) {
    permission_list_->RemoveChildView(child);
  }

  // TODO: Add site permission controls
  // This will show camera, microphone, location, etc. permissions
}

void PrivacyCenter::UpdatePrivacyStats() {
  // Clear existing content
  for (auto* child : stats_panel_->children()) {
    stats_panel_->RemoveChildView(child);
  }

  stats_panel_->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kHorizontal,
      gfx::Insets(kSpacingMd),
      kSpacingLg));

  // Trackers blocked
  auto* trackers_stat = stats_panel_->AddChildView(
      std::make_unique<views::Label>(
          std::to_wstring(trackers_blocked_) + u" Trackers Blocked"));
  trackers_stat->SetTextStyle(views::Label::Style::kPrimary);

  // Cookies blocked
  auto* cookies_stat = stats_panel_->AddChildView(
      std::make_unique<views::Label>(
          std::to_wstring(cookies_blocked_) + u" Cookies Blocked"));
  cookies_stat->SetTextStyle(views::Label::Style::kPrimary);

  // Fingerprints blocked
  auto* fingerprints_stat = stats_panel_->AddChildView(
      std::make_unique<views::Label>(
          std::to_wstring(fingerprints_blocked_) + u" Fingerprints Blocked"));
  fingerprints_stat->SetTextStyle(views::Label::Style::kPrimary);
}

void PrivacyCenter::ApplyPrivacyMode(PrivacyMode mode) {
  // Apply settings based on privacy mode
  switch (mode) {
    case PrivacyMode::kBalanced:
      // Default balanced settings
      for (auto& category : tracker_categories_) {
        category.blocked =
            (category.id == "analytics" || category.id == "advertising" ||
             category.id == "fingerprinting" || category.id == "cryptomining");
      }
      break;

    case PrivacyMode::kStrict:
      // Block most trackers
      for (auto& category : tracker_categories_) {
        category.blocked = true;
      }
      break;

    case PrivacyMode::kMaximum:
      // Block everything possible
      for (auto& category : tracker_categories_) {
        category.blocked = true;
      }
      // TODO: Enable additional strict protections
      break;

    case PrivacyMode::kCustom:
      // Keep current settings
      break;
  }
}

}  // namespace oint
