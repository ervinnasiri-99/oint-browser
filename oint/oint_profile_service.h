// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_OINT_OINT_PROFILE_SERVICE_H_
#define CHROME_BROWSER_OINT_OINT_PROFILE_SERVICE_H_

#include <memory>
#include <string>

#include "base/memory/raw_ptr.h"
#include "base/observer_list.h"
#include "base/observer_list_types.h"
#include "base/values.h"
#include "chrome/browser/profiles/profile.h"

namespace oint {

// User settings structure
struct UserSettings {
  // Theme settings
  std::string theme_id = "dark";
  std::string accent_color = "#6C5CE7";
  bool animations_enabled = true;
  float animation_speed = 1.0f;

  // Layout settings
  int sidebar_width = 240;
  bool sidebar_collapsed = false;
  int tab_height = 36;
  bool compact_mode = false;
  bool show_tab_previews = true;

  // Privacy settings
  std::string privacy_mode = "balanced";
  bool block_trackers = true;
  bool block_cookies = false;
  bool block_fingerprinting = true;

  // Workspace settings
  std::string last_workspace_id = "personal";
  bool restore_tabs_on_startup = true;

  // Accessibility settings
  bool screen_reader_support = true;
  bool keyboard_navigation = true;
  bool high_contrast = false;
  bool reduced_motion = false;

  // Advanced settings
  bool gpu_acceleration = true;
  bool hardware_acceleration = true;
  int max_tabs_before_warning = 100;
};

// Profile service manages user settings
class OintProfileService {
 public:
  class Observer : public base::CheckedObserver {
   public:
    virtual void OnSettingsChanged(const UserSettings& settings) = 0;
    virtual void OnSettingsLoaded() = 0;
    virtual void OnSettingsSaved() = 0;
  };

  OintProfileService();
  ~OintProfileService();

  // Get singleton instance
  static OintProfileService* Get();

  // Initialize with profile
  void Initialize(Profile* profile);

  // Get current settings
  const UserSettings& GetSettings() const;

  // Update settings
  void UpdateSettings(const UserSettings& settings);

  // Update single setting
  void UpdateSetting(const std::string& key, const std::string& value);

  // Reset to defaults
  void ResetToDefaults();

  // Reset specific category
  void ResetCategory(const std::string& category);

  // Save settings
  void SaveSettings();

  // Load settings
  void LoadSettings();

  // Export settings
  std::string ExportSettings() const;

  // Import settings
  void ImportSettings(const std::string& json);

  // Check if settings have unsaved changes
  bool HasUnsavedChanges() const;

  // Get setting value by key
  std::string GetSettingValue(const std::string& key) const;

  // Set setting value by key
  void SetSettingValue(const std::string& key, const std::string& value);

  // Observer management
  void AddObserver(Observer* observer);
  void RemoveObserver(Observer* observer);

 private:
  void NotifySettingsChanged(const UserSettings& settings);
  void NotifySettingsLoaded();
  void NotifySettingsSaved();

  // Settings to JSON
  base::Value::Dict SettingsToDict() const;

  // JSON to settings
  UserSettings DictToSettings(const base::Value::Dict& dict) const;

  // Profile
  raw_ptr<Profile> profile_ = nullptr;

  // Current settings
  UserSettings settings_;

  // Saved settings (for change detection)
  UserSettings saved_settings_;

  // Observer list
  base::ObserverList<Observer> observers_;

  // Singleton instance
  static OintProfileService* instance_;
};

}  // namespace oint

#endif  // CHROME_BROWSER_OINT_OINT_PROFILE_SERVICE_H_
