// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_SIDEBAR_WORKSPACE_SWITCHER_H_
#define CHROME_BROWSER_UI_VIEWS_SIDEBAR_WORKSPACE_SWITCHER_H_

#include <memory>
#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "ui/views/controls/button/button.h"
#include "ui/views/view.h"

namespace oint {

// Workspace data structure
struct Workspace {
  std::string id;
  std::u16string name;
  SkColor color;
  std::string emoji;
  bool is_default = false;
};

// Workspace switcher module for sidebar
class WorkspaceSwitcher : public views::View,
                          public views::ButtonListener {
 public:
  WorkspaceSwitcher();
  ~WorkspaceSwitcher() override;

  // views::ButtonListener
  void ButtonPressed(views::Button* sender, const ui::Event& event) override;

  // views::View
  void Layout() override;

  // Add a workspace
  void AddWorkspace(const Workspace& workspace);

  // Remove a workspace
  void RemoveWorkspace(const std::string& id);

  // Set active workspace
  void SetActiveWorkspace(const std::string& id);

  // Get active workspace
  const std::string& GetActiveWorkspace() const;

  // Get all workspaces
  const std::vector<Workspace>& GetWorkspaces() const;

  // Set collapsed state (for sidebar)
  void SetCollapsed(bool collapsed);

 private:
  void CreateLayout();
  void UpdateWorkspaceList();
  void CreateWorkspaceButton(const Workspace& workspace);
  void ShowCreateWorkspaceDialog();

  // UI elements
  raw_ptr<views::View> workspace_list_ = nullptr;
  raw_ptr<views::Button> create_workspace_button_ = nullptr;

  // Workspaces
  std::vector<Workspace> workspaces_;
  std::string active_workspace_id_;

  // State
  bool collapsed_ = false;

  // Element identifiers
  static constexpr int kWorkspaceListElementId = 4001;
  static constexpr int kCreateWorkspaceButtonElementId = 4002;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_SIDEBAR_WORKSPACE_SWITCHER_H_
