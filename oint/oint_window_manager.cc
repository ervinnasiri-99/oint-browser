// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/oint/oint_window_manager.h"

#include <algorithm>

#include "base/no_destructor.h"
#include "chrome/browser/ui/browser.h"
#include "chrome/browser/ui/browser_window.h"
#include "chrome/browser/ui/views/frame/browser_view.h"

namespace oint {

// Static instance
OintWindowManager* OintWindowManager::instance_ = nullptr;

OintWindowManager::OintWindowManager() {
  instance_ = this;
}

OintWindowManager::~OintWindowManager() {
  instance_ = nullptr;
}

// Static getter
OintWindowManager* OintWindowManager::Get() {
  if (!instance_) {
    static base::NoDestructor<OintWindowManager> instance;
    instance_ = instance.get();
  }
  return instance_;
}

Browser* OintWindowManager::CreateWindow(Profile* profile,
                                        const std::string& workspace_id) {
  // Create new browser window
  Browser::CreateParams params(profile);
  Browser* browser = Browser::Create(params);

  if (!browser) {
    return nullptr;
  }

  // Track window state
  WindowState state;
  state.id = GenerateId();
  state.workspace_id = workspace_id;
  state.bounds = browser->window()->GetBounds();
  windows_.push_back(state);

  NotifyWindowCreated(state);

  return browser;
}

void OintWindowManager::CloseWindow(const std::string& window_id) {
  auto it = std::find_if(windows_.begin(), windows_.end(),
                         [&window_id](const WindowState& w) {
                           return w.id == window_id;
                         });

  if (it != windows_.end()) {
    windows_.erase(it);
    NotifyWindowClosed(window_id);
  }
}

Browser* OintWindowManager::GetWindow(const std::string& window_id) const {
  auto it = std::find_if(windows_.begin(), windows_.end(),
                         [&window_id](const WindowState& w) {
                           return w.id == window_id;
                         });

  if (it != windows_.end()) {
    // TODO: Return actual Browser instance
    return nullptr;
  }

  return nullptr;
}

std::vector<Browser*> OintWindowManager::GetAllWindows() const {
  std::vector<Browser*> browsers;
  // TODO: Map window states to Browser instances
  return browsers;
}

std::vector<Browser*> OintWindowManager::GetWorkspaceWindows(
    const std::string& workspace_id) const {
  std::vector<Browser*> browsers;
  // TODO: Filter by workspace and return Browser instances
  return browsers;
}

void OintWindowManager::SetActiveWindow(const std::string& window_id) {
  if (active_window_id_ != window_id) {
    active_window_id_ = window_id;

    auto it = std::find_if(windows_.begin(), windows_.end(),
                           [&window_id](const WindowState& w) {
                             return w.id == window_id;
                           });

    if (it != windows_.end()) {
      NotifyWindowStateChanged(*it);
    }
  }
}

Browser* OintWindowManager::GetActiveWindow() const {
  return GetWindow(active_window_id_);
}

void OintWindowManager::MaximizeWindow(const std::string& window_id) {
  auto it = std::find_if(windows_.begin(), windows_.end(),
                         [&window_id](const WindowState& w) {
                           return w.id == window_id;
                         });

  if (it != windows_.end()) {
    it->is_maximized = true;
    it->is_minimized = false;

    // TODO: Maximize actual window
    NotifyWindowStateChanged(*it);
  }
}

void OintWindowManager::MinimizeWindow(const std::string& window_id) {
  auto it = std::find_if(windows_.begin(), windows_.end(),
                         [&window_id](const WindowState& w) {
                           return w.id == window_id;
                         });

  if (it != windows_.end()) {
    it->is_minimized = true;
    it->is_maximized = false;

    // TODO: Minimize actual window
    NotifyWindowStateChanged(*it);
  }
}

void OintWindowManager::RestoreWindow(const std::string& window_id) {
  auto it = std::find_if(windows_.begin(), windows_.end(),
                         [&window_id](const WindowState& w) {
                           return w.id == window_id;
                         });

  if (it != windows_.end()) {
    it->is_maximized = false;
    it->is_minimized = false;

    // TODO: Restore actual window
    NotifyWindowStateChanged(*it);
  }
}

void OintWindowManager::ToggleFullscreen(const std::string& window_id) {
  auto it = std::find_if(windows_.begin(), windows_.end(),
                         [&window_id](const WindowState& w) {
                           return w.id == window_id;
                         });

  if (it != windows_.end()) {
    it->is_fullscreen = !it->is_fullscreen;

    // TODO: Toggle fullscreen on actual window
    NotifyWindowStateChanged(*it);
  }
}

void OintWindowManager::MoveWindow(const std::string& window_id,
                                   const gfx::Rect& bounds) {
  auto it = std::find_if(windows_.begin(), windows_.end(),
                         [&window_id](const WindowState& w) {
                           return w.id == window_id;
                         });

  if (it != windows_.end()) {
    it->bounds = bounds;

    // TODO: Move actual window
    NotifyWindowStateChanged(*it);
  }
}

std::string OintWindowManager::CreateSplitView(const std::string& window_id1,
                                              const std::string& window_id2,
                                              bool horizontal) {
  SplitViewState split;
  split.id = GenerateId();
  split.window_id = window_id1;
  split.pane_count = 2;
  split.pane_window_ids.push_back(window_id1);
  split.pane_window_ids.push_back(window_id2);
  split.is_horizontal = horizontal;
  split.pane_flex_weights.push_back(1);
  split.pane_flex_weights.push_back(1);
  split.active_pane_index = 0;

  split_views_.push_back(split);

  // Update window states
  auto it1 = std::find_if(windows_.begin(), windows_.end(),
                          [&window_id1](const WindowState& w) {
                            return w.id == window_id1;
                          });
  if (it1 != windows_.end()) {
    it1->split_pane_index = 0;
  }

  auto it2 = std::find_if(windows_.begin(), windows_.end(),
                          [&window_id2](const WindowState& w) {
                            return w.id == window_id2;
                          });
  if (it2 != windows_.end()) {
    it2->split_pane_index = 1;
  }

  NotifySplitViewCreated(split);

  return split.id;
}

void OintWindowManager::CloseSplitView(const std::string& split_id) {
  auto it = std::find_if(split_views_.begin(), split_views_.end(),
                         [&split_id](const SplitViewState& s) {
                           return s.id == split_id;
                         });

  if (it != split_views_.end()) {
    // Update window states
    for (const auto& window_id : it->pane_window_ids) {
      auto window_it = std::find_if(windows_.begin(), windows_.end(),
                                    [&window_id](const WindowState& w) {
                                      return w.id == window_id;
                                    });
      if (window_it != windows_.end()) {
        window_it->split_pane_index = -1;
      }
    }

    split_views_.erase(it);
    NotifySplitViewClosed(split_id);
  }
}

SplitViewState OintWindowManager::GetSplitView(
    const std::string& split_id) const {
  auto it = std::find_if(split_views_.begin(), split_views_.end(),
                         [&split_id](const SplitViewState& s) {
                           return s.id == split_id;
                         });

  if (it != split_views_.end()) {
    return *it;
  }

  return SplitViewState();
}

std::vector<SplitViewState> OintWindowManager::GetAllSplitViews() const {
  return split_views_;
}

void OintWindowManager::AddWindowToSplitView(const std::string& split_id,
                                             const std::string& window_id) {
  auto it = std::find_if(split_views_.begin(), split_views_.end(),
                         [&split_id](const SplitViewState& s) {
                           return s.id == split_id;
                         });

  if (it != split_views_.end()) {
    // Check if window is already in split view
    auto window_it = std::find(it->pane_window_ids.begin(),
                               it->pane_window_ids.end(), window_id);
    if (window_it == it->pane_window_ids.end()) {
      it->pane_window_ids.push_back(window_id);
      it->pane_count = static_cast<int>(it->pane_window_ids.size());
      it->pane_flex_weights.push_back(1);

      // Update window state
      auto win_it = std::find_if(windows_.begin(), windows_.end(),
                                 [&window_id](const WindowState& w) {
                                   return w.id == window_id;
                                 });
      if (win_it != windows_.end()) {
        win_it->split_pane_index = it->pane_count - 1;
      }

      NotifySplitViewCreated(*it);
    }
  }
}

void OintWindowManager::RemoveWindowFromSplitView(
    const std::string& split_id,
    const std::string& window_id) {
  auto it = std::find_if(split_views_.begin(), split_views_.end(),
                         [&split_id](const SplitViewState& s) {
                           return s.id == split_id;
                         });

  if (it != split_views_.end()) {
    auto window_it = std::find(it->pane_window_ids.begin(),
                               it->pane_window_ids.end(), window_id);
    if (window_it != it->pane_window_ids.end()) {
      it->pane_window_ids.erase(window_it);
      it->pane_count = static_cast<int>(it->pane_window_ids.size());

      // Update window state
      auto win_it = std::find_if(windows_.begin(), windows_.end(),
                                 [&window_id](const WindowState& w) {
                                   return w.id == window_id;
                                 });
      if (win_it != windows_.end()) {
        win_it->split_pane_index = -1;
      }

      NotifySplitViewCreated(*it);
    }
  }
}

void OintWindowManager::SetSplitViewOrientation(const std::string& split_id,
                                                bool horizontal) {
  auto it = std::find_if(split_views_.begin(), split_views_.end(),
                         [&split_id](const SplitViewState& s) {
                           return s.id == split_id;
                         });

  if (it != split_views_.end()) {
    it->is_horizontal = horizontal;
    NotifySplitViewCreated(*it);
  }
}

void OintWindowManager::SetSplitViewPaneFlexWeight(
    const std::string& split_id,
    int pane_index,
    int weight) {
  auto it = std::find_if(split_views_.begin(), split_views_.end(),
                         [&split_id](const SplitViewState& s) {
                           return s.id == split_id;
                         });

  if (it != split_views_.end() &&
      pane_index >= 0 &&
      pane_index < static_cast<int>(it->pane_flex_weights.size())) {
    it->pane_flex_weights[pane_index] = weight;
    NotifySplitViewCreated(*it);
  }
}

void OintWindowManager::SetActivePane(const std::string& split_id,
                                      int pane_index) {
  auto it = std::find_if(split_views_.begin(), split_views_.end(),
                         [&split_id](const SplitViewState& s) {
                           return s.id == split_id;
                         });

  if (it != split_views_.end() &&
      pane_index >= 0 &&
      pane_index < static_cast<int>(it->pane_window_ids.size())) {
    it->active_pane_index = pane_index;
    NotifySplitViewCreated(*it);
  }
}

void OintWindowManager::TileWindowsHorizontally(
    const std::vector<std::string>& window_ids) {
  // TODO: Arrange windows horizontally
  // Split screen width equally among windows
}

void OintWindowManager::TileWindowsVertically(
    const std::vector<std::string>& window_ids) {
  // TODO: Arrange windows vertically
  // Split screen height equally among windows
}

void OintWindowManager::CascadeWindows(
    const std::vector<std::string>& window_ids) {
  // TODO: Arrange windows in cascade
  // Offset each window slightly from the previous
}

std::string OintWindowManager::SaveWindowState() const {
  // TODO: Serialize window and split view states to JSON
  return "{}";
}

void OintWindowManager::RestoreWindowState(const std::string& state_json) {
  // TODO: Deserialize and restore window states
}

void OintWindowManager::AddObserver(Observer* observer) {
  observers_.AddObserver(observer);
}

void OintWindowManager::RemoveObserver(Observer* observer) {
  observers_.RemoveObserver(observer);
}

void OintWindowManager::NotifyWindowCreated(const WindowState& window) {
  for (Observer& observer : observers_) {
    observer.OnWindowCreated(window);
  }
}

void OintWindowManager::NotifyWindowClosed(const std::string& window_id) {
  for (Observer& observer : observers_) {
    observer.OnWindowClosed(window_id);
  }
}

void OintWindowManager::NotifyWindowStateChanged(const WindowState& window) {
  for (Observer& observer : observers_) {
    observer.OnWindowStateChanged(window);
  }
}

void OintWindowManager::NotifySplitViewCreated(const SplitViewState& split) {
  for (Observer& observer : observers_) {
    observer.OnSplitViewCreated(split);
  }
}

void OintWindowManager::NotifySplitViewClosed(const std::string& split_id) {
  for (Observer& observer : observers_) {
    observer.OnSplitViewClosed(split_id);
  }
}

std::string OintWindowManager::GenerateId() {
  static int counter = 0;
  return "window_" + std::to_string(counter++) + "_" +
         std::to_string(base::Time::Now().ToInternalValue());
}

}  // namespace oint
