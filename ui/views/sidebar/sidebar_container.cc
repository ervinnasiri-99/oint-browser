// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/sidebar/sidebar_container.h"

#include "chrome/browser/ui/views/design_system/base_styles.h"
#include "chrome/browser/ui/views/design_system/design_tokens.h"
#include "chrome/browser/ui/views/design_system/theme_engine.h"
#include "ui/base/interaction/element_identifier.h"
#include "ui/views/controls/button/md_text_button.h"
#include "ui/views/layout/box_layout.h"

namespace oint {

SidebarContainer::SidebarContainer() {
  SetIdentifier(kSidebarContainerElementId);
  CreateLayout();
}

SidebarContainer::~SidebarContainer() = default;

void SidebarContainer::ButtonPressed(views::Button* sender,
                                     const ui::Event& event) {
  if (sender == expand_button_) {
    Toggle();
  }
}

void SidebarContainer::Layout() {
  views::View::Layout();
}

void SidebarContainer::OnMouseEntered(const ui::MouseEvent& event) {
  if (mode_ == SidebarMode::kHover || mode_ == SidebarMode::kAutoHide) {
    hovered_ = true;
    Expand();
  }
}

void SidebarContainer::OnMouseExited(const ui::MouseEvent& event) {
  if (mode_ == SidebarMode::kHover || mode_ == SidebarMode::kAutoHide) {
    hovered_ = false;
    Collapse();
  }
}

void SidebarContainer::SetMode(SidebarMode mode) {
  if (mode_ != mode) {
    mode_ = mode;
    UpdateModuleList();
  }
}

SidebarMode SidebarContainer::GetMode() const {
  return mode_;
}

void SidebarContainer::Toggle() {
  if (expanded_) {
    Collapse();
  } else {
    Expand();
  }
}

void SidebarContainer::AddModule(SidebarModuleType type) {
  // TODO: Create and add the appropriate module view
  // For now, just add a placeholder
  auto module_view = std::make_unique<views::View>();
  module_view->SetPreferredSize(gfx::Size(
      expanded_ ? width_ - kSpacingSm * 2 : kSidebarWidthCollapsed,
      48));
  auto* raw_module = module_container_->AddChildView(std::move(module_view));
  modules_.push_back(raw_module);
}

void SidebarContainer::RemoveModule(SidebarModuleType type) {
  // TODO: Find and remove the module view
}

void SidebarContainer::SetActiveModule(SidebarModuleType type) {
  if (active_module_ != type) {
    active_module_ = type;
    HideAllModules();
    ShowModule(type);
  }
}

SidebarMode SidebarContainer::GetActiveModule() const {
  return active_module_;
}

void SidebarContainer::SetWidth(int width) {
  width_ = std::clamp(width, kSidebarWidthCollapsed, kSidebarWidthMax);
  PreferredSizeChanged();
}

int SidebarContainer::GetWidth() const {
  return expanded_ ? width_ : kSidebarWidthCollapsed;
}

int SidebarContainer::GetExpandedWidth() const {
  return width_;
}

void SidebarContainer::CreateLayout() {
  SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(kSpacingSm),
      kSpacingXs));

  // Module list (icons when collapsed, full when expanded)
  module_list_ = AddChildView(std::make_unique<views::View>());
  module_list_->SetIdentifier(kModuleListElementId);
  module_list_->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingXs));

  // Module container (content area)
  module_container_ = AddChildView(std::make_unique<views::View>());
  module_container_->SetIdentifier(kModuleContainerElementId);
  module_container_->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingXs));

  // Expand/collapse button at bottom
  expand_button_ = AddChildView(
      std::make_unique<views::MdTextButton>(this, u"←"));
  expand_button_->SetIdentifier(kExpandButtonElementId);
  expand_button_->SetPreferredSize(gfx::Size(32, 32));
  expand_button_->SetTooltipText(u"Collapse sidebar");
}

void SidebarContainer::UpdateModuleList() {
  // TODO: Update module list based on mode and active module
  // This will populate the sidebar with appropriate icons/buttons
}

void SidebarContainer::ShowModule(SidebarModuleType type) {
  // TODO: Show the content for the specified module
}

void SidebarContainer::HideAllModules() {
  // TODO: Hide all module content
}

void SidebarContainer::Expand() {
  if (!expanded_) {
    expanded_ = true;
    // TODO: Animate width expansion
    PreferredSizeChanged();
  }
}

void SidebarContainer::Collapse() {
  if (expanded_) {
    expanded_ = false;
    // TODO: Animate width collapse
    PreferredSizeChanged();
  }
}

}  // namespace oint
