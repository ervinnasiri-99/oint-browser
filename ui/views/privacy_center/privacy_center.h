// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_PRIVACY_CENTER_PRIVACY_CENTER_H_
#define CHROME_BROWSER_UI_VIEWS_PRIVACY_CENTER_PRIVACY_CENTER_H_

#include <memory>
#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "ui/views/controls/button/button.h"
#include "ui/views/controls/combobox/combobox.h"
#include "ui/views/controls/label.h"
#include "ui/views/controls/switch.h"
#include "ui/views/view.h"

namespace oint {

// Privacy mode options
enum class PrivacyMode {
  kBalanced,      // Default - good balance of privacy and compatibility
  kStrict,        // Enhanced privacy, may break some sites
  kMaximum,       // Maximum privacy, significant compatibility impact
  kCustom,        // User-defined settings
};

// Tracker category
struct TrackerCategory {
  std::string id;
  std::u16string name;
  std::u16string description;
  bool blocked = false;
  int tracker_count = 0;
};

// Site permission
struct SitePermission {
  std::string permission_type;  // camera, microphone, location, etc.
  std::string site_origin;
  bool allowed = false;
  base::Time last_used;
};

// Privacy center panel
class PrivacyCenter : public views::View,
                      public views::ButtonListener,
                      public views::ComboboxListener,
                      public views::SwitchListener {
 public:
  PrivacyCenter();
  ~PrivacyCenter() override;

  // views::ButtonListener
  void ButtonPressed(views::Button* sender, const ui::Event& event) override;

  // views::ComboboxListener
  void OnComboboxChanged(views::Combobox* combobox) override;

  // views::SwitchListener
  void OnSwitchChanged(views::Switch* sender) override;

  // views::View
  void Layout() override;

  // Set privacy mode
  void SetPrivacyMode(PrivacyMode mode);

  // Get privacy mode
  PrivacyMode GetPrivacyMode() const;

  // Get tracker categories
  std::vector<TrackerCategory> GetTrackerCategories() const;

  // Get site permissions
  std::vector<SitePermission> GetSitePermissions() const;

  // Block/allow tracker category
  void SetTrackerCategoryBlocked(const std::string& category_id,
                                 bool blocked);

  // Clear browsing data
  void ClearBrowsingData(bool cookies, bool cache, bool history);

  // Get privacy stats
  int GetTrackersBlockedCount() const;
  int GetCookiesBlockedCount() const;
  int GetFingerprintsBlockedCount() const;

 private:
  void CreateLayout();
  void UpdateTrackerList();
  void UpdatePermissionList();
  void UpdatePrivacyStats();
  void ApplyPrivacyMode(PrivacyMode mode);

  // UI elements
  raw_ptr<views::Label> title_label_ = nullptr;
  raw_ptr<views::Combobox> mode_combobox_ = nullptr;
  raw_ptr<views::View> tracker_list_ = nullptr;
  raw_ptr<views::View> permission_list_ = nullptr;
  raw_ptr<views::View> stats_panel_ = nullptr;
  raw_ptr<views::Button> clear_data_button_ = nullptr;

  // Privacy state
  PrivacyMode current_mode_ = PrivacyMode::kBalanced;
  std::vector<TrackerCategory> tracker_categories_;
  std::vector<SitePermission> site_permissions_;

  // Stats
  int trackers_blocked_ = 0;
  int cookies_blocked_ = 0;
  int fingerprints_blocked_ = 0;

  // Element identifiers
  static constexpr int kTitleElementId = 7001;
  static constexpr int kModeComboboxElementId = 7002;
  static constexpr int kTrackerListElementId = 7003;
  static constexpr int kPermissionListElementId = 7004;
  static constexpr int kStatsPanelElementId = 7005;
  static constexpr int kClearDataButtonElementId = 7006;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_PRIVACY_CENTER_PRIVACY_CENTER_H_
