// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/sessions/session.h"

#include "base/json/json_reader.h"
#include "base/json/json_writer.h"

namespace oint {

// SessionTab
SessionTab::SessionTab() = default;
SessionTab::~SessionTab() = default;

// SessionWindow
SessionWindow::SessionWindow() = default;
SessionWindow::~SessionWindow() = default;

// Session
Session::Session() {
  created_at = base::Time::Now();
  updated_at = created_at;
  last_used_at = created_at;
}

Session::~Session() = default;

int Session::GetTabCount() const {
  int count = 0;
  for (const auto& window : windows) {
    count += static_cast<int>(window.tabs.size());
  }
  return count;
}

int Session::GetWindowCount() const {
  return static_cast<int>(windows.size());
}

SessionWindow* Session::GetActiveWindow() {
  if (active_window_index >= 0 &&
      active_window_index < static_cast<int>(windows.size())) {
    return &windows[active_window_index];
  }
  return nullptr;
}

SessionTab* Session::GetActiveTab() {
  SessionWindow* window = GetActiveWindow();
  if (window && window->active_tab_index >= 0 &&
      window->active_tab_index < static_cast<int>(window->tabs.size())) {
    return &window->tabs[window->active_tab_index];
  }
  return nullptr;
}

bool Session::HasUnsavedChanges() const {
  // TODO: Implement change tracking
  return false;
}

std::u16string Session::GetDisplayName() const {
  if (!name.empty()) {
    return name;
  }

  // Generate a default name based on tab count and time
  int tab_count = GetTabCount();
  int window_count = GetWindowCount();

  std::u16string display_name;
  if (tab_count == 1) {
    display_name = u"1 tab";
  } else {
    display_name = std::to_wstring(tab_count) + u" tabs";
  }

  if (window_count > 1) {
    display_name += u" in " + std::to_wstring(window_count) + u" windows";
  }

  return display_name;
}

std::string Session::ToJSON() const {
  base::Value::Dict dict;
  dict.Set("id", id);
  dict.Set("name", name);
  dict.Set("description", description);
  dict.Set("workspace_id", workspace_id);

  // Timestamps
  dict.Set("created_at", created_at.InSecondsFSinceUnixEpoch());
  dict.Set("updated_at", updated_at.InSecondsFSinceUnixEpoch());
  dict.Set("last_used_at", last_used_at.InSecondsFSinceUnixEpoch());

  // Windows
  base::Value::List windows_list;
  for (const auto& window : windows) {
    base::Value::Dict window_dict;
    window_dict.Set("id", window.id);

    // Bounds
    base::Value::Dict bounds_dict;
    bounds_dict.Set("x", window.bounds.x());
    bounds_dict.Set("y", window.bounds.y());
    bounds_dict.Set("width", window.bounds.width());
    bounds_dict.Set("height", window.bounds.height());
    window_dict.Set("bounds", std::move(bounds_dict));

    window_dict.Set("is_maximized", window.is_maximized);
    window_dict.Set("is_minimized", window.is_minimized);
    window_dict.Set("is_fullscreen", window.is_fullscreen);
    window_dict.Set("active_tab_index", window.active_tab_index);

    // Tabs
    base::Value::List tabs_list;
    for (const auto& tab : window.tabs) {
      base::Value::Dict tab_dict;
      tab_dict.Set("id", tab.id);
      tab_dict.Set("url", tab.url);
      tab_dict.Set("title", tab.title);
      tab_dict.Set("index", tab.index);
      tab_dict.Set("pinned", tab.pinned);
      tab_dict.Set("active", tab.active);
      tab_dict.Set("workspace_id", tab.workspace_id);
      tab_dict.Set("container_id", tab.container_id);
      tab_dict.Set("loading", tab.loading);
      tab_dict.Set("audio_playing", tab.audio_playing);
      tab_dict.Set("audio_muted", tab.audio_muted);
      tab_dict.Set("scroll_x", tab.scroll_x);
      tab_dict.Set("scroll_y", tab.scroll_y);
      tabs_list.Append(std::move(tab_dict));
    }
    window_dict.Set("tabs", std::move(tabs_list));

    windows_list.Append(std::move(window_dict));
  }
  dict.Set("windows", std::move(windows_list));

  dict.Set("active_window_index", active_window_index);
  dict.Set("is_named", is_named);
  dict.Set("is_auto_saved", is_auto_saved);
  dict.Set("is_snapshot", is_snapshot);
  dict.Set("source", source);

  std::string json;
  base::JSONWriter::Write(dict, &json);
  return json;
}

// static
Session Session::FromJSON(const std::string& json) {
  Session session;

  auto value = base::JSONReader::Read(json);
  if (!value || !value->is_dict()) {
    return session;
  }

  const auto& dict = value->GetDict();

  if (auto* id = dict.FindString("id")) {
    session.id = *id;
  }
  if (auto* name = dict.FindString("name")) {
    session.name = *name;
  }
  if (auto* description = dict.FindString("description")) {
    session.description = *description;
  }
  if (auto* workspace_id = dict.FindString("workspace_id")) {
    session.workspace_id = *workspace_id;
  }

  // Timestamps
  if (auto created_at = dict.FindDouble("created_at")) {
    session.created_at = base::Time::FromSecondsSinceUnixEpoch(*created_at);
  }
  if (auto updated_at = dict.FindDouble("updated_at")) {
    session.updated_at = base::Time::FromSecondsSinceUnixEpoch(*updated_at);
  }
  if (auto last_used_at = dict.FindDouble("last_used_at")) {
    session.last_used_at =
        base::Time::FromSecondsSinceUnixEpoch(*last_used_at);
  }

  // Windows
  if (const auto* windows_list = dict.FindList("windows")) {
    for (const auto& window_value : *windows_list) {
      if (!window_value.is_dict()) {
        continue;
      }

      const auto& window_dict = window_value.GetDict();
      SessionWindow window;

      if (auto* id = window_dict.FindString("id")) {
        window.id = *id;
      }

      // Bounds
      if (const auto* bounds = window_dict.FindDict("bounds")) {
        int x = bounds->FindInt("x").value_or(0);
        int y = bounds->FindInt("y").value_or(0);
        int width = bounds->FindInt("width").value_or(1280);
        int height = bounds->FindInt("height").value_or(720);
        window.bounds = gfx::Rect(x, y, width, height);
      }

      if (auto is_maximized = window_dict.FindBool("is_maximized")) {
        window.is_maximized = *is_maximized;
      }
      if (auto is_minimized = window_dict.FindBool("is_minimized")) {
        window.is_minimized = *is_minimized;
      }
      if (auto is_fullscreen = window_dict.FindBool("is_fullscreen")) {
        window.is_fullscreen = *is_fullscreen;
      }
      if (auto active_tab_index = window_dict.FindInt("active_tab_index")) {
        window.active_tab_index = *active_tab_index;
      }

      // Tabs
      if (const auto* tabs_list = window_dict.FindList("tabs")) {
        for (const auto& tab_value : *tabs_list) {
          if (!tab_value.is_dict()) {
            continue;
          }

          const auto& tab_dict = tab_value.GetDict();
          SessionTab tab;

          if (auto* id = tab_dict.FindString("id")) {
            tab.id = *id;
          }
          if (auto* url = tab_dict.FindString("url")) {
            tab.url = *url;
          }
          if (auto* title = tab_dict.FindString("title")) {
            tab.title = *title;
          }
          if (auto index = tab_dict.FindInt("index")) {
            tab.index = *index;
          }
          if (auto pinned = tab_dict.FindBool("pinned")) {
            tab.pinned = *pinned;
          }
          if (auto active = tab_dict.FindBool("active")) {
            tab.active = *active;
          }
          if (auto* workspace_id = tab_dict.FindString("workspace_id")) {
            tab.workspace_id = *workspace_id;
          }
          if (auto* container_id = tab_dict.FindString("container_id")) {
            tab.container_id = *container_id;
          }
          if (auto loading = tab_dict.FindBool("loading")) {
            tab.loading = *loading;
          }
          if (auto audio_playing = tab_dict.FindBool("audio_playing")) {
            tab.audio_playing = *audio_playing;
          }
          if (auto audio_muted = tab_dict.FindBool("audio_muted")) {
            tab.audio_muted = *audio_muted;
          }
          if (auto scroll_x = tab_dict.FindInt("scroll_x")) {
            tab.scroll_x = *scroll_x;
          }
          if (auto scroll_y = tab_dict.FindInt("scroll_y")) {
            tab.scroll_y = *scroll_y;
          }

          window.tabs.push_back(tab);
        }
      }

      session.windows.push_back(window);
    }
  }

  if (auto active_window_index = dict.FindInt("active_window_index")) {
    session.active_window_index = *active_window_index;
  }
  if (auto is_named = dict.FindBool("is_named")) {
    session.is_named = *is_named;
  }
  if (auto is_auto_saved = dict.FindBool("is_auto_saved")) {
    session.is_auto_saved = *is_auto_saved;
  }
  if (auto is_snapshot = dict.FindBool("is_snapshot")) {
    session.is_snapshot = *is_snapshot;
  }
  if (auto* source = dict.FindString("source")) {
    session.source = *source;
  }

  return session;
}

}  // namespace oint
