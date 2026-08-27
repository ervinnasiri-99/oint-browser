// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/notes/note.h"

#include "base/json/json_reader.h"
#include "base/json/json_writer.h"

namespace oint {

Note::Note() {
  created_at = base::Time::Now();
  updated_at = created_at;
}

Note::~Note() = default;

std::u16string Note::GetPreview(int max_length) const {
  if (content.length() <= static_cast<size_t>(max_length)) {
    return content;
  }
  return content.substr(0, max_length) + u"...";
}

bool Note::IsPageNote() const {
  return type == NoteType::kPage && !page_url.empty();
}

bool Note::IsWorkspaceNote() const {
  return type == NoteType::kWorkspace && !workspace_id.empty();
}

bool Note::IsArchived() const {
  return is_archived;
}

std::u16string Note::GetDisplayTitle() const {
  if (!title.empty()) {
    return title;
  }

  // Use first line of content as title
  size_t newline_pos = content.find(u'\n');
  if (newline_pos != std::u16string::npos) {
    return content.substr(0, newline_pos);
  }

  // Use first N characters
  return GetPreview(50);
}

std::string Note::ToJSON() const {
  base::Value::Dict dict;
  dict.Set("id", id);
  dict.Set("title", title);
  dict.Set("content", content);
  dict.Set("type", static_cast<int>(type));

  // Associations
  dict.Set("page_url", page_url);
  dict.Set("page_title", page_title);
  dict.Set("workspace_id", workspace_id);
  dict.Set("project_id", project_id);

  // Metadata
  base::Value::List tags_list;
  for (const auto& tag : tags) {
    tags_list.Append(tag);
  }
  dict.Set("tags", std::move(tags_list));

  dict.Set("created_at", created_at.InSecondsFSinceUnixEpoch());
  dict.Set("updated_at", updated_at.InSecondsFSinceUnixEpoch());
  dict.Set("is_pinned", is_pinned);
  dict.Set("is_archived", is_archived);

  // Text selection
  dict.Set("selected_text", selected_text);
  dict.Set("selection_start_offset", selection_start_offset);
  dict.Set("selection_end_offset", selection_end_offset);

  std::string json;
  base::JSONWriter::Write(dict, &json);
  return json;
}

// static
Note Note::FromJSON(const std::string& json) {
  Note note;

  auto value = base::JSONReader::Read(json);
  if (!value || !value->is_dict()) {
    return note;
  }

  const auto& dict = value->GetDict();

  if (auto* id = dict.FindString("id")) {
    note.id = *id;
  }
  if (auto* title = dict.FindString("title")) {
    note.title = *title;
  }
  if (auto* content = dict.FindString("content")) {
    note.content = *content;
  }
  if (auto type = dict.FindInt("type")) {
    note.type = static_cast<NoteType>(*type);
  }

  // Associations
  if (auto* page_url = dict.FindString("page_url")) {
    note.page_url = *page_url;
  }
  if (auto* page_title = dict.FindString("page_title")) {
    note.page_title = *page_title;
  }
  if (auto* workspace_id = dict.FindString("workspace_id")) {
    note.workspace_id = *workspace_id;
  }
  if (auto* project_id = dict.FindString("project_id")) {
    note.project_id = *project_id;
  }

  // Tags
  if (const auto* tags = dict.FindList("tags")) {
    for (const auto& tag : *tags) {
      if (tag.is_string()) {
        note.tags.push_back(tag.GetString());
      }
    }
  }

  // Timestamps
  if (auto created_at = dict.FindDouble("created_at")) {
    note.created_at = base::Time::FromSecondsSinceUnixEpoch(*created_at);
  }
  if (auto updated_at = dict.FindDouble("updated_at")) {
    note.updated_at = base::Time::FromSecondsSinceUnixEpoch(*updated_at);
  }
  if (auto is_pinned = dict.FindBool("is_pinned")) {
    note.is_pinned = *is_pinned;
  }
  if (auto is_archived = dict.FindBool("is_archived")) {
    note.is_archived = *is_archived;
  }

  // Text selection
  if (auto* selected_text = dict.FindString("selected_text")) {
    note.selected_text = *selected_text;
  }
  if (auto offset = dict.FindInt("selection_start_offset")) {
    note.selection_start_offset = *offset;
  }
  if (auto offset = dict.FindInt("selection_end_offset")) {
    note.selection_end_offset = *offset;
  }

  return note;
}

}  // namespace oint
