// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/split_view/split_view_container.h"

#include "chrome/browser/ui/views/design_system/design_tokens.h"
#include "chrome/browser/ui/views/design_system/theme_engine.h"
#include "ui/gfx/canvas.h"
#include "ui/views/view.h"

namespace oint {

SplitViewContainer::SplitViewContainer() {
  SetIdentifier(kSplitViewElementId);
  set_interrupt_keyboard_scroll_event(true);
}

SplitViewContainer::~SplitViewContainer() = default;

void SplitViewContainer::Layout() {
  views::View::Layout();
  UpdatePanePositions();
}

void SplitViewContainer::OnPaint(gfx::Canvas* canvas) {
  views::View::OnPaint(canvas);

  // Draw dividers between panes
  if (panes_.size() > 1) {
    DrawDivider(canvas);
  }
}

void SplitViewContainer::OnMouseEvent(ui::MouseEvent* event) {
  if (event->type() == ui::ET_MOUSE_PRESSED) {
    // Check if click is on a divider
    int x = event->x();
    int y = event->y();

    for (size_t i = 0; i < pane_positions_.size() - 1; ++i) {
      int divider_pos = pane_positions_[i];
      bool on_divider = false;

      if (orientation_ == SplitOrientation::kHorizontal) {
        on_divider = std::abs(x - divider_pos) <= kDividerHitArea / 2;
      } else {
        on_divider = std::abs(y - divider_pos) <= kDividerHitArea / 2;
      }

      if (on_divider) {
        is_divider_dragging_ = true;
        divider_drag_start_ =
            (orientation_ == SplitOrientation::kHorizontal) ? x : y;
        return;
      }
    }
  } else if (event->type() == ui::ET_MOUSE_DRAGGED) {
    if (is_divider_dragging_) {
      int current_pos =
          (orientation_ == SplitOrientation::kHorizontal) ? event->x()
                                                         : event->y();
      int delta = current_pos - divider_drag_start_;
      HandleDividerDrag(delta);
      divider_drag_start_ = current_pos;
    }
  } else if (event->type() == ui::ET_MOUSE_RELEASED) {
    is_divider_dragging_ = false;
  }
}

void SplitViewContainer::SetOrientation(SplitOrientation orientation) {
  if (orientation_ != orientation) {
    orientation_ = orientation;
    PreferredSizeChanged();
  }
}

SplitOrientation SplitViewContainer::GetOrientation() const {
  return orientation_;
}

void SplitViewContainer::AddPane(const SplitPane& pane) {
  panes_.push_back(pane);
  UpdatePanePositions();
  PreferredSizeChanged();
}

void SplitViewContainer::RemovePane(const std::string& pane_id) {
  auto it = std::find_if(panes_.begin(), panes_.end(),
                         [&pane_id](const SplitPane& p) {
                           return p.id == pane_id;
                         });

  if (it != panes_.end()) {
    panes_.erase(it);
    UpdatePanePositions();
    PreferredSizeChanged();
  }
}

void SplitViewContainer::SetActivePane(const std::string& pane_id) {
  for (auto& pane : panes_) {
    pane.is_active = (pane.id == pane_id);
  }
  active_pane_id_ = pane_id;
}

const std::string& SplitViewContainer::GetActivePaneId() const {
  return active_pane_id_;
}

void SplitViewContainer::SetPaneFlexWeight(const std::string& pane_id,
                                           int weight) {
  auto it = std::find_if(panes_.begin(), panes_.end(),
                         [&pane_id](const SplitPane& p) {
                           return p.id == pane_id;
                         });

  if (it != panes_.end()) {
    it->flex_weight = weight;
    UpdatePanePositions();
  }
}

int SplitViewContainer::GetPaneCount() const {
  return static_cast<int>(panes_.size());
}

const std::vector<SplitPane>& SplitViewContainer::GetPanes() const {
  return panes_;
}

void SplitViewContainer::ToggleOrientation() {
  orientation_ = (orientation_ == SplitOrientation::kHorizontal)
                     ? SplitOrientation::kVertical
                     : SplitOrientation::kHorizontal;
  UpdatePanePositions();
  PreferredSizeChanged();
}

void SplitViewContainer::ResetToSinglePane() {
  if (!panes_.empty()) {
    SplitPane first_pane = panes_[0];
    panes_.clear();
    panes_.push_back(first_pane);
    UpdatePanePositions();
    PreferredSizeChanged();
  }
}

std::string SplitViewContainer::SaveLayout() const {
  // TODO: Serialize split layout to JSON
  return "{}";
}

void SplitViewContainer::LoadLayout(const std::string& layout_json) {
  // TODO: Deserialize split layout from JSON
}

void SplitViewContainer::CreateLayout() {
  // No layout manager - we manage pane positions manually
}

void SplitViewContainer::UpdatePanePositions() {
  if (panes_.empty()) {
    return;
  }

  pane_positions_.clear();

  int total_weight = 0;
  for (const auto& pane : panes_) {
    total_weight += pane.flex_weight;
  }

  if (total_weight == 0) {
    return;
  }

  int available_space =
      (orientation_ == SplitOrientation::kHorizontal)
          ? width() - (static_cast<int>(panes_.size()) - 1) * kDividerWidth
          : height() - (static_cast<int>(panes_.size()) - 1) * kDividerWidth;

  int current_pos = 0;
  for (const auto& pane : panes_) {
    int pane_size = (available_space * pane.flex_weight) / total_weight;
    current_pos += pane_size;
    pane_positions_.push_back(current_pos);
  }
}

void SplitViewContainer::DrawDivider(gfx::Canvas* canvas) {
  const auto& palette = ThemeEngine::Get()->GetPalette();

  for (size_t i = 0; i < pane_positions_.size() - 1; ++i) {
    int divider_pos = pane_positions_[i];

    gfx::Rect divider_rect;
    if (orientation_ == SplitOrientation::kHorizontal) {
      divider_rect = gfx::Rect(
          divider_pos - kDividerWidth / 2, 0,
          kDividerWidth, height());
    } else {
      divider_rect = gfx::Rect(
          0, divider_pos - kDividerWidth / 2,
          width(), kDividerWidth);
    }

    // Draw divider background
    canvas->FillRect(palette.border, divider_rect);

    // Draw divider handle (small circle in center)
    gfx::Point center = divider_rect.CenterPoint();
    SkColor handle_color = is_divider_dragging_
                               ? palette.accent
                               : palette.foreground_secondary;
    canvas->FillCircle(handle_color, center, 3);
  }
}

void SplitViewContainer::HandleDividerDrag(int delta) {
  // TODO: Adjust pane flex weights based on drag delta
  // This is a simplified version - real implementation would
  // intelligently redistribute flex weights
  PreferredSizeChanged();
}

void SplitViewContainer::MaximizePane(const std::string& pane_id) {
  // TODO: Maximize a pane to fill the entire split view
}

void SplitViewContainer::RestorePane(const std::string& pane_id) {
  // TODO: Restore a maximized pane
}

}  // namespace oint
