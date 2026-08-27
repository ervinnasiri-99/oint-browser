// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/workspaces/workspace.h"

#include "base/json/json_reader.h"
#include "base/json/json_writer.h"
#include "base/time/time.h"

namespace oint {

Workspace::Workspace() {
  created_at = base::Time::Now();
  updated_at = created_at;
  last_used_at = created_at;
}

Workspace::~Workspace() = default;

std::u16string Workspace::GetDisplayName() const {
  if (emoji.empty()) {
    return name;
  }
  return emoji + u" " + name;
}

bool Workspace::HasUnsavedChanges() const {
  // TODO: Implement change tracking
  return false;
}

void Workspace::MarkAsUsed() {
  last_used_at = base::Time::Now();
}

std::string Workspace::ToJSON() const {
  base::Value::Dict dict;
  dict.Set("id", id);
  dict.Set("name", name);
  dict.Set("description", description);
  dict.Set("color", static_cast<int>(color));
  dict.Set("emoji", emoji);
  dict.Set("is_default", is_default);
  dict.Set("is_favorite", is_favorite);
  dict.Set("sort_order", sort_order);

  // Timestamps
  dict.Set("created_at", created_at.InSecondsFSinceUnixEpoch());
  dict.Set("updated_at", updated_at.InSecondsFSinceUnixEpoch());
  dict.Set("last_used_at", last_used_at.InSecondsFSinceUnixEpoch());

  // Tab IDs
  base::Value::List tab_ids_list;
  for (const auto& tab_id : tab_ids) {
    tab_ids_list.Append(tab_id);
  }
  dict.Set("tab_ids", std::move(tab_ids_list));

  // Pinned tab IDs
  base::Value::List pinned_tab_ids_list;
  for (const auto& pinned_id : pinned_tab_ids) {
    pinned_tab_ids_list.Append(pinned_id);
  }
  dict.Set("pinned_tab_ids", std::move(pinned_tab_ids_list));

  // Bookmark IDs
  base::Value::List bookmark_ids_list;
  for (const auto& bookmark_id : bookmark_ids) {
    bookmark_ids_list.Append(bookmark_id);
  }
  dict.Set("bookmark_ids", std::move(bookmark_ids_list));

  // Collection IDs
  base::Value::List collection_ids_list;
  for (const auto& collection_id : collection_ids) {
    collection_ids_list.Append(collection_id);
  }
  dict.Set("collection_ids", std::move(collection_ids_list));

  // Settings
  dict.Set("restore_tabs_on_startup", restore_tabs_on_startup);
  dict.Set("auto_suspend_background_tabs", auto_suspend_background_tabs);
  dict.Set("idle_timeout_minutes", idle_timeout_minutes);

  // Appearance
  dict.Set("theme_id", theme_id);
  dict.Set("sidebar_width", sidebar_width);
  dict.Set("sidebar_collapsed", sidebar_collapsed);

  std::string json;
  base::JSONWriter::Write(dict, &json);
  return json;
}

// static
Workspace Workspace::FromJSON(const std::string& json) {
  Workspace workspace;

  auto value = base::JSONReader::Read(json);
  if (!value || !value->is_dict()) {
    return workspace;
  }

  const auto& dict = value->GetDict();

  if (auto* id = dict.FindString("id")) {
    workspace.id = *id;
  }
  if (auto* name = dict.FindString("name")) {
    workspace.name = *name;
  }
  if (auto* description = dict.FindString("description")) {
    workspace.description = *description;
  }
  if (auto color = dict.FindInt("color")) {
    workspace.color = static_cast<SkColor>(*color);
  }
  if (auto* emoji = dict.FindString("emoji")) {
    workspace.emoji = *emoji;
  }
  if (auto is_default = dict.FindBool("is_default")) {
    workspace.is_default = *is_default;
  }
  if (auto is_favorite = dict.FindBool("is_favorite")) {
    workspace.is_favorite = *is_favorite;
  }
  if (auto sort_order = dict.FindInt("sort_order")) {
    workspace.sort_order = *sort_order;
  }

  // Timestamps
  if (auto created_at = dict.FindDouble("created_at")) {
    workspace.created_at =
        base::Time::FromSecondsSinceUnixEpoch(*created_at);
  }
  if (auto updated_at = dict.FindDouble("updated_at")) {
    workspace.updated_at =
        base::Time::FromSecondsSinceUnixEpoch(*updated_at);
  }
  if (auto last_used_at = dict.FindDouble("last_used_at")) {
    workspace.last_used_at =
        base::Time::FromSecondsSinceUnixEpoch(*last_used_at);
  }

  // Tab IDs
  if (const auto* tab_ids = dict.FindList("tab_ids")) {
    for (const auto& tab_id : *tab_ids) {
      if (tab_id.is_string()) {
        workspace.tab_ids.push_back(tab_id.GetString());
      }
    }
  }

  // Pinned tab IDs
  if (const auto* pinned_tab_ids = dict.FindList("pinned_tab_ids")) {
    for (const auto& pinned_id : *pinned_tab_ids) {
      if (pinned_id.is_string()) {
        workspace.pinned_tab_ids.push_back(pinned_id.GetString());
      }
    }
  }

  // Bookmark IDs
  if (const auto* bookmark_ids = dict.FindList("bookmark_ids")) {
    for (const auto& bookmark_id : *bookmark_ids) {
      if (bookmark_id.is_string()) {
        workspace.bookmark_ids.push_back(bookmark_id.GetString());
      }
    }
  }

  // Collection IDs
  if (const auto* collection_ids = dict.FindList("collection_ids")) {
    for (const auto& collection_id : *collection_ids) {
      if (collection_id.is_string()) {
        workspace.collection_ids.push_back(collection_id.GetString());
      }
    }
  }

  // Settings
  if (auto restore_tabs = dict.FindBool("restore_tabs_on_startup")) {
    workspace.restore_tabs_on_startup = *restore_tabs;
  }
  if (auto auto_suspend = dict.FindBool("auto_suspend_background_tabs")) {
    workspace.auto_suspend_background_tabs = *auto_suspend;
  }
  if (auto idle_timeout = dict.FindInt("idle_timeout_minutes")) {
    workspace.idle_timeout_minutes = *idle_timeout;
  }

  // Appearance
  if (auto* theme_id = dict.FindString("theme_id")) {
    workspace.theme_id = *theme_id;
  }
  if (auto sidebar_width = dict.FindInt("sidebar_width")) {
    workspace.sidebar_width = *sidebar_width;
  }
  if (auto sidebar_collapsed = dict.FindBool("sidebar_collapsed")) {
    workspace.sidebar_collapsed = *sidebar_collapsed;
  }

  return workspace;
}

}  // namespace oint
