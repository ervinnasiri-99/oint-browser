// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_WORKSPACES_WORKSPACE_SERVICE_H_
#define CHROME_BROWSER_WORKSPACES_WORKSPACE_SERVICE_H_

#include <memory>
#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "base/observer_list.h"
#include "base/observer_list_types.h"
#include "chrome/browser/workspaces/workspace.h"

namespace oint {

// Workspace service manages workspace operations
class WorkspaceService {
 public:
  class Observer : public base::CheckedObserver {
   public:
    virtual void OnWorkspaceCreated(const Workspace& workspace) = 0;
    virtual void OnWorkspaceUpdated(const Workspace& workspace) = 0;
    virtual void OnWorkspaceDeleted(const std::string& workspace_id) = 0;
    virtual void OnActiveWorkspaceChanged(const std::string& workspace_id) = 0;
  };

  WorkspaceService();
  ~WorkspaceService();

  // Get singleton instance
  static WorkspaceService* Get();

  // Create a new workspace
  Workspace CreateWorkspace(const std::u16string& name,
                           SkColor color = SK_ColorTRANSPARENT,
                           const std::string& emoji = "");

  // Update workspace
  void UpdateWorkspace(const Workspace& workspace);

  // Delete workspace
  void DeleteWorkspace(const std::string& workspace_id);

  // Get workspace by ID
  Workspace GetWorkspace(const std::string& workspace_id) const;

  // Get all workspaces
  std::vector<Workspace> GetAllWorkspaces() const;

  // Get favorite workspaces
  std::vector<Workspace> GetFavoriteWorkspaces() const;

  // Set active workspace
  void SetActiveWorkspace(const std::string& workspace_id);

  // Get active workspace
  const std::string& GetActiveWorkspaceId() const;

  // Toggle workspace favorite
  void ToggleFavorite(const std::string& workspace_id);

  // Reorder workspace
  void ReorderWorkspace(const std::string& workspace_id, int new_order);

  // Add tab to workspace
  void AddTabToWorkspace(const std::string& workspace_id,
                         const std::string& tab_id);

  // Remove tab from workspace
  void RemoveTabFromWorkspace(const std::string& workspace_id,
                              const std::string& tab_id);

  // Add bookmark to workspace
  void AddBookmarkToWorkspace(const std::string& workspace_id,
                              const std::string& bookmark_id);

  // Remove bookmark from workspace
  void RemoveBookmarkFromWorkspace(const std::string& workspace_id,
                                   const std::string& bookmark_id);

  // Save workspace state
  void SaveWorkspaceState();

  // Load workspace state
  void LoadWorkspaceState();

  // Observer management
  void AddObserver(Observer* observer);
  void RemoveObserver(Observer* observer);

 private:
  void NotifyWorkspaceCreated(const Workspace& workspace);
  void NotifyWorkspaceUpdated(const Workspace& workspace);
  void NotifyWorkspaceDeleted(const std::string& workspace_id);
  void NotifyActiveWorkspaceChanged(const std::string& workspace_id);

  // Workspaces
  std::vector<Workspace> workspaces_;
  std::string active_workspace_id_;

  // Default workspaces
  void CreateDefaultWorkspaces();

  // Observer list
  base::ObserverList<Observer> observers_;

  // Singleton instance
  static WorkspaceService* instance_;
};

}  // namespace oint

#endif  // CHROME_BROWSER_WORKSPACES_WORKSPACE_SERVICE_H_
