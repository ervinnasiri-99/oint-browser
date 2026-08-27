// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_TABS_VERTICAL_TAB_STRIP_VERTICAL_TAB_H_
#define CHROME_BROWSER_UI_VIEWS_TABS_VERTICAL_TAB_STRIP_VERTICAL_TAB_H_

#include "base/memory/raw_ptr.h"
#include "ui/gfx/image/image.h"
#include "ui/views/controls/button/button.h"
#include "ui/views/controls/image_view.h"
#include "ui/views/controls/label.h"
#include "ui/views/view.h"

namespace oint {

// Individual vertical tab view
class VerticalTab : public views::View,
                    public views::ButtonListener {
 public:
  VerticalTab();
  ~VerticalTab() override;

  // Set tab data
  void SetTitle(const std::u16string& title);
  void SetFavicon(const gfx::Image& favicon);
  void SetActive(bool active);
  void SetPinned(bool pinned);
  void SetLoading(bool loading);
  void SetAudioIndicator(bool playing);

  // Get tab data
  const std::u16string& GetTitle() const;
  bool IsActive() const;
  bool IsPinned() const;

  // views::ButtonListener
  void ButtonPressed(views::Button* sender, const ui::Event& event) override;

  // views::View
  void Layout() override;
  void OnMouseEntered(const ui::MouseEvent& event) override;
  void OnMouseExited(const ui::MouseEvent& event) override;

 private:
  void CreateLayout();
  void UpdateAppearance();
  void ShowContextMenu(const ui::MouseEvent& event);
  void CloseTab();

  // UI elements
  raw_ptr<views::ImageView> favicon_view_ = nullptr;
  raw_ptr<views::Label> title_label_ = nullptr;
  raw_ptr<views::Button> close_button_ = nullptr;
  raw_ptr<views::Button> audio_indicator_ = nullptr;

  // Tab state
  std::u16string title_;
  gfx::Image favicon_;
  bool active_ = false;
  bool pinned_ = false;
  bool loading_ = false;
  bool audio_playing_ = false;
  bool hovered_ = false;

  // Element identifiers
  static constexpr int kFaviconElementId = 2001;
  static constexpr int kTitleElementId = 2002;
  static constexpr int kCloseButtonElementId = 2003;
  static constexpr int kAudioIndicatorElementId = 2004;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_TABS_VERTICAL_TAB_STRIP_VERTICAL_TAB_H_
