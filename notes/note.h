// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_NOTES_NOTE_H_
#define CHROME_BROWSER_NOTES_NOTE_H_

#include <string>
#include <vector>

#include "base/time/time.h"

namespace oint {

// Note type
enum class NoteType {
  kQuick,        // Quick note (standalone)
  kPage,         // Associated with a specific page
  kWorkspace,    // Workspace-level note
  kProject,      // Project-level note
};

// Note data structure
struct Note {
  std::string id;
  std::u16string title;
  std::u16string content;
  NoteType type = NoteType::kQuick;

  // Associations
  std::string page_url;
  std::string page_title;
  std::string workspace_id;
  std::string project_id;

  // Metadata
  std::vector<std::string> tags;
  base::Time created_at;
  base::Time updated_at;
  bool is_pinned = false;
  bool is_archived = false;

  // Text selection (for page notes)
  std::u16string selected_text;
  int selection_start_offset = 0;
  int selection_end_offset = 0;

  Note();
  ~Note();

  // Get note preview (first N characters)
  std::u16string GetPreview(int max_length = 100) const;

  // Check if note is associated with a page
  bool IsPageNote() const;

  // Check if note is a workspace note
  bool IsWorkspaceNote() const;

  // Check if note is archived
  bool IsArchived() const;

  // Get display title
  std::u16string GetDisplayTitle() const;

  // Serialize to JSON
  std::string ToJSON() const;

  // Deserialize from JSON
  static Note FromJSON(const std::string& json);
};

}  // namespace oint

#endif  // CHROME_BROWSER_NOTES_NOTE_H_
