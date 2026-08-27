// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_OINT_OINT_WINDOW_MANAGER_H_
#define CHROME_BROWSER_OINT_OINT_WINDOW_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "base/observer_list.h"
#include "base/observer_list_types.h"
#include "chrome/browser/ui/browser.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "ui/gfx/geometry/rect.h"

namespace oint {

// Window state
struct WindowState {
  std::string id;
  gfx::Rect bounds;
  bool is_maximized = false;
  bool is_minimized = false;
  bool is_fullscreen = false;
  std::string workspace_id;
  int split_pane_index = -1;  // -1 if not in split view
};

// Split view state
struct SplitViewState {
  std::string id;
  std::string window_id;
  int pane_count = 2;
  std::vector<std::string> pane_window_ids;
  bool is_horizontal = true;
  std::vector<int> pane_flex_weights;
  int active_pane_index = 0;
};

// Window manager manages browser windows
class OintWindowManager {
 public:
  class Observer : public base::CheckedObserver {
   public:
    virtual void OnWindowCreated(const WindowState& window) = 0;
    virtual void OnWindowClosed(const std::string& window_id) = 0;
    virtual void OnWindowStateChanged(const WindowState& window) = 0;
    virtual void OnSplitViewCreated(const SplitViewState& split) = 0;
    virtual void OnSplitViewClosed(const std::string& split_id) = 0;
  };

  OintWindowManager();
  ~OintWindowManager();

  // Get singleton instance
  static OintWindowManager* Get();

  // Create a new window
  Browser* CreateWindow(Profile* profile,
                       const std::string& workspace_id = "");

  // Close a window
  void CloseWindow(const std::string& window_id);

  // Get window by ID
  Browser* GetWindow(const std::string& window_id) const;

  // Get all windows
  std::vector<Browser*> GetAllWindows() const;

  // Get windows for workspace
  std::vector<Browser*> GetWorkspaceWindows(
      const std::string& workspace_id) const;

  // Set active window
  void SetActiveWindow(const std::string& window_id);

  // Get active window
  Browser* GetActiveWindow() const;

  // Window state management
  void MaximizeWindow(const std::string& window_id);
  void MinimizeWindow(const std::string& window_id);
  void RestoreWindow(const std::string& window_id);
  void ToggleFullscreen(const std::string& window_id);

  // Move window
  void MoveWindow(const std::string& window_id,
                  const gfx::Rect& bounds);

  // Split view management
  std::string CreateSplitView(const std::string& window_id1,
                             const std::string& window_id2,
                             bool horizontal = true);

  void CloseSplitView(const std::string& split_id);

  SplitViewState GetSplitView(const std::string& split_id) const;

  std::vector<SplitViewState> GetAllSplitViews() const;

  // Add window to split view
  void AddWindowToSplitView(const std::string& split_id,
                            const std::string& window_id);

  // Remove window from split view
  void RemoveWindowFromSplitView(const std::string& split_id,
                                 const std::string& window_id);

  // Set split view orientation
  void SetSplitViewOrientation(const std::string& split_id,
                               bool horizontal);

  // Set split view pane flex weight
  void SetSplitViewPaneFlexWeight(const std::string& split_id,
                                  int pane_index,
                                  int weight);

  // Set active pane in split view
  void SetActivePane(const std::string& split_id,
                     int pane_index);

  // Window arrangement
  void TileWindowsHorizontally(const std::vector<std::string>& window_ids);
  void TileWindowsVertically(const std::vector<std::string>& window_ids);
  void CascadeWindows(const std::vector<std::string>& window_ids);

  // Save/restore window state
  std::string SaveWindowState() const;
  void RestoreWindowState(const std::string& state_json);

  // Observer management
  void AddObserver(Observer* observer);
  void RemoveObserver(Observer* observer);

 private:
  void NotifyWindowCreated(const WindowState& window);
  void NotifyWindowClosed(const std::string& window_id);
  void NotifyWindowStateChanged(const WindowState& window);
  void NotifySplitViewCreated(const SplitViewState& split);
  void NotifySplitViewClosed(const std::string& split_id);

  // Generate unique ID
  std::string GenerateId();

  // Windows
  std::vector<WindowState> windows_;
  std::string active_window_id_;

  // Split views
  std::vector<SplitViewState> split_views_;

  // Observer list
  base::ObserverList<Observer> observers_;

  // Singleton instance
  static OintWindowManager* instance_;
};

}  // namespace oint

#endif  // CHROME_BROWSER_OINT_OINT_WINDOW_MANAGER_H_
