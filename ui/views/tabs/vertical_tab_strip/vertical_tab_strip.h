// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_TABS_VERTICAL_TAB_STRIP_VERTICAL_TAB_STRIP_H_
#define CHROME_BROWSER_UI_VIEWS_TABS_VERTICAL_TAB_STRIP_VERTICAL_TAB_STRIP_H_

#include <memory>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "ui/views/controls/button/button.h"
#include "ui/views/controls/textfield/textfield.h"
#include "ui/views/view.h"

namespace oint {

// Vertical tab strip container
class VerticalTabStrip : public views::View,
                         public TabStripModelObserver,
                         public views::ButtonListener {
 public:
  VerticalTabStrip();
  ~VerticalTabStrip() override;

  // TabStripModelObserver
  void OnTabStripModelChanged(
      TabStripModel* tab_strip_model,
      const TabStripModelChange& change,
      const TabStripSelectionChange& selection) override;
  void OnTabChanged(TabStripModel* tab_strip_model,
                    content::WebContents* web_contents,
                    TabChangeType change_type) override;
  void OnTabGroupChanged(TabStripModel* tab_strip_model) override;

  // views::ButtonListener
  void ButtonPressed(views::Button* sender, const ui::Event& event) override;

  // Set the tab strip model to display
  void SetTabStripModel(TabStripModel* tab_strip_model);

  // Get the current tab count
  int GetTabCount() const;

  // Set collapsed state
  void SetCollapsed(bool collapsed);

  // Get collapsed state
  bool IsCollapsed() const;

 private:
  void CreateLayout();
  void UpdateTabList();
  void AddTab(int index, TabStripModel* model);
  void RemoveTab(int index);
  void UpdateTabSelection();
  void ShowTabSearch();
  void HideTabSearch();

  // Tab strip model
  raw_ptr<TabStripModel> tab_strip_model_ = nullptr;

  // UI elements
  raw_ptr<views::View> tab_container_ = nullptr;
  raw_ptr<views::Textfield> search_field_ = nullptr;
  raw_ptr<views::Button> new_tab_button_ = nullptr;
  raw_ptr<views::Button> collapse_button_ = nullptr;

  // Tab list
  std::vector<raw_ptr<views::View>> tabs_;

  // State
  bool collapsed_ = false;
  bool search_visible_ = false;

  // Element identifiers
  static constexpr int kTabContainerElementId = 1001;
  static constexpr int kSearchFieldElementId = 1002;
  static constexpr int kNewTabButtonElementId = 1003;
  static constexpr int kCollapseButtonElementId = 1004;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_TABS_VERTICAL_TAB_STRIP_VERTICAL_TAB_STRIP_H_
