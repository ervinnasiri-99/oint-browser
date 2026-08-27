// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/tabs/vertical_tab_strip/vertical_tab_strip.h"

#include "chrome/browser/ui/views/design_system/base_styles.h"
#include "chrome/browser/ui/views/design_system/design_tokens.h"
#include "chrome/browser/ui/views/design_system/theme_engine.h"
#include "ui/base/interaction/element_identifier.h"
#include "ui/views/controls/button/md_text_button.h"
#include "ui/views/controls/label.h"
#include "ui/views/layout/box_layout.h"

namespace oint {

VerticalTabStrip::VerticalTabStrip() {
  SetIdentifier(kVerticalTabStripElementId);
  CreateLayout();
}

VerticalTabStrip::~VerticalTabStrip() = default;

// TabStripModelObserver
void VerticalTabStrip::OnTabStripModelChanged(
    TabStripModel* tab_strip_model,
    const TabStripModelChange& change,
    const TabStripSelectionChange& selection) {
  switch (change.type) {
    case TabStripModelChange::Type::kInserted:
      for (auto& tab : change.GetInsert()->contents) {
        AddTab(tab.index, tab_strip_model);
      }
      break;
    case TabStripModelChange::Type::kRemoved:
      for (auto& tab : change.GetRemove()->contents) {
        RemoveTab(tab.index);
      }
      break;
    case TabStripModelChange::Type::kMoved:
      // Handle tab move
      UpdateTabList();
      break;
    case TabStripModelChange::Type::kChanged:
      UpdateTabList();
      break;
    case TabStripModelChange::Type::kSelection:
      UpdateTabSelection();
      break;
    default:
      break;
  }
}

void VerticalTabStrip::OnTabChanged(
    TabStripModel* tab_strip_model,
    content::WebContents* web_contents,
    TabChangeType change_type) {
  UpdateTabList();
}

void VerticalTabStrip::OnTabGroupChanged(TabStripModel* tab_strip_model) {
  UpdateTabList();
}

// views::ButtonListener
void VerticalTabStrip::ButtonPressed(views::Button* sender,
                                     const ui::Event& event) {
  if (sender == new_tab_button_) {
    // TODO: Add new tab
  } else if (sender == collapse_button_) {
    SetCollapsed(!collapsed_);
  }
}

void VerticalTabStrip::SetTabStripModel(TabStripModel* tab_strip_model) {
  if (tab_strip_model_) {
    tab_strip_model_->RemoveObserver(this);
  }

  tab_strip_model_ = tab_strip_model;

  if (tab_strip_model_) {
    tab_strip_model_->AddObserver(this);
    UpdateTabList();
  }
}

int VerticalTabStrip::GetTabCount() const {
  return tab_strip_model_ ? tab_strip_model_->count() : 0;
}

void VerticalTabStrip::SetCollapsed(bool collapsed) {
  if (collapsed_ != collapsed) {
    collapsed_ = collapsed;
    // TODO: Animate width change
    PreferredSizeChanged();
  }
}

bool VerticalTabStrip::IsCollapsed() const {
  return collapsed_;
}

void VerticalTabStrip::CreateLayout() {
  auto* layout = SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(kSpacingSm),
      kSpacingXs));

  // Collapse button at top
  collapse_button_ = AddChildView(std::make_unique<views::Button>(this));
  collapse_button_->SetIdentifier(kCollapseButtonElementId);
  collapse_button_->SetPreferredSize(gfx::Size(32, 32));
  collapse_button_->SetTooltipText(u"Collapse sidebar");
  collapse_button_->SetBackground(views::CreateSolidBackground(SK_ColorTRANSPARENT));

  // Tab container
  tab_container_ = AddChildView(std::make_unique<views::View>());
  tab_container_->SetIdentifier(kTabContainerElementId);
  tab_container_->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingXs));

  // Search field (initially hidden)
  search_field_ = AddChildView(std::make_unique<views::Textfield>());
  search_field_->SetIdentifier(kSearchFieldElementId);
  search_field_->SetPlaceholderText(u"Search tabs...");
  search_field_->SetVisible(false);

  // New tab button at bottom
  new_tab_button_ = AddChildView(
      std::make_unique<views::MdTextButton>(this, u"+"));
  new_tab_button_->SetIdentifier(kNewTabButtonElementId);
  new_tab_button_->SetPreferredSize(gfx::Size(32, 32));
  new_tab_button_->SetTooltipText(u"New tab");
}

void VerticalTabStrip::UpdateTabList() {
  // Clear existing tabs
  for (auto* tab : tabs_) {
    tab_container_->RemoveChildView(tab);
  }
  tabs_.clear();

  // Add tabs from model
  if (tab_strip_model_) {
    for (int i = 0; i < tab_strip_model_->count(); ++i) {
      AddTab(i, tab_strip_model_);
    }
  }

  UpdateTabSelection();
}

void VerticalTabStrip::AddTab(int index, TabStripModel* model) {
  // TODO: Create proper tab view with favicon, title, close button
  // For now, create a placeholder
  auto tab_view = std::make_unique<views::View>();
  tab_view->SetPreferredSize(gfx::Size(
      collapsed_ ? 48 : kSidebarWidthExpanded - kSpacingSm * 2,
      kTabHeight));

  // Add tab background
  auto* background = views::CreateSolidBackground(
      GetPalette().background_tertiary);
  tab_view->SetBackground(std::move(background));

  // Add to container
  auto* raw_tab_view = tab_container_->AddChildView(std::move(tab_view));
  tabs_.insert(tabs_.begin() + index, raw_tab_view);
}

void VerticalTabStrip::RemoveTab(int index) {
  if (index >= 0 && index < static_cast<int>(tabs_.size())) {
    tab_container_->RemoveChildView(tabs_[index]);
    tabs_.erase(tabs_.begin() + index);
  }
}

void VerticalTabStrip::UpdateTabSelection() {
  if (!tab_strip_model_) {
    return;
  }

  int active_index = tab_strip_model_->active_index();
  for (int i = 0; i < static_cast<int>(tabs_.size()); ++i) {
    if (tabs_[i]) {
      bool is_active = (i == active_index);
      // TODO: Update tab appearance based on active state
    }
  }
}

void VerticalTabStrip::ShowTabSearch() {
  search_visible_ = true;
  search_field_->SetVisible(true);
  search_field_->RequestFocus();
}

void VerticalTabStrip::HideTabSearch() {
  search_visible_ = false;
  search_field_->SetVisible(false);
  search_field_->SetText(u"");
}

}  // namespace oint
