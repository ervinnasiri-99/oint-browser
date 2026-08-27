// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/oint/oint_profile_service.h"

#include "base/json/json_reader.h"
#include "base/json/json_writer.h"
#include "base/no_destructor.h"
#include "base/task/sequenced_task_runner.h"
#include "chrome/common/pref_names.h"
#include "components/prefs/pref_service.h"

namespace oint {

// Static instance
OintProfileService* OintProfileService::instance_ = nullptr;

OintProfileService::OintProfileService() {
  instance_ = this;
}

OintProfileService::~OintProfileService() {
  SaveSettings();
  instance_ = nullptr;
}

// Static getter
OintProfileService* OintProfileService::Get() {
  if (!instance_) {
    static base::NoDestructor<OintProfileService> instance;
    instance_ = instance.get();
  }
  return instance_;
}

void OintProfileService::Initialize(Profile* profile) {
  profile_ = profile;
  LoadSettings();
}

const UserSettings& OintProfileService::GetSettings() const {
  return settings_;
}

void OintProfileService::UpdateSettings(const UserSettings& settings) {
  settings_ = settings;
  NotifySettingsChanged(settings_);
}

void OintProfileService::UpdateSetting(const std::string& key,
                                       const std::string& value) {
  // Update the specific setting
  if (key == "theme_id") {
    settings_.theme_id = value;
  } else if (key == "accent_color") {
    settings_.accent_color = value;
  } else if (key == "animations_enabled") {
    settings_.animations_enabled = (value == "true");
  } else if (key == "animation_speed") {
    settings_.animation_speed = std::stof(value);
  } else if (key == "sidebar_width") {
    settings_.sidebar_width = std::stoi(value);
  } else if (key == "sidebar_collapsed") {
    settings_.sidebar_collapsed = (value == "true");
  } else if (key == "tab_height") {
    settings_.tab_height = std::stoi(value);
  } else if (key == "compact_mode") {
    settings_.compact_mode = (value == "true");
  } else if (key == "show_tab_previews") {
    settings_.show_tab_previews = (value == "true");
  } else if (key == "privacy_mode") {
    settings_.privacy_mode = value;
  } else if (key == "block_trackers") {
    settings_.block_trackers = (value == "true");
  } else if (key == "block_cookies") {
    settings_.block_cookies = (value == "true");
  } else if (key == "block_fingerprinting") {
    settings_.block_fingerprinting = (value == "true");
  } else if (key == "last_workspace_id") {
    settings_.last_workspace_id = value;
  } else if (key == "restore_tabs_on_startup") {
    settings_.restore_tabs_on_startup = (value == "true");
  } else if (key == "screen_reader_support") {
    settings_.screen_reader_support = (value == "true");
  } else if (key == "keyboard_navigation") {
    settings_.keyboard_navigation = (value == "true");
  } else if (key == "high_contrast") {
    settings_.high_contrast = (value == "true");
  } else if (key == "reduced_motion") {
    settings_.reduced_motion = (value == "true");
  } else if (key == "gpu_acceleration") {
    settings_.gpu_acceleration = (value == "true");
  } else if (key == "hardware_acceleration") {
    settings_.hardware_acceleration = (value == "true");
  } else if (key == "max_tabs_before_warning") {
    settings_.max_tabs_before_warning = std::stoi(value);
  }

  NotifySettingsChanged(settings_);
}

void OintProfileService::ResetToDefaults() {
  settings_ = UserSettings();
  NotifySettingsChanged(settings_);
}

void OintProfileService::ResetCategory(const std::string& category) {
  UserSettings defaults;

  if (category == "theme") {
    settings_.theme_id = defaults.theme_id;
    settings_.accent_color = defaults.accent_color;
    settings_.animations_enabled = defaults.animations_enabled;
    settings_.animation_speed = defaults.animation_speed;
  } else if (category == "layout") {
    settings_.sidebar_width = defaults.sidebar_width;
    settings_.sidebar_collapsed = defaults.sidebar_collapsed;
    settings_.tab_height = defaults.tab_height;
    settings_.compact_mode = defaults.compact_mode;
    settings_.show_tab_previews = defaults.show_tab_previews;
  } else if (category == "privacy") {
    settings_.privacy_mode = defaults.privacy_mode;
    settings_.block_trackers = defaults.block_trackers;
    settings_.block_cookies = defaults.block_cookies;
    settings_.block_fingerprinting = defaults.block_fingerprinting;
  } else if (category == "workspace") {
    settings_.last_workspace_id = defaults.last_workspace_id;
    settings_.restore_tabs_on_startup = defaults.restore_tabs_on_startup;
  } else if (category == "accessibility") {
    settings_.screen_reader_support = defaults.screen_reader_support;
    settings_.keyboard_navigation = defaults.keyboard_navigation;
    settings_.high_contrast = defaults.high_contrast;
    settings_.reduced_motion = defaults.reduced_motion;
  } else if (category == "advanced") {
    settings_.gpu_acceleration = defaults.gpu_acceleration;
    settings_.hardware_acceleration = defaults.hardware_acceleration;
    settings_.max_tabs_before_warning = defaults.max_tabs_before_warning;
  }

  NotifySettingsChanged(settings_);
}

void OintProfileService::SaveSettings() {
  if (!profile_) {
    return;
  }

  PrefService* prefs = profile_->GetPrefs();
  if (!prefs) {
    return;
  }

  // Save to preferences
  base::Value::Dict settings_dict = SettingsToDict();
  std::string json;
  base::JSONWriter::Write(settings_dict, &json);

  prefs->SetString(prefs::kOintSettings, json);
  saved_settings_ = settings_;

  NotifySettingsSaved();
}

void OintProfileService::LoadSettings() {
  if (!profile_) {
    return;
  }

  PrefService* prefs = profile_->GetPrefs();
  if (!prefs) {
    return;
  }

  // Load from preferences
  std::string json = prefs->GetString(prefs::kOintSettings);
  if (json.empty()) {
    return;
  }

  auto value = base::JSONReader::Read(json);
  if (!value || !value->is_dict()) {
    return;
  }

  settings_ = DictToSettings(value->GetDict());
  saved_settings_ = settings_;

  NotifySettingsLoaded();
}

std::string OintProfileService::ExportSettings() const {
  base::Value::Dict settings_dict = SettingsToDict();
  std::string json;
  base::JSONWriter::Write(settings_dict, &json);
  return json;
}

void OintProfileService::ImportSettings(const std::string& json) {
  auto value = base::JSONReader::Read(json);
  if (!value || !value->is_dict()) {
    return;
  }

  settings_ = DictToSettings(value->GetDict());
  NotifySettingsChanged(settings_);
}

bool OintProfileService::HasUnsavedChanges() const {
  return settings_.theme_id != saved_settings_.theme_id ||
         settings_.accent_color != saved_settings_.accent_color ||
         settings_.animations_enabled != saved_settings_.animations_enabled ||
         settings_.sidebar_width != saved_settings_.sidebar_width ||
         settings_.privacy_mode != saved_settings_.privacy_mode;
}

std::string OintProfileService::GetSettingValue(
    const std::string& key) const {
  if (key == "theme_id") {
    return settings_.theme_id;
  } else if (key == "accent_color") {
    return settings_.accent_color;
  } else if (key == "animations_enabled") {
    return settings_.animations_enabled ? "true" : "false";
  } else if (key == "animation_speed") {
    return std::to_string(settings_.animation_speed);
  } else if (key == "sidebar_width") {
    return std::to_string(settings_.sidebar_width);
  } else if (key == "sidebar_collapsed") {
    return settings_.sidebar_collapsed ? "true" : "false";
  } else if (key == "tab_height") {
    return std::to_string(settings_.tab_height);
  } else if (key == "compact_mode") {
    return settings_.compact_mode ? "true" : "false";
  } else if (key == "show_tab_previews") {
    return settings_.show_tab_previews ? "true" : "false";
  } else if (key == "privacy_mode") {
    return settings_.privacy_mode;
  } else if (key == "block_trackers") {
    return settings_.block_trackers ? "true" : "false";
  } else if (key == "block_cookies") {
    return settings_.block_cookies ? "true" : "false";
  } else if (key == "block_fingerprinting") {
    return settings_.block_fingerprinting ? "true" : "false";
  } else if (key == "last_workspace_id") {
    return settings_.last_workspace_id;
  } else if (key == "restore_tabs_on_startup") {
    return settings_.restore_tabs_on_startup ? "true" : "false";
  } else if (key == "screen_reader_support") {
    return settings_.screen_reader_support ? "true" : "false";
  } else if (key == "keyboard_navigation") {
    return settings_.keyboard_navigation ? "true" : "false";
  } else if (key == "high_contrast") {
    return settings_.high_contrast ? "true" : "false";
  } else if (key == "reduced_motion") {
    return settings_.reduced_motion ? "true" : "false";
  } else if (key == "gpu_acceleration") {
    return settings_.gpu_acceleration ? "true" : "false";
  } else if (key == "hardware_acceleration") {
    return settings_.hardware_acceleration ? "true" : "false";
  } else if (key == "max_tabs_before_warning") {
    return std::to_string(settings_.max_tabs_before_warning);
  }
  return "";
}

void OintProfileService::SetSettingValue(const std::string& key,
                                         const std::string& value) {
  UpdateSetting(key, value);
}

void OintProfileService::AddObserver(Observer* observer) {
  observers_.AddObserver(observer);
}

void OintProfileService::RemoveObserver(Observer* observer) {
  observers_.RemoveObserver(observer);
}

void OintProfileService::NotifySettingsChanged(const UserSettings& settings) {
  for (Observer& observer : observers_) {
    observer.OnSettingsChanged(settings);
  }
}

void OintProfileService::NotifySettingsLoaded() {
  for (Observer& observer : observers_) {
    observer.OnSettingsLoaded();
  }
}

void OintProfileService::NotifySettingsSaved() {
  for (Observer& observer : observers_) {
    observer.OnSettingsSaved();
  }
}

base::Value::Dict OintProfileService::SettingsToDict() const {
  base::Value::Dict dict;

  // Theme
  dict.Set("theme_id", settings_.theme_id);
  dict.Set("accent_color", settings_.accent_color);
  dict.Set("animations_enabled", settings_.animations_enabled);
  dict.Set("animation_speed", static_cast<double>(settings_.animation_speed));

  // Layout
  dict.Set("sidebar_width", settings_.sidebar_width);
  dict.Set("sidebar_collapsed", settings_.sidebar_collapsed);
  dict.Set("tab_height", settings_.tab_height);
  dict.Set("compact_mode", settings_.compact_mode);
  dict.Set("show_tab_previews", settings_.show_tab_previews);

  // Privacy
  dict.Set("privacy_mode", settings_.privacy_mode);
  dict.Set("block_trackers", settings_.block_trackers);
  dict.Set("block_cookies", settings_.block_cookies);
  dict.Set("block_fingerprinting", settings_.block_fingerprinting);

  // Workspace
  dict.Set("last_workspace_id", settings_.last_workspace_id);
  dict.Set("restore_tabs_on_startup", settings_.restore_tabs_on_startup);

  // Accessibility
  dict.Set("screen_reader_support", settings_.screen_reader_support);
  dict.Set("keyboard_navigation", settings_.keyboard_navigation);
  dict.Set("high_contrast", settings_.high_contrast);
  dict.Set("reduced_motion", settings_.reduced_motion);

  // Advanced
  dict.Set("gpu_acceleration", settings_.gpu_acceleration);
  dict.Set("hardware_acceleration", settings_.hardware_acceleration);
  dict.Set("max_tabs_before_warning", settings_.max_tabs_before_warning);

  return dict;
}

UserSettings OintProfileService::DictToSettings(
    const base::Value::Dict& dict) const {
  UserSettings settings;

  // Theme
  if (auto* theme_id = dict.FindString("theme_id")) {
    settings.theme_id = *theme_id;
  }
  if (auto* accent_color = dict.FindString("accent_color")) {
    settings.accent_color = *accent_color;
  }
  if (auto animations_enabled = dict.FindBool("animations_enabled")) {
    settings.animations_enabled = *animations_enabled;
  }
  if (auto animation_speed = dict.FindDouble("animation_speed")) {
    settings.animation_speed = static_cast<float>(*animation_speed);
  }

  // Layout
  if (auto sidebar_width = dict.FindInt("sidebar_width")) {
    settings.sidebar_width = *sidebar_width;
  }
  if (auto sidebar_collapsed = dict.FindBool("sidebar_collapsed")) {
    settings.sidebar_collapsed = *sidebar_collapsed;
  }
  if (auto tab_height = dict.FindInt("tab_height")) {
    settings.tab_height = *tab_height;
  }
  if (auto compact_mode = dict.FindBool("compact_mode")) {
    settings.compact_mode = *compact_mode;
  }
  if (auto show_tab_previews = dict.FindBool("show_tab_previews")) {
    settings.show_tab_previews = *show_tab_previews;
  }

  // Privacy
  if (auto* privacy_mode = dict.FindString("privacy_mode")) {
    settings.privacy_mode = *privacy_mode;
  }
  if (auto block_trackers = dict.FindBool("block_trackers")) {
    settings.block_trackers = *block_trackers;
  }
  if (auto block_cookies = dict.FindBool("block_cookies")) {
    settings.block_cookies = *block_cookies;
  }
  if (auto block_fingerprinting = dict.FindBool("block_fingerprinting")) {
    settings.block_fingerprinting = *block_fingerprinting;
  }

  // Workspace
  if (auto* last_workspace_id = dict.FindString("last_workspace_id")) {
    settings.last_workspace_id = *last_workspace_id;
  }
  if (auto restore_tabs = dict.FindBool("restore_tabs_on_startup")) {
    settings.restore_tabs_on_startup = *restore_tabs;
  }

  // Accessibility
  if (auto screen_reader = dict.FindBool("screen_reader_support")) {
    settings.screen_reader_support = *screen_reader;
  }
  if (auto keyboard_nav = dict.FindBool("keyboard_navigation")) {
    settings.keyboard_navigation = *keyboard_nav;
  }
  if (auto high_contrast = dict.FindBool("high_contrast")) {
    settings.high_contrast = *high_contrast;
  }
  if (auto reduced_motion = dict.FindBool("reduced_motion")) {
    settings.reduced_motion = *reduced_motion;
  }

  // Advanced
  if (auto gpu_accel = dict.FindBool("gpu_acceleration")) {
    settings.gpu_acceleration = *gpu_accel;
  }
  if (auto hw_accel = dict.FindBool("hardware_acceleration")) {
    settings.hardware_acceleration = *hw_accel;
  }
  if (auto max_tabs = dict.FindInt("max_tabs_before_warning")) {
    settings.max_tabs_before_warning = *max_tabs;
  }

  return settings;
}

}  // namespace oint
