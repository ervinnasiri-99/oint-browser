// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/sidebar/workspace_switcher.h"

#include "chrome/browser/ui/views/design_system/base_styles.h"
#include "chrome/browser/ui/views/design_system/design_tokens.h"
#include "chrome/browser/ui/views/design_system/theme_engine.h"
#include "ui/base/interaction/element_identifier.h"
#include "ui/views/controls/button/md_text_button.h"
#include "ui/views/controls/label.h"
#include "ui/views/layout/box_layout.h"

namespace oint {

WorkspaceSwitcher::WorkspaceSwitcher() {
  SetIdentifier(kWorkspaceSwitcherElementId);
  CreateLayout();

  // Add default workspaces
  Workspace personal;
  personal.id = "personal";
  personal.name = u"Personal";
  personal.color = kColorWorkspacePersonal;
  personal.emoji = "🏠";
  personal.is_default = true;
  AddWorkspace(personal);

  Workspace work;
  work.id = "work";
  work.name = u"Work";
  work.color = kColorWorkspaceWork;
  work.emoji = "💼";
  AddWorkspace(work);

  Workspace dev;
  dev.id = "development";
  dev.name = u"Development";
  dev.color = kColorWorkspaceDevelopment;
  dev.emoji = "💻";
  AddWorkspace(dev);

  Workspace research;
  research.id = "research";
  research.name = u"Research";
  research.color = kColorWorkspaceResearch;
  research.emoji = "📚";
  AddWorkspace(research);

  // Set default active workspace
  SetActiveWorkspace("personal");
}

WorkspaceSwitcher::~WorkspaceSwitcher() = default;

void WorkspaceSwitcher::ButtonPressed(views::Button* sender,
                                      const ui::Event& event) {
  // Find which workspace button was clicked
  for (size_t i = 0; i < workspaces_.size(); ++i) {
    // TODO: Match sender to workspace button
  }

  if (sender == create_workspace_button_) {
    ShowCreateWorkspaceDialog();
  }
}

void WorkspaceSwitcher::Layout() {
  views::View::Layout();
}

void WorkspaceSwitcher::AddWorkspace(const Workspace& workspace) {
  workspaces_.push_back(workspace);
  CreateWorkspaceButton(workspace);
}

void WorkspaceSwitcher::RemoveWorkspace(const std::string& id) {
  auto it = std::find_if(workspaces_.begin(), workspaces_.end(),
                         [&id](const Workspace& w) { return w.id == id; });
  if (it != workspaces_.end()) {
    workspaces_.erase(it);
    UpdateWorkspaceList();
  }
}

void WorkspaceSwitcher::SetActiveWorkspace(const std::string& id) {
  if (active_workspace_id_ != id) {
    active_workspace_id_ = id;
    UpdateWorkspaceList();
    // TODO: Notify observers of workspace change
  }
}

const std::string& WorkspaceSwitcher::GetActiveWorkspace() const {
  return active_workspace_id_;
}

const std::vector<Workspace>& WorkspaceSwitcher::GetWorkspaces() const {
  return workspaces_;
}

void WorkspaceSwitcher::SetCollapsed(bool collapsed) {
  if (collapsed_ != collapsed) {
    collapsed_ = collapsed;
    UpdateWorkspaceList();
  }
}

void WorkspaceSwitcher::CreateLayout() {
  SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingXs));

  // Workspace list
  workspace_list_ = AddChildView(std::make_unique<views::View>());
  workspace_list_->SetIdentifier(kWorkspaceListElementId);
  workspace_list_->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingXs));

  // Create workspace button
  create_workspace_button_ = AddChildView(
      std::make_unique<views::MdTextButton>(this, u"+"));
  create_workspace_button_->SetIdentifier(kCreateWorkspaceButtonElementId);
  create_workspace_button_->SetPreferredSize(gfx::Size(32, 32));
  create_workspace_button_->SetTooltipText(u"Create workspace");
  create_workspace_button_->SetBackground(
      views::CreateSolidBackground(SK_ColorTRANSPARENT));
}

void WorkspaceSwitcher::UpdateWorkspaceList() {
  // Clear existing buttons
  for (auto* child : workspace_list_->children()) {
    workspace_list_->RemoveChildView(child);
  }

  // Recreate workspace buttons
  for (const auto& workspace : workspaces_) {
    CreateWorkspaceButton(workspace);
  }
}

void WorkspaceSwitcher::CreateWorkspaceButton(const Workspace& workspace) {
  auto button = std::make_unique<views::Button>(this);
  button->SetPreferredSize(gfx::Size(
      collapsed_ ? 32 : 200,
      collapsed_ ? 32 : 40));
  button->SetTooltipText(workspace.name);

  // Add workspace indicator (color circle or emoji)
  auto indicator = std::make_unique<views::View>();
  indicator->SetPreferredSize(gfx::Size(8, 8));
  indicator->SetBackground(views::CreateSolidBackground(workspace.color));
  button->AddChildView(std::move(indicator));

  // Add workspace name (when expanded)
  if (!collapsed_) {
    auto label = std::make_unique<views::Label>(workspace.name);
    label->SetTextStyle(views::Label::Style::kPrimary);
    label->SetFontList(gfx::FontList().DeriveWithSize(kFontSizeSm));
    label->SetHorizontalAlignment(gfx::ALIGN_LEFT);
    button->AddChildView(std::move(label));
  }

  // Highlight if active
  if (workspace.id == active_workspace_id_) {
    button->SetBackground(views::CreateSolidBackground(
        SkColorSetA(workspace.color, 0x20)));
  }

  workspace_list_->AddChildView(std::move(button));
}

void WorkspaceSwitcher::ShowCreateWorkspaceDialog() {
  // TODO: Show dialog to create new workspace
  // Should ask for:
  // - Name
  // - Color
  // - Emoji (optional)
}

}  // namespace oint
