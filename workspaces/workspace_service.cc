// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/workspaces/workspace_service.h"

#include <algorithm>

#include "base/no_destructor.h"
#include "base/strings/string_util.h"
#include "chrome/browser/ui/views/design_system/design_tokens.h"

namespace oint {

// Static instance
WorkspaceService* WorkspaceService::instance_ = nullptr;

WorkspaceService::WorkspaceService() {
  instance_ = this;
  CreateDefaultWorkspaces();
  LoadWorkspaceState();
}

WorkspaceService::~WorkspaceService() {
  SaveWorkspaceState();
  instance_ = nullptr;
}

// Static getter
WorkspaceService* WorkspaceService::Get() {
  if (!instance_) {
    static base::NoDestructor<WorkspaceService> instance;
    instance_ = instance.get();
  }
  return instance_;
}

Workspace WorkspaceService::CreateWorkspace(const std::u16string& name,
                                           SkColor color,
                                           const std::string& emoji) {
  Workspace workspace;
  workspace.id = GenerateWorkspaceId();
  workspace.name = name;
  workspace.color = color;
  workspace.emoji = emoji;
  workspace.created_at = base::Time::Now();
  workspace.updated_at = workspace.created_at;
  workspace.last_used_at = workspace.created_at;

  workspaces_.push_back(workspace);
  NotifyWorkspaceCreated(workspace);

  return workspace;
}

void WorkspaceService::UpdateWorkspace(const Workspace& workspace) {
  auto it = std::find_if(workspaces_.begin(), workspaces_.end(),
                         [&workspace](const Workspace& w) {
                           return w.id == workspace.id;
                         });

  if (it != workspaces_.end()) {
    it->updated_at = base::Time::Now();
    NotifyWorkspaceUpdated(*it);
  }
}

void WorkspaceService::DeleteWorkspace(const std::string& workspace_id) {
  auto it = std::find_if(workspaces_.begin(), workspaces_.end(),
                         [&workspace_id](const Workspace& w) {
                           return w.id == workspace_id;
                         });

  if (it != workspaces_.end()) {
    // Don't delete default workspaces
    if (it->is_default) {
      return;
    }

    workspaces_.erase(it);
    NotifyWorkspaceDeleted(workspace_id);

    // If we deleted the active workspace, switch to default
    if (active_workspace_id_ == workspace_id) {
      for (const auto& ws : workspaces_) {
        if (ws.is_default) {
          SetActiveWorkspace(ws.id);
          break;
        }
      }
    }
  }
}

Workspace WorkspaceService::GetWorkspace(const std::string& workspace_id) const {
  auto it = std::find_if(workspaces_.begin(), workspaces_.end(),
                         [&workspace_id](const Workspace& w) {
                           return w.id == workspace_id;
                         });

  if (it != workspaces_.end()) {
    return *it;
  }

  return Workspace();
}

std::vector<Workspace> WorkspaceService::GetAllWorkspaces() const {
  return workspaces_;
}

std::vector<Workspace> WorkspaceService::GetFavoriteWorkspaces() const {
  std::vector<Workspace> favorites;
  for (const auto& workspace : workspaces_) {
    if (workspace.is_favorite) {
      favorites.push_back(workspace);
    }
  }
  return favorites;
}

void WorkspaceService::SetActiveWorkspace(const std::string& workspace_id) {
  if (active_workspace_id_ != workspace_id) {
    active_workspace_id_ = workspace_id;

    // Mark workspace as used
    auto it = std::find_if(workspaces_.begin(), workspaces_.end(),
                           [&workspace_id](const Workspace& w) {
                             return w.id == workspace_id;
                           });
    if (it != workspaces_.end()) {
      it->MarkAsUsed();
    }

    NotifyActiveWorkspaceChanged(workspace_id);
  }
}

const std::string& WorkspaceService::GetActiveWorkspaceId() const {
  return active_workspace_id_;
}

void WorkspaceService::ToggleFavorite(const std::string& workspace_id) {
  auto it = std::find_if(workspaces_.begin(), workspaces_.end(),
                         [&workspace_id](const Workspace& w) {
                           return w.id == workspace_id;
                         });

  if (it != workspaces_.end()) {
    it->is_favorite = !it->is_favorite;
    it->updated_at = base::Time::Now();
    NotifyWorkspaceUpdated(*it);
  }
}

void WorkspaceService::ReorderWorkspace(const std::string& workspace_id,
                                        int new_order) {
  auto it = std::find_if(workspaces_.begin(), workspaces_.end(),
                         [&workspace_id](const Workspace& w) {
                           return w.id == workspace_id;
                         });

  if (it != workspaces_.end()) {
    it->sort_order = new_order;
    it->updated_at = base::Time::Now();
    NotifyWorkspaceUpdated(*it);
  }
}

void WorkspaceService::AddTabToWorkspace(const std::string& workspace_id,
                                         const std::string& tab_id) {
  auto it = std::find_if(workspaces_.begin(), workspaces_.end(),
                         [&workspace_id](const Workspace& w) {
                           return w.id == workspace_id;
                         });

  if (it != workspaces_.end()) {
    // Check if tab already exists
    auto tab_it = std::find(it->tab_ids.begin(), it->tab_ids.end(), tab_id);
    if (tab_it == it->tab_ids.end()) {
      it->tab_ids.push_back(tab_id);
      it->updated_at = base::Time::Now();
      NotifyWorkspaceUpdated(*it);
    }
  }
}

void WorkspaceService::RemoveTabFromWorkspace(const std::string& workspace_id,
                                              const std::string& tab_id) {
  auto it = std::find_if(workspaces_.begin(), workspaces_.end(),
                         [&workspace_id](const Workspace& w) {
                           return w.id == workspace_id;
                         });

  if (it != workspaces_.end()) {
    auto tab_it = std::find(it->tab_ids.begin(), it->tab_ids.end(), tab_id);
    if (tab_it != it->tab_ids.end()) {
      it->tab_ids.erase(tab_it);
      it->updated_at = base::Time::Now();
      NotifyWorkspaceUpdated(*it);
    }
  }
}

void WorkspaceService::AddBookmarkToWorkspace(const std::string& workspace_id,
                                              const std::string& bookmark_id) {
  auto it = std::find_if(workspaces_.begin(), workspaces_.end(),
                         [&workspace_id](const Workspace& w) {
                           return w.id == workspace_id;
                         });

  if (it != workspaces_.end()) {
    auto bookmark_it = std::find(it->bookmark_ids.begin(),
                                 it->bookmark_ids.end(), bookmark_id);
    if (bookmark_it == it->bookmark_ids.end()) {
      it->bookmark_ids.push_back(bookmark_id);
      it->updated_at = base::Time::Now();
      NotifyWorkspaceUpdated(*it);
    }
  }
}

void WorkspaceService::RemoveBookmarkFromWorkspace(
    const std::string& workspace_id,
    const std::string& bookmark_id) {
  auto it = std::find_if(workspaces_.begin(), workspaces_.end(),
                         [&workspace_id](const Workspace& w) {
                           return w.id == workspace_id;
                         });

  if (it != workspaces_.end()) {
    auto bookmark_it = std::find(it->bookmark_ids.begin(),
                                 it->bookmark_ids.end(), bookmark_id);
    if (bookmark_it != it->bookmark_ids.end()) {
      it->bookmark_ids.erase(bookmark_it);
      it->updated_at = base::Time::Now();
      NotifyWorkspaceUpdated(*it);
    }
  }
}

void WorkspaceService::SaveWorkspaceState() {
  // TODO: Save workspace state to disk
  // This will serialize all workspaces to JSON and save to user data directory
}

void WorkspaceService::LoadWorkspaceState() {
  // TODO: Load workspace state from disk
  // This will deserialize workspaces from JSON in user data directory
}

void WorkspaceService::AddObserver(Observer* observer) {
  observers_.AddObserver(observer);
}

void WorkspaceService::RemoveObserver(Observer* observer) {
  observers_.RemoveObserver(observer);
}

void WorkspaceService::NotifyWorkspaceCreated(const Workspace& workspace) {
  for (Observer& observer : observers_) {
    observer.OnWorkspaceCreated(workspace);
  }
}

void WorkspaceService::NotifyWorkspaceUpdated(const Workspace& workspace) {
  for (Observer& observer : observers_) {
    observer.OnWorkspaceUpdated(workspace);
  }
}

void WorkspaceService::NotifyWorkspaceDeleted(
    const std::string& workspace_id) {
  for (Observer& observer : observers_) {
    observer.OnWorkspaceDeleted(workspace_id);
  }
}

void WorkspaceService::NotifyActiveWorkspaceChanged(
    const std::string& workspace_id) {
  for (Observer& observer : observers_) {
    observer.OnActiveWorkspaceChanged(workspace_id);
  }
}

void WorkspaceService::CreateDefaultWorkspaces() {
  // Personal workspace
  Workspace personal;
  personal.id = "personal";
  personal.name = u"Personal";
  personal.color = kColorWorkspacePersonal;
  personal.emoji = "🏠";
  personal.is_default = true;
  personal.sort_order = 0;
  workspaces_.push_back(personal);

  // Work workspace
  Workspace work;
  work.id = "work";
  work.name = u"Work";
  work.color = kColorWorkspaceWork;
  work.emoji = "💼";
  work.is_default = true;
  work.sort_order = 1;
  workspaces_.push_back(work);

  // Development workspace
  Workspace dev;
  dev.id = "development";
  dev.name = u"Development";
  dev.color = kColorWorkspaceDevelopment;
  dev.emoji = "💻";
  dev.is_default = true;
  dev.sort_order = 2;
  workspaces_.push_back(dev);

  // Research workspace
  Workspace research;
  research.id = "research";
  research.name = u"Research";
  research.color = kColorWorkspaceResearch;
  research.emoji = "📚";
  research.is_default = true;
  research.sort_order = 3;
  workspaces_.push_back(research);

  // Set default active workspace
  active_workspace_id_ = "personal";
}

// Helper function to generate workspace IDs
std::string GenerateWorkspaceId() {
  static int counter = 0;
  return "workspace_" + std::to_string(counter++);
}

}  // namespace oint
