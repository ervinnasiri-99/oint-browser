// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/command_palette/command_palette.h"

#include "chrome/browser/ui/views/design_system/base_styles.h"
#include "chrome/browser/ui/views/design_system/design_tokens.h"
#include "chrome/browser/ui/views/design_system/theme_engine.h"
#include "ui/base/interaction/element_identifier.h"
#include "ui/views/controls/button/md_text_button.h"
#include "ui/views/controls/label.h"
#include "ui/views/layout/box_layout.h"
#include "ui/views/layout/fill_layout.h"

namespace oint {

CommandPalette::CommandPalette() {
  SetIdentifier(kCommandPaletteElementId);
  CreateLayout();

  // Register default commands
  Command new_tab;
  new_tab.id = "new_tab";
  new_tab.name = u"New Tab";
  new_tab.description = u"Open a new tab";
  new_tab.shortcut = u"Ctrl+T";
  new_tab.category = "tabs";
  new_tab.icon = "➕";
  RegisterCommand(new_tab);

  Command close_tab;
  close_tab.id = "close_tab";
  close_tab.name = u"Close Tab";
  close_tab.description = u"Close current tab";
  close_tab.shortcut = u"Ctrl+W";
  close_tab.category = "tabs";
  close_tab.icon = "✕";
  RegisterCommand(close_tab);

  Command toggle_sidebar;
  toggle_sidebar.id = "toggle_sidebar";
  toggle_sidebar.name = u"Toggle Sidebar";
  toggle_sidebar.description = u"Show or hide the sidebar";
  toggle_sidebar.shortcut = u"Ctrl+Shift+B";
  toggle_sidebar.category = "view";
  toggle_sidebar.icon = "◨";
  RegisterCommand(toggle_sidebar);

  Command open_settings;
  open_settings.id = "open_settings";
  open_settings.name = u"Open Settings";
  open_settings.description = u"Open browser settings";
  open_settings.shortcut = u"Ctrl+,";
  open_settings.category = "navigation";
  open_settings.icon = "⚙";
  RegisterCommand(open_settings);

  Command toggle_dark_mode;
  toggle_dark_mode.id = "toggle_dark_mode";
  toggle_dark_mode.name = u"Toggle Dark Mode";
  toggle_dark_mode.description = u"Switch between light and dark themes";
  toggle_dark_mode.shortcut = u"";
  toggle_dark_mode.category = "appearance";
  toggle_dark_mode.icon = "🌙";
  RegisterCommand(toggle_dark_mode);
}

CommandPalette::~CommandPalette() = default;

void CommandPalette::ButtonPressed(views::Button* sender,
                                   const ui::Event& event) {
  // Find which result button was clicked
  for (size_t i = 0; i < result_buttons_.size(); ++i) {
    if (result_buttons_[i] == sender) {
      selected_index_ = i;
      ExecuteSelectedResult();
      return;
    }
  }
}

void CommandPalette::ContentsChanged(views::Textfield* sender,
                                     const std::u16string& new_contents) {
  current_query_ = new_contents;
  UpdateSearchResults();
}

void CommandPalette::OnKeyEvent(views::Textfield* sender,
                                const ui::KeyEvent& key_event) {
  if (key_event.type() == ui::ET_KEY_PRESSED) {
    switch (key_event.key_code()) {
      case ui::VKEY_UP:
        SelectPreviousResult();
        break;
      case ui::VKEY_DOWN:
        SelectNextResult();
        break;
      case ui::VKEY_RETURN:
        ExecuteSelectedResult();
        break;
      case ui::VKEY_ESCAPE:
        Hide();
        break;
      default:
        break;
    }
  }
}

void CommandPalette::Layout() {
  views::View::Layout();
}

void CommandPalette::OnKeyEvent(const ui::KeyEvent& event) {
  if (event.type() == ui::ET_KEY_PRESSED) {
    if (event.key_code() == ui::VKEY_ESCAPE) {
      Hide();
    }
  }
}

void CommandPalette::Show() {
  SetVisible(true);
  visible_ = true;
  search_field_->SetText(u"");
  search_field_->RequestFocus();
  UpdateSearchResults();
}

void CommandPalette::Hide() {
  SetVisible(false);
  visible_ = false;
  current_query_.clear();
  selected_index_ = 0;
}

bool CommandPalette::IsVisible() const {
  return visible_;
}

void CommandPalette::RegisterCommand(const Command& command) {
  commands_.push_back(command);
}

bool CommandPalette::ExecuteCommand(const std::string& id) {
  // TODO: Execute the command
  // This will be connected to the browser's command system
  Hide();
  return true;
}

std::vector<Command> CommandPalette::SearchCommands(
    const std::u16string& query) {
  std::vector<Command> results;

  if (query.empty()) {
    return commands_;
  }

  // Simple fuzzy search
  for (const auto& command : commands_) {
    std::u16string lower_query = query;
    std::u16string lower_name = command.name;
    std::u16string lower_desc = command.description;

    // Convert to lowercase for case-insensitive search
    std::transform(lower_query.begin(), lower_query.end(),
                   lower_query.begin(), ::towlower);
    std::transform(lower_name.begin(), lower_name.end(),
                   lower_name.begin(), ::towlower);
    std::transform(lower_desc.begin(), lower_desc.end(),
                   lower_desc.begin(), ::towlower);

    if (lower_name.find(lower_query) != std::u16string::npos ||
        lower_desc.find(lower_query) != std::u16string::npos) {
      results.push_back(command);
    }
  }

  return results;
}

void CommandPalette::SetQuery(const std::u16string& query) {
  current_query_ = query;
  search_field_->SetText(query);
  UpdateSearchResults();
}

const std::u16string& CommandPalette::GetQuery() const {
  return current_query_;
}

void CommandPalette::CreateLayout() {
  SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingXs));

  // Search field
  search_field_ = AddChildView(std::make_unique<views::Textfield>());
  search_field_->SetIdentifier(kSearchFieldElementId);
  search_field_->SetPlaceholderText(u"Search commands...");
  search_field_->SetController(this);
  search_field_->SetPreferredSize(gfx::Size(
      kCommandPaletteWidth,
      kToolbarHeight));

  // Results container
  results_container_ = AddChildView(std::make_unique<views::View>());
  results_container_->SetIdentifier(kResultsContainerElementId);
  results_container_->SetLayoutManager(std::make_unique<views::BoxLayout>(
      views::BoxLayout::kVertical,
      gfx::Insets(),
      kSpacingXs));

  // Category headers (hidden by default)
  category_headers_ = AddChildView(std::make_unique<views::View>());
  category_headers_->SetIdentifier(kCategoryHeadersElementId);
  category_headers_->SetVisible(false);
}

void CommandPalette::UpdateSearchResults() {
  // Clear existing results
  for (auto* button : result_buttons_) {
    results_container_->RemoveChildView(button);
  }
  result_buttons_.clear();

  // Get filtered commands
  filtered_commands_ = SearchCommands(current_query_);

  // Add results
  for (const auto& command : filtered_commands_) {
    auto button = std::make_unique<views::Button>(this);
    button->SetPreferredSize(gfx::Size(
        kCommandPaletteWidth - kSpacingLg * 2,
        40));

    // Add icon
    auto icon_label = std::make_unique<views::Label>(command.icon);
    icon_label->SetPreferredSize(gfx::Size(24, 24));
    button->AddChildView(std::move(icon_label));

    // Add name
    auto name_label = std::make_unique<views::Label>(command.name);
    name_label->SetTextStyle(views::Label::Style::kPrimary);
    name_label->SetFontList(gfx::FontList().DeriveWithSize(kFontSizeMd));
    name_label->SetHorizontalAlignment(gfx::ALIGN_LEFT);
    button->AddChildView(std::move(name_label));

    // Add shortcut (if any)
    if (!command.shortcut.empty()) {
      auto shortcut_label = std::make_unique<views::Label>(command.shortcut);
      shortcut_label->SetTextStyle(views::Label::Style::kSecondary);
      shortcut_label->SetFontList(gfx::FontList().DeriveWithSize(kFontSizeSm));
      shortcut_label->SetHorizontalAlignment(gfx::ALIGN_RIGHT);
      button->AddChildView(std::move(shortcut_label));
    }

    result_buttons_.push_back(
        results_container_->AddChildView(std::move(button)));
  }

  selected_index_ = 0;
}

void CommandPalette::SelectNextResult() {
  if (!result_buttons_.empty()) {
    selected_index_ = (selected_index_ + 1) % result_buttons_.size();
    // TODO: Highlight selected item
  }
}

void CommandPalette::SelectPreviousResult() {
  if (!result_buttons_.empty()) {
    selected_index_ = (selected_index_ - 1 + result_buttons_.size()) %
                      result_buttons_.size();
    // TODO: Highlight selected item
  }
}

void CommandPalette::ExecuteSelectedResult() {
  if (selected_index_ >= 0 &&
      selected_index_ < static_cast<int>(filtered_commands_.size())) {
    ExecuteCommand(filtered_commands_[selected_index_].id);
  }
}

void CommandPalette::AddCategoryHeaders(
    const std::vector<Command>& results) {
  // TODO: Add category headers between groups of commands
}

void CommandPalette::HighlightMatchingText(const std::u16string& text,
                                          const std::u16string& query) {
  // TODO: Highlight matching characters in search results
}

}  // namespace oint
