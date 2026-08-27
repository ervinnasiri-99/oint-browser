// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_NOTES_NOTES_SERVICE_H_
#define CHROME_BROWSER_NOTES_NOTES_SERVICE_H_

#include <memory>
#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "base/observer_list.h"
#include "base/observer_list_types.h"
#include "chrome/browser/notes/note.h"

namespace oint {

// Notes service manages note operations
class NotesService {
 public:
  class Observer : public base::CheckedObserver {
   public:
    virtual void OnNoteCreated(const Note& note) = 0;
    virtual void OnNoteUpdated(const Note& note) = 0;
    virtual void OnNoteDeleted(const std::string& note_id) = 0;
    virtual void OnNotesLoaded() = 0;
  };

  NotesService();
  ~NotesService();

  // Get singleton instance
  static NotesService* Get();

  // Create a new note
  Note CreateNote(const std::u16string& content,
                  NoteType type = NoteType::kQuick,
                  const std::string& workspace_id = "");

  // Create a page note (associated with a URL)
  Note CreatePageNote(const std::string& page_url,
                      const std::u16string& page_title,
                      const std::u16string& content,
                      const std::u16string& selected_text = u"",
                      int selection_start = 0,
                      int selection_end = 0);

  // Create a note from selected text
  Note CreateNoteFromSelection(const std::string& page_url,
                               const std::u16string& page_title,
                               const std::u16string& selected_text);

  // Update note content
  void UpdateNote(const std::string& note_id,
                  const std::u16string& content);

  // Update note title
  void UpdateNoteTitle(const std::string& note_id,
                       const std::u16string& title);

  // Delete note
  void DeleteNote(const std::string& note_id);

  // Archive note
  void ArchiveNote(const std::string& note_id);

  // Unarchive note
  void UnarchiveNote(const std::string& note_id);

  // Pin note
  void PinNote(const std::string& note_id);

  // Unpin note
  void UnpinNote(const std::string& note_id);

  // Add tag to note
  void AddTag(const std::string& note_id, const std::string& tag);

  // Remove tag from note
  void RemoveTag(const std::string& note_id, const std::string& tag);

  // Get note by ID
  Note GetNote(const std::string& note_id) const;

  // Get all notes
  std::vector<Note> GetAllNotes() const;

  // Get quick notes
  std::vector<Note> GetQuickNotes() const;

  // Get page notes
  std::vector<Note> GetPageNotes() const;

  // Get page notes for URL
  std::vector<Note> GetPageNotesForUrl(const std::string& url) const;

  // Get workspace notes
  std::vector<Note> GetWorkspaceNotes(const std::string& workspace_id) const;

  // Get pinned notes
  std::vector<Note> GetPinnedNotes() const;

  // Get archived notes
  std::vector<Note> GetArchivedNotes() const;

  // Search notes
  std::vector<Note> SearchNotes(const std::u16string& query) const;

  // Get notes with tag
  std::vector<Note> GetNotesWithTag(const std::string& tag) const;

  // Get recent notes
  std::vector<Note> GetRecentNotes(int count = 10) const;

  // Get note count
  int GetNoteCount() const;

  // Get notes by type
  std::vector<Note> GetNotesByType(NoteType type) const;

  // Save notes to disk
  void SaveNotes();

  // Load notes from disk
  void LoadNotes();

  // Export notes
  std::string ExportNotes() const;

  // Import notes
  void ImportNotes(const std::string& json);

  // Observer management
  void AddObserver(Observer* observer);
  void RemoveObserver(Observer* observer);

 private:
  void NotifyNoteCreated(const Note& note);
  void NotifyNoteUpdated(const Note& note);
  void NotifyNoteDeleted(const std::string& note_id);
  void NotifyNotesLoaded();

  // Generate unique note ID
  std::string GenerateNoteId();

  // Notes storage
  std::vector<Note> notes_;

  // Observer list
  base::ObserverList<Observer> observers_;

  // Singleton instance
  static NotesService* instance_;
};

}  // namespace oint

#endif  // CHROME_BROWSER_NOTES_NOTES_SERVICE_H_
