// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_SPLIT_VIEW_SPLIT_VIEW_CONTAINER_H_
#define CHROME_BROWSER_UI_VIEWS_SPLIT_VIEW_SPLIT_VIEW_CONTAINER_H_

#include <memory>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "ui/views/view.h"

namespace oint {

// Split orientation
enum class SplitOrientation {
  kHorizontal,  // Side by side
  kVertical,    // Top and bottom
};

// Split pane structure
struct SplitPane {
  std::string id;
  std::string tab_id;
  int flex_weight = 1;
  bool is_active = false;
};

// Split view container for multi-panel layouts
class SplitViewContainer : public views::View {
 public:
  SplitViewContainer();
  ~SplitViewContainer() override;

  // views::View
  void Layout() override;
  void OnPaint(gfx::Canvas* canvas) override;
  void OnMouseEvent(ui::MouseEvent* event) override;

  // Set split orientation
  void SetOrientation(SplitOrientation orientation);

  // Get split orientation
  SplitOrientation GetOrientation() const;

  // Add a pane to the split view
  void AddPane(const SplitPane& pane);

  // Remove a pane from the split view
  void RemovePane(const std::string& pane_id);

  // Set active pane
  void SetActivePane(const std::string& pane_id);

  // Get active pane
  const std::string& GetActivePaneId() const;

  // Set pane flex weight
  void SetPaneFlexWeight(const std::string& pane_id, int weight);

  // Get pane count
  int GetPaneCount() const;

  // Get all panes
  const std::vector<SplitPane>& GetPanes() const;

  // Toggle split orientation
  void ToggleOrientation();

  // Reset to single pane
  void ResetToSinglePane();

  // Save split layout
  std::string SaveLayout() const;

  // Load split layout
  void LoadLayout(const std::string& layout_json);

 private:
  void CreateLayout();
  void UpdatePanePositions();
  void DrawDivider(gfx::Canvas* canvas);
  void HandleDividerDrag(int delta);
  void MaximizePane(const std::string& pane_id);
  void RestorePane(const std::string& pane_id);

  // Panes
  std::vector<SplitPane> panes_;
  std::string active_pane_id_;

  // Layout state
  SplitOrientation orientation_ = SplitOrientation::kHorizontal;
  std::vector<int> pane_positions_;
  int divider_position_ = 0;
  bool is_divider_dragging_ = false;
  int divider_drag_start_ = 0;

  // Divider appearance
  static constexpr int kDividerWidth = 4;
  static constexpr int kDividerHitArea = 8;

  // Element identifiers
  static constexpr int kSplitViewElementId = 6001;
  static constexpr int kDividerElementId = 6002;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_SPLIT_VIEW_SPLIT_VIEW_CONTAINER_H_
