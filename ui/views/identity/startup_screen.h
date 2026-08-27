// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_IDENTITY_STARTUP_SCREEN_H_
#define CHROME_BROWSER_UI_VIEWS_IDENTITY_STARTUP_SCREEN_H_

#include "base/memory/raw_ptr.h"
#include "ui/views/controls/button/button.h"
#include "ui/views/controls/combobox/combobox.h"
#include "ui/views/controls/label.h"
#include "ui/views/view.h"

namespace oint {

// Startup screen shown on first launch
class StartupScreen : public views::View,
                      public views::ButtonListener,
                      public views::ComboboxListener {
 public:
  StartupScreen();
  ~StartupScreen() override;

  // views::View
  void Layout() override;

  // views::ButtonListener
  void ButtonPressed(views::Button* sender, const ui::Event& event) override;

  // views::ComboboxListener
  void OnComboboxChanged(views::Combobox* combobox) override;

 private:
  void CreateLayout();
  void ApplyTheme(int theme_index);
  void ApplyLayoutStyle(int style_index);

  // UI elements
  raw_ptr<views::Label> title_label_ = nullptr;
  raw_ptr<views::Label> subtitle_label_ = nullptr;
  raw_ptr<views::Label> theme_label_ = nullptr;
  raw_ptr<views::Combobox> theme_combobox_ = nullptr;
  raw_ptr<views::Label> layout_label_ = nullptr;
  raw_ptr<views::Combobox> layout_combobox_ = nullptr;
  raw_ptr<views::Button> get_started_button_ = nullptr;

  // Selected options
  int selected_theme_ = 0;      // 0: Dark, 1: Light, 2: System
  int selected_layout_ = 0;    // 0: Vertical Tabs, 1: Horizontal Tabs, 2: Hybrid
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_IDENTITY_STARTUP_SCREEN_H_
