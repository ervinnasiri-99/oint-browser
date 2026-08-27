// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/sessions/session_manager.h"

#include <algorithm>

#include "base/no_destructor.h"
#include "base/task/task_traits.h"
#include "base/task/sequenced_task_runner.h"

namespace oint {

// Static instance
SessionManager* SessionManager::instance_ = nullptr;

SessionManager::SessionManager() {
  instance_ = this;
  LoadSessionState();

  // Start auto-save timer if enabled
  if (auto_save_enabled_) {
    auto_save_timer_.Start(
        FROM_HERE,
        base::Minutes(auto_save_interval_minutes_),
        this,
        &SessionManager::AutoSaveSession);
  }
}

SessionManager::~SessionManager() {
  SaveSessionState();
  auto_save_timer_.Stop();
  instance_ = nullptr;
}

// Static getter
SessionManager* SessionManager::Get() {
  if (!instance_) {
    static base::NoDestructor<SessionManager> instance;
    instance_ = instance.get();
  }
  return instance_;
}

Session SessionManager::CreateSession(const std::u16string& name,
                                      const std::string& workspace_id) {
  Session session;
  session.id = GenerateSessionId();
  session.name = name;
  session.workspace_id = workspace_id;
  session.created_at = base::Time::Now();
  session.updated_at = session.created_at;
  session.last_used_at = session.created_at;
  session.source = "manual";

  // Create a default window
  SessionWindow window;
  window.id = "window_0";
  window.bounds = gfx::Rect(100, 100, 1280, 720);
  session.windows.push_back(window);

  sessions_.push_back(session);
  current_session_ = session;

  NotifySessionCreated(session);

  return session;
}

Session SessionManager::SaveCurrentSession(const std::u16string& name) {
  Session session = current_session_;
  session.id = GenerateSessionId();
  session.name = name;
  session.is_named = !name.empty();
  session.updated_at = base::Time::Now();
  session.last_used_at = session.updated_at;

  sessions_.push_back(session);
  NotifySessionCreated(session);

  return session;
}

void SessionManager::AutoSaveSession() {
  if (!auto_save_enabled_) {
    return;
  }

  // Save current session as auto-saved
  Session session = current_session_;
  session.id = GenerateSessionId();
  session.is_auto_saved = true;
  session.updated_at = base::Time::Now();
  session.last_used_at = session.updated_at;
  session.source = "auto";

  // Remove old auto-saved sessions (keep only last 5)
  std::vector<Session> auto_saved = GetAutoSavedSessions();
  if (auto_saved.size() >= 5) {
    // Sort by time (oldest first)
    std::sort(auto_saved.begin(), auto_saved.end(),
              [](const Session& a, const Session& b) {
                return a.created_at < b.created_at;
              });

    // Delete oldest auto-saved sessions
    for (size_t i = 0; i <= auto_saved.size() - 5; ++i) {
      DeleteSession(auto_saved[i].id);
    }
  }

  sessions_.push_back(session);
  last_auto_save_time_ = base::Time::Now();

  NotifyAutoSaveCompleted(session);
}

void SessionManager::RestoreSession(const std::string& session_id) {
  Session session = GetSession(session_id);
  if (session.id.empty()) {
    return;
  }

  session.last_used_at = base::Time::Now();
  current_session_ = session;

  NotifySessionRestored(session);
}

void SessionManager::DeleteSession(const std::string& session_id) {
  auto it = std::find_if(sessions_.begin(), sessions_.end(),
                         [&session_id](const Session& s) {
                           return s.id == session_id;
                         });

  if (it != sessions_.end()) {
    sessions_.erase(it);
    NotifySessionDeleted(session_id);
  }
}

Session SessionManager::GetSession(const std::string& session_id) const {
  auto it = std::find_if(sessions_.begin(), sessions_.end(),
                         [&session_id](const Session& s) {
                           return s.id == session_id;
                         });

  if (it != sessions_.end()) {
    return *it;
  }

  return Session();
}

std::vector<Session> SessionManager::GetAllSessions() const {
  return sessions_;
}

std::vector<Session> SessionManager::GetNamedSessions() const {
  std::vector<Session> named;
  for (const auto& session : sessions_) {
    if (session.is_named) {
      named.push_back(session);
    }
  }
  return named;
}

std::vector<Session> SessionManager::GetAutoSavedSessions() const {
  std::vector<Session> auto_saved;
  for (const auto& session : sessions_) {
    if (session.is_auto_saved) {
      auto_saved.push_back(session);
    }
  }
  return auto_saved;
}

std::vector<Session> SessionManager::GetWorkspaceSessions(
    const std::string& workspace_id) const {
  std::vector<Session> workspace_sessions;
  for (const auto& session : sessions_) {
    if (session.workspace_id == workspace_id) {
      workspace_sessions.push_back(session);
    }
  }
  return workspace_sessions;
}

std::vector<Session> SessionManager::GetRecentSessions(int count) const {
  std::vector<Session> recent = sessions_;

  // Sort by last used time (newest first)
  std::sort(recent.begin(), recent.end(),
            [](const Session& a, const Session& b) {
              return a.last_used_at > b.last_used_at;
            });

  // Return only requested count
  if (static_cast<int>(recent.size()) > count) {
    recent.resize(count);
  }

  return recent;
}

std::vector<Session> SessionManager::SearchSessions(
    const std::u16string& query) const {
  std::vector<Session> results;

  if (query.empty()) {
    return sessions_;
  }

  // Simple case-insensitive search
  std::u16string lower_query = query;
  std::transform(lower_query.begin(), lower_query.end(),
                 lower_query.begin(), ::towlower);

  for (const auto& session : sessions_) {
    std::u16string lower_name = session.name;
    std::transform(lower_name.begin(), lower_name.end(),
                   lower_name.begin(), ::towlower);

    if (lower_name.find(lower_query) != std::u16string::npos) {
      results.push_back(session);
    }
  }

  return results;
}

void SessionManager::UpdateSession(const Session& session) {
  auto it = std::find_if(sessions_.begin(), sessions_.end(),
                         [&session](const Session& s) {
                           return s.id == session.id;
                         });

  if (it != sessions_.end()) {
    it->updated_at = base::Time::Now();
    NotifySessionUpdated(*it);
  }
}

void SessionManager::RenameSession(const std::string& session_id,
                                   const std::u16string& new_name) {
  auto it = std::find_if(sessions_.begin(), sessions_.end(),
                         [&session_id](const Session& s) {
                           return s.id == session_id;
                         });

  if (it != sessions_.end()) {
    it->name = new_name;
    it->is_named = !new_name.empty();
    it->updated_at = base::Time::Now();
    NotifySessionUpdated(*it);
  }
}

std::string SessionManager::ExportSession(const std::string& session_id) const {
  Session session = GetSession(session_id);
  if (session.id.empty()) {
    return "{}";
  }
  return session.ToJSON();
}

Session SessionManager::ImportSession(const std::string& json) {
  Session session = Session::FromJSON(json);
  session.id = GenerateSessionId();
  session.created_at = base::Time::Now();
  session.updated_at = session.created_at;

  sessions_.push_back(session);
  NotifySessionCreated(session);

  return session;
}

void SessionManager::SetAutoSaveEnabled(bool enabled) {
  if (auto_save_enabled_ != enabled) {
    auto_save_enabled_ = enabled;

    if (enabled) {
      auto_save_timer_.Start(
          FROM_HERE,
          base::Minutes(auto_save_interval_minutes_),
          this,
          &SessionManager::AutoSaveSession);
    } else {
      auto_save_timer_.Stop();
    }
  }
}

bool SessionManager::IsAutoSaveEnabled() const {
  return auto_save_enabled_;
}

void SessionManager::SetAutoSaveInterval(int minutes) {
  if (auto_save_interval_minutes_ != minutes) {
    auto_save_interval_minutes_ = minutes;

    if (auto_save_enabled_) {
      auto_save_timer_.Stop();
      auto_save_timer_.Start(
          FROM_HERE,
          base::Minutes(auto_save_interval_minutes_),
          this,
          &SessionManager::AutoSaveSession);
    }
  }
}

int SessionManager::GetAutoSaveInterval() const {
  return auto_save_interval_minutes_;
}

base::Time SessionManager::GetLastAutoSaveTime() const {
  return last_auto_save_time_;
}

void SessionManager::SaveSessionState() {
  // TODO: Save all sessions to disk
  // This will serialize sessions to JSON and save to user data directory
}

void SessionManager::LoadSessionState() {
  // TODO: Load sessions from disk
  // This will deserialize sessions from JSON in user data directory
}

void SessionManager::AddObserver(Observer* observer) {
  observers_.AddObserver(observer);
}

void SessionManager::RemoveObserver(Observer* observer) {
  observers_.RemoveObserver(observer);
}

void SessionManager::NotifySessionCreated(const Session& session) {
  for (Observer& observer : observers_) {
    observer.OnSessionCreated(session);
  }
}

void SessionManager::NotifySessionUpdated(const Session& session) {
  for (Observer& observer : observers_) {
    observer.OnSessionUpdated(session);
  }
}

void SessionManager::NotifySessionDeleted(const std::string& session_id) {
  for (Observer& observer : observers_) {
    observer.OnSessionDeleted(session_id);
  }
}

void SessionManager::NotifySessionRestored(const Session& session) {
  for (Observer& observer : observers_) {
    observer.OnSessionRestored(session);
  }
}

void SessionManager::NotifyAutoSaveCompleted(const Session& session) {
  for (Observer& observer : observers_) {
    observer.OnAutoSaveCompleted(session);
  }
}

std::string SessionManager::GenerateSessionId() {
  static int counter = 0;
  return "session_" + std::to_string(counter++) + "_" +
         std::to_string(base::Time::Now().ToInternalValue());
}

}  // namespace oint
