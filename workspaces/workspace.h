// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_WORKSPACES_WORKSPACE_H_
#define CHROME_BROWSER_WORKSPACES_WORKSPACE_H_

#include <string>
#include <vector>

#include "base/time/time.h"
#include "third_party/skia/include/core/SkColor.h"

namespace oint {

// Workspace data structure
struct Workspace {
  std::string id;
  std::u16string name;
  std::u16string description;
  SkColor color;
  std::string emoji;
  bool is_default = false;
  bool is_favorite = false;
  int sort_order = 0;

  // Timestamps
  base::Time created_at;
  base::Time updated_at;
  base::Time last_used_at;

  // Associated data
  std::vector<std::string> tab_ids;
  std::vector<std::string> pinned_tab_ids;
  std::vector<std::string> bookmark_ids;
  std::vector<std::string> collection_ids;

  // Settings
  bool restore_tabs_on_startup = true;
  bool auto_suspend_background_tabs = false;
  int idle_timeout_minutes = 30;

  // Appearance
  std::string theme_id;  // Empty = use default theme
  int sidebar_width = 240;
  bool sidebar_collapsed = false;

  Workspace();
  ~Workspace();

  // Get workspace display name (with emoji if set)
  std::u16string GetDisplayName() const;

  // Check if workspace has unsaved changes
  bool HasUnsavedChanges() const;

  // Mark workspace as used
  void MarkAsUsed();

  // Serialize to JSON
  std::string ToJSON() const;

  // Deserialize from JSON
  static Workspace FromJSON(const std::string& json);
};

}  // namespace oint

#endif  // CHROME_BROWSER_WORKSPACES_WORKSPACE_H_
