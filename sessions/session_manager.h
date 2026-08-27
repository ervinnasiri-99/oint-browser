// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_SESSIONS_SESSION_MANAGER_H_
#define CHROME_BROWSER_SESSIONS_SESSION_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "base/observer_list.h"
#include "base/observer_list_types.h"
#include "base/timer/timer.h"
#include "chrome/browser/sessions/session.h"

namespace oint {

// Session manager manages session operations
class SessionManager {
 public:
  class Observer : public base::CheckedObserver {
   public:
    virtual void OnSessionCreated(const Session& session) = 0;
    virtual void OnSessionUpdated(const Session& session) = 0;
    virtual void OnSessionDeleted(const std::string& session_id) = 0;
    virtual void OnSessionRestored(const Session& session) = 0;
    virtual void OnAutoSaveCompleted(const Session& session) = 0;
  };

  SessionManager();
  ~SessionManager();

  // Get singleton instance
  static SessionManager* Get();

  // Create a new session
  Session CreateSession(const std::u16string& name = u"",
                       const std::string& workspace_id = "");

  // Save current session
  Session SaveCurrentSession(const std::u16string& name = u"");

  // Auto-save session (periodic)
  void AutoSaveSession();

  // Restore a session
  void RestoreSession(const std::string& session_id);

  // Delete a session
  void DeleteSession(const std::string& session_id);

  // Get session by ID
  Session GetSession(const std::string& session_id) const;

  // Get all sessions
  std::vector<Session> GetAllSessions() const;

  // Get named sessions
  std::vector<Session> GetNamedSessions() const;

  // Get auto-saved sessions
  std::vector<Session> GetAutoSavedSessions() const;

  // Get sessions for workspace
  std::vector<Session> GetWorkspaceSessions(
      const std::string& workspace_id) const;

  // Get recent sessions
  std::vector<Session> GetRecentSessions(int count = 10) const;

  // Search sessions
  std::vector<Session> SearchSessions(const std::u16string& query) const;

  // Update session
  void UpdateSession(const Session& session);

  // Rename session
  void RenameSession(const std::string& session_id,
                     const std::u16string& new_name);

  // Export session
  std::string ExportSession(const std::string& session_id) const;

  // Import session
  Session ImportSession(const std::string& json);

  // Enable/disable auto-save
  void SetAutoSaveEnabled(bool enabled);
  bool IsAutoSaveEnabled() const;

  // Set auto-save interval (in minutes)
  void SetAutoSaveInterval(int minutes);
  int GetAutoSaveInterval() const;

  // Get last auto-save time
  base::Time GetLastAutoSaveTime() const;

  // Save session state to disk
  void SaveSessionState();

  // Load session state from disk
  void LoadSessionState();

  // Observer management
  void AddObserver(Observer* observer);
  void RemoveObserver(Observer* observer);

 private:
  void NotifySessionCreated(const Session& session);
  void NotifySessionUpdated(const Session& session);
  void NotifySessionDeleted(const std::string& session_id);
  void NotifySessionRestored(const Session& session);
  void NotifyAutoSaveCompleted(const Session& session);

  // Generate unique session ID
  std::string GenerateSessionId();

  // Sessions storage
  std::vector<Session> sessions_;

  // Current session
  Session current_session_;

  // Auto-save settings
  bool auto_save_enabled_ = true;
  int auto_save_interval_minutes_ = 5;
  base::Time last_auto_save_time_;
  base::RepeatingTimer auto_save_timer_;

  // Observer list
  base::ObserverList<Observer> observers_;

  // Singleton instance
  static SessionManager* instance_;
};

}  // namespace oint

#endif  // CHROME_BROWSER_SESSIONS_SESSION_MANAGER_H_
