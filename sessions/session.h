// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_SESSIONS_SESSION_H_
#define CHROME_BROWSER_SESSIONS_SESSION_H_

#include <string>
#include <vector>

#include "base/time/time.h"
#include "ui/gfx/geometry/rect.h"

namespace oint {

// Tab in a session
struct SessionTab {
  std::string id;
  std::string url;
  std::u16string title;
  int index = 0;
  bool pinned = false;
  bool active = false;
  std::string workspace_id;
  std::string container_id;

  // Tab state
  bool loading = false;
  bool audio_playing = false;
  bool audio_muted = false;

  // Scroll position
  int scroll_x = 0;
  int scroll_y = 0;

  SessionTab();
  ~SessionTab();
};

// Window in a session
struct SessionWindow {
  std::string id;
  gfx::Rect bounds;
  bool is_maximized = false;
  bool is_minimized = false;
  bool is_fullscreen = false;
  std::vector<SessionTab> tabs;
  int active_tab_index = 0;

  SessionWindow();
  ~SessionWindow();
};

// Session data structure
struct Session {
  std::string id;
  std::u16string name;
  std::u16string description;
  std::string workspace_id;

  // Timestamps
  base::Time created_at;
  base::Time updated_at;
  base::Time last_used_at;

  // Session state
  std::vector<SessionWindow> windows;
  int active_window_index = 0;

  // Metadata
  bool is_named = false;
  bool is_auto_saved = false;
  bool is_snapshot = false;
  std::string source;  // "manual", "auto", "crash", "startup"

  Session();
  ~Session();

  // Get total tab count across all windows
  int GetTabCount() const;

  // Get total window count
  int GetWindowCount() const;

  // Get active window
  SessionWindow* GetActiveWindow();

  // Get active tab in active window
  SessionTab* GetActiveTab();

  // Check if session has unsaved changes
  bool HasUnsavedChanges() const;

  // Get session display name
  std::u16string GetDisplayName() const;

  // Serialize to JSON
  std::string ToJSON() const;

  // Deserialize from JSON
  static Session FromJSON(const std::string& json);
};

}  // namespace oint

#endif  // CHROME_BROWSER_SESSIONS_SESSION_H_
