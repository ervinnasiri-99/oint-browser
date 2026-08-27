// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_SIDEBAR_SIDEBAR_CONTAINER_H_
#define CHROME_BROWSER_UI_VIEWS_SIDEBAR_SIDEBAR_CONTAINER_H_

#include <memory>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "ui/views/controls/button/button.h"
#include "ui/views/view.h"

namespace oint {

// Sidebar mode options
enum class SidebarMode {
  kAlwaysVisible,
  kHover,
  kAutoHide,
  kCompact,
  kHidden,
};

// Sidebar module types
enum class SidebarModuleType {
  kWorkspaceSwitcher,
  kTabs,
  kBookmarks,
  kHistory,
  kNotes,
  kDownloads,
  kMedia,
  kCollections,
  kCommands,
};

// Sidebar container that manages sidebar modules
class SidebarContainer : public views::View,
                         public views::ButtonListener {
 public:
  SidebarContainer();
  ~SidebarContainer() override;

  // views::ButtonListener
  void ButtonPressed(views::Button* sender, const ui::Event& event) override;

  // views::View
  void Layout() override;
  void OnMouseEntered(const ui::MouseEvent& event) override;
  void OnMouseExited(const ui::MouseEvent& event) override;

  // Set sidebar mode
  void SetMode(SidebarMode mode);

  // Get sidebar mode
  SidebarMode GetMode() const;

  // Toggle sidebar visibility
  void Toggle();

  // Add a module to the sidebar
  void AddModule(SidebarModuleType type);

  // Remove a module from the sidebar
  void RemoveModule(SidebarModuleType type);

  // Set active module
  void SetActiveModule(SidebarModuleType type);

  // Get active module
  SidebarMode GetActiveModule() const;

  // Set sidebar width
  void SetWidth(int width);

  // Get sidebar width
  int GetWidth() const;

  // Get expanded width
  int GetExpandedWidth() const;

 private:
  void CreateLayout();
  void UpdateModuleList();
  void ShowModule(SidebarModuleType type);
  void HideAllModules();
  void Expand();
  void Collapse();

  // UI elements
  raw_ptr<views::View> module_container_ = nullptr;
  raw_ptr<views::View> module_list_ = nullptr;
  raw_ptr<views::Button> expand_button_ = nullptr;

  // Modules
  std::vector<raw_ptr<views::View>> modules_;

  // State
  SidebarMode mode_ = SidebarMode::kAlwaysVisible;
  SidebarModuleType active_module_ = SidebarModuleType::kWorkspaceSwitcher;
  int width_ = kSidebarWidthExpanded;
  bool expanded_ = true;
  bool hovered_ = false;

  // Element identifiers
  static constexpr int kModuleContainerElementId = 3001;
  static constexpr int kModuleListElementId = 3002;
  static constexpr int kExpandButtonElementId = 3003;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_SIDEBAR_SIDEBAR_CONTAINER_H_
