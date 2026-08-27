// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_COMMAND_PALETTE_COMMAND_PALETTE_H_
#define CHROME_BROWSER_UI_VIEWS_COMMAND_PALETTE_COMMAND_PALETTE_H_

#include <memory>
#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "ui/views/controls/button/button.h"
#include "ui/views/controls/textfield/textfield.h"
#include "ui/views/view.h"

namespace oint {

// Command data structure
struct Command {
  std::string id;
  std::u16string name;
  std::u16string description;
  std::u16string shortcut;
  std::string category;
  std::string icon;
  bool enabled = true;
};

// Command palette for universal command access
class CommandPalette : public views::View,
                       public views::ButtonListener,
                       public views::TextfieldListener {
 public:
  CommandPalette();
  ~CommandPalette() override;

  // views::ButtonListener
  void ButtonPressed(views::Button* sender, const ui::Event& event) override;

  // views::TextfieldListener
  void ContentsChanged(views::Textfield* sender,
                       const std::u16string& new_contents) override;
  void OnKeyEvent(views::Textfield* sender, const ui::KeyEvent& key_event) override;

  // views::View
  void Layout() override;
  void OnKeyEvent(const ui::KeyEvent& event) override;

  // Show/hide the command palette
  void Show();
  void Hide();
  bool IsVisible() const;

  // Register a command
  void RegisterCommand(const Command& command);

  // Execute a command by ID
  bool ExecuteCommand(const std::string& id);

  // Search commands
  std::vector<Command> SearchCommands(const std::u16string& query);

  // Set the search query
  void SetQuery(const std::u16string& query);

  // Get current query
  const std::u16string& GetQuery() const;

 private:
  void CreateLayout();
  void UpdateSearchResults();
  void SelectNextResult();
  void SelectPreviousResult();
  void ExecuteSelectedResult();
  void AddCategoryHeaders(const std::vector<Command>& results);
  void HighlightMatchingText(const std::u16string& text,
                            const std::u16string& query);

  // UI elements
  raw_ptr<views::Textfield> search_field_ = nullptr;
  raw_ptr<views::View> results_container_ = nullptr;
  raw_ptr<views::View> category_headers_ = nullptr;

  // Commands
  std::vector<Command> commands_;
  std::vector<Command> filtered_commands_;
  std::vector<raw_ptr<views::Button>> result_buttons_;

  // State
  std::u16string current_query_;
  int selected_index_ = 0;
  bool visible_ = false;

  // Element identifiers
  static constexpr int kSearchFieldElementId = 5001;
  static constexpr int kResultsContainerElementId = 5002;
  static constexpr int kCategoryHeadersElementId = 5003;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_COMMAND_PALETTE_COMMAND_PALETTE_H_
