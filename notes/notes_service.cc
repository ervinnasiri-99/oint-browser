// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/notes/notes_service.h"

#include <algorithm>

#include "base/no_destructor.h"

namespace oint {

// Static instance
NotesService* NotesService::instance_ = nullptr;

NotesService::NotesService() {
  instance_ = this;
  LoadNotes();
}

NotesService::~NotesService() {
  SaveNotes();
  instance_ = nullptr;
}

// Static getter
NotesService* NotesService::Get() {
  if (!instance_) {
    static base::NoDestructor<NotesService> instance;
    instance_ = instance.get();
  }
  return instance_;
}

Note NotesService::CreateNote(const std::u16string& content,
                              NoteType type,
                              const std::string& workspace_id) {
  Note note;
  note.id = GenerateNoteId();
  note.content = content;
  note.type = type;
  note.workspace_id = workspace_id;
  note.created_at = base::Time::Now();
  note.updated_at = note.created_at;

  notes_.push_back(note);
  NotifyNoteCreated(note);

  return note;
}

Note NotesService::CreatePageNote(const std::string& page_url,
                                  const std::u16string& page_title,
                                  const std::u16string& content,
                                  const std::u16string& selected_text,
                                  int selection_start,
                                  int selection_end) {
  Note note;
  note.id = GenerateNoteId();
  note.content = content;
  note.type = NoteType::kPage;
  note.page_url = page_url;
  note.page_title = page_title;
  note.selected_text = selected_text;
  note.selection_start_offset = selection_start;
  note.selection_end_offset = selection_end;
  note.created_at = base::Time::Now();
  note.updated_at = note.created_at;

  notes_.push_back(note);
  NotifyNoteCreated(note);

  return note;
}

Note NotesService::CreateNoteFromSelection(const std::string& page_url,
                                           const std::u16string& page_title,
                                           const std::u16string& selected_text) {
  return CreatePageNote(page_url, page_title, selected_text, selected_text,
                        0, static_cast<int>(selected_text.length()));
}

void NotesService::UpdateNote(const std::string& note_id,
                              const std::u16string& content) {
  auto it = std::find_if(notes_.begin(), notes_.end(),
                         [&note_id](const Note& n) {
                           return n.id == note_id;
                         });

  if (it != notes_.end()) {
    it->content = content;
    it->updated_at = base::Time::Now();
    NotifyNoteUpdated(*it);
  }
}

void NotesService::UpdateNoteTitle(const std::string& note_id,
                                   const std::u16string& title) {
  auto it = std::find_if(notes_.begin(), notes_.end(),
                         [&note_id](const Note& n) {
                           return n.id == note_id;
                         });

  if (it != notes_.end()) {
    it->title = title;
    it->updated_at = base::Time::Now();
    NotifyNoteUpdated(*it);
  }
}

void NotesService::DeleteNote(const std::string& note_id) {
  auto it = std::find_if(notes_.begin(), notes_.end(),
                         [&note_id](const Note& n) {
                           return n.id == note_id;
                         });

  if (it != notes_.end()) {
    notes_.erase(it);
    NotifyNoteDeleted(note_id);
  }
}

void NotesService::ArchiveNote(const std::string& note_id) {
  auto it = std::find_if(notes_.begin(), notes_.end(),
                         [&note_id](const Note& n) {
                           return n.id == note_id;
                         });

  if (it != notes_.end()) {
    it->is_archived = true;
    it->updated_at = base::Time::Now();
    NotifyNoteUpdated(*it);
  }
}

void NotesService::UnarchiveNote(const std::string& note_id) {
  auto it = std::find_if(notes_.begin(), notes_.end(),
                         [&note_id](const Note& n) {
                           return n.id == note_id;
                         });

  if (it != notes_.end()) {
    it->is_archived = false;
    it->updated_at = base::Time::Now();
    NotifyNoteUpdated(*it);
  }
}

void NotesService::PinNote(const std::string& note_id) {
  auto it = std::find_if(notes_.begin(), notes_.end(),
                         [&note_id](const Note& n) {
                           return n.id == note_id;
                         });

  if (it != notes_.end()) {
    it->is_pinned = true;
    it->updated_at = base::Time::Now();
    NotifyNoteUpdated(*it);
  }
}

void NotesService::UnpinNote(const std::string& note_id) {
  auto it = std::find_if(notes_.begin(), notes_.end(),
                         [&note_id](const Note& n) {
                           return n.id == note_id;
                         });

  if (it != notes_.end()) {
    it->is_pinned = false;
    it->updated_at = base::Time::Now();
    NotifyNoteUpdated(*it);
  }
}

void NotesService::AddTag(const std::string& note_id,
                          const std::string& tag) {
  auto it = std::find_if(notes_.begin(), notes_.end(),
                         [&note_id](const Note& n) {
                           return n.id == note_id;
                         });

  if (it != notes_.end()) {
    auto tag_it = std::find(it->tags.begin(), it->tags.end(), tag);
    if (tag_it == it->tags.end()) {
      it->tags.push_back(tag);
      it->updated_at = base::Time::Now();
      NotifyNoteUpdated(*it);
    }
  }
}

void NotesService::RemoveTag(const std::string& note_id,
                             const std::string& tag) {
  auto it = std::find_if(notes_.begin(), notes_.end(),
                         [&note_id](const Note& n) {
                           return n.id == note_id;
                         });

  if (it != notes_.end()) {
    auto tag_it = std::find(it->tags.begin(), it->tags.end(), tag);
    if (tag_it != it->tags.end()) {
      it->tags.erase(tag_it);
      it->updated_at = base::Time::Now();
      NotifyNoteUpdated(*it);
    }
  }
}

Note NotesService::GetNote(const std::string& note_id) const {
  auto it = std::find_if(notes_.begin(), notes_.end(),
                         [&note_id](const Note& n) {
                           return n.id == note_id;
                         });

  if (it != notes_.end()) {
    return *it;
  }

  return Note();
}

std::vector<Note> NotesService::GetAllNotes() const {
  return notes_;
}

std::vector<Note> NotesService::GetQuickNotes() const {
  std::vector<Note> quick_notes;
  for (const auto& note : notes_) {
    if (note.type == NoteType::kQuick && !note.is_archived) {
      quick_notes.push_back(note);
    }
  }
  return quick_notes;
}

std::vector<Note> NotesService::GetPageNotes() const {
  std::vector<Note> page_notes;
  for (const auto& note : notes_) {
    if (note.type == NoteType::kPage && !note.is_archived) {
      page_notes.push_back(note);
    }
  }
  return page_notes;
}

std::vector<Note> NotesService::GetPageNotesForUrl(const std::string& url) const {
  std::vector<Note> page_notes;
  for (const auto& note : notes_) {
    if (note.type == NoteType::kPage && note.page_url == url &&
        !note.is_archived) {
      page_notes.push_back(note);
    }
  }
  return page_notes;
}

std::vector<Note> NotesService::GetWorkspaceNotes(
    const std::string& workspace_id) const {
  std::vector<Note> workspace_notes;
  for (const auto& note : notes_) {
    if (note.workspace_id == workspace_id && !note.is_archived) {
      workspace_notes.push_back(note);
    }
  }
  return workspace_notes;
}

std::vector<Note> NotesService::GetPinnedNotes() const {
  std::vector<Note> pinned_notes;
  for (const auto& note : notes_) {
    if (note.is_pinned && !note.is_archived) {
      pinned_notes.push_back(note);
    }
  }
  return pinned_notes;
}

std::vector<Note> NotesService::GetArchivedNotes() const {
  std::vector<Note> archived_notes;
  for (const auto& note : notes_) {
    if (note.is_archived) {
      archived_notes.push_back(note);
    }
  }
  return archived_notes;
}

std::vector<Note> NotesService::SearchNotes(
    const std::u16string& query) const {
  std::vector<Note> results;

  if (query.empty()) {
    return notes_;
  }

  // Simple case-insensitive search
  std::u16string lower_query = query;
  std::transform(lower_query.begin(), lower_query.end(),
                 lower_query.begin(), ::towlower);

  for (const auto& note : notes_) {
    std::u16string lower_content = note.content;
    std::transform(lower_content.begin(), lower_content.end(),
                   lower_content.begin(), ::towlower);

    std::u16string lower_title = note.title;
    std::transform(lower_title.begin(), lower_title.end(),
                   lower_title.begin(), ::towlower);

    if (lower_content.find(lower_query) != std::u16string::npos ||
        lower_title.find(lower_query) != std::u16string::npos) {
      results.push_back(note);
    }
  }

  return results;
}

std::vector<Note> NotesService::GetNotesWithTag(const std::string& tag) const {
  std::vector<Note> tagged_notes;
  for (const auto& note : notes_) {
    auto tag_it = std::find(note.tags.begin(), note.tags.end(), tag);
    if (tag_it != note.tags.end()) {
      tagged_notes.push_back(note);
    }
  }
  return tagged_notes;
}

std::vector<Note> NotesService::GetRecentNotes(int count) const {
  std::vector<Note> recent = notes_;

  // Sort by updated time (newest first)
  std::sort(recent.begin(), recent.end(),
            [](const Note& a, const Note& b) {
              return a.updated_at > b.updated_at;
            });

  // Return only requested count
  if (static_cast<int>(recent.size()) > count) {
    recent.resize(count);
  }

  return recent;
}

int NotesService::GetNoteCount() const {
  return static_cast<int>(notes_.size());
}

std::vector<Note> NotesService::GetNotesByType(NoteType type) const {
  std::vector<Note> typed_notes;
  for (const auto& note : notes_) {
    if (note.type == type) {
      typed_notes.push_back(note);
    }
  }
  return typed_notes;
}

void NotesService::SaveNotes() {
  // TODO: Save all notes to disk
  // This will serialize notes to JSON and save to user data directory
}

void NotesService::LoadNotes() {
  // TODO: Load notes from disk
  // This will deserialize notes from JSON in user data directory
}

std::string NotesService::ExportNotes() const {
  // TODO: Serialize all notes to JSON for export
  return "[]";
}

void NotesService::ImportNotes(const std::string& json) {
  // TODO: Deserialize notes from JSON and add to storage
}

void NotesService::AddObserver(Observer* observer) {
  observers_.AddObserver(observer);
}

void NotesService::RemoveObserver(Observer* observer) {
  observers_.RemoveObserver(observer);
}

void NotesService::NotifyNoteCreated(const Note& note) {
  for (Observer& observer : observers_) {
    observer.OnNoteCreated(note);
  }
}

void NotesService::NotifyNoteUpdated(const Note& note) {
  for (Observer& observer : observers_) {
    observer.OnNoteUpdated(note);
  }
}

void NotesService::NotifyNoteDeleted(const std::string& note_id) {
  for (Observer& observer : observers_) {
    observer.OnNoteDeleted(note_id);
  }
}

void NotesService::NotifyNotesLoaded() {
  for (Observer& observer : observers_) {
    observer.OnNotesLoaded();
  }
}

std::string NotesService::GenerateNoteId() {
  static int counter = 0;
  return "note_" + std::to_string(counter++) + "_" +
         std::to_string(base::Time::Now().ToInternalValue());
}

}  // namespace oint
