// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/accessibility/accessibility_manager.h"

#include <algorithm>

#include "base/no_destructor.h"
#include "ui/views/focus/focus_manager.h"

namespace oint {

// AccessibleView
AccessibleView::AccessibleView(views::View* view) : view_(view) {}

AccessibleView::~AccessibleView() = default;

void AccessibleView::SetAccessibleName(const std::u16string& name) {
  accessible_name_ = name;
}

const std::u16string& AccessibleView::GetAccessibleName() const {
  return accessible_name_;
}

void AccessibleView::SetAccessibleDescription(const std::u16string& description) {
  accessible_description_ = description;
}

const std::u16string& AccessibleView::GetAccessibleDescription() const {
  return accessible_description_;
}

void AccessibleView::SetRole(AccessibilityRole role) {
  role_ = role;
}

AccessibilityRole AccessibleView::GetRole() const {
  return role_;
}

void AccessibleView::SetState(const AccessibilityState& state) {
  state_ = state;
}

const AccessibilityState& AccessibleView::GetState() const {
  return state_;
}

void AccessibleView::SetTabIndex(int index) {
  tab_index_ = index;
}

int AccessibleView::GetTabIndex() const {
  return tab_index_;
}

void AccessibleView::SetValue(const std::u16string& value) {
  value_ = value;
}

const std::u16string& AccessibleView::GetValue() const {
  return value_;
}

void AccessibleView::SetBounds(const gfx::Rect& bounds) {
  bounds_ = bounds;
}

const gfx::Rect& AccessibleView::GetBounds() const {
  return bounds_;
}

bool AccessibleView::IsFocusable() const {
  return focusable_;
}

void AccessibleView::SetFocusable(bool focusable) {
  focusable_ = focusable;
}

bool AccessibleView::IsVisible() const {
  return visible_;
}

void AccessibleView::SetVisible(bool visible) {
  visible_ = visible;
}

views::View* AccessibleView::GetView() const {
  return view_;
}

// AccessibilityManager
AccessibilityManager* AccessibilityManager::instance_ = nullptr;

AccessibilityManager::AccessibilityManager() {
  instance_ = this;
  UpdateFromSystemSettings();
}

AccessibilityManager::~AccessibilityManager() {
  instance_ = nullptr;
}

// Static getter
AccessibilityManager* AccessibilityManager::Get() {
  if (!instance_) {
    static base::NoDestructor<AccessibilityManager> instance;
    instance_ = instance.get();
  }
  return instance_;
}

const AccessibilityState& AccessibilityManager::GetState() const {
  return state_;
}

void AccessibilityManager::SetState(const AccessibilityState& state) {
  state_ = state;
  NotifyAccessibilityStateChanged(state);
}

void AccessibilityManager::SetEnabled(bool enabled) {
  state_.enabled = enabled;
  NotifyAccessibilityStateChanged(state_);
}

bool AccessibilityManager::IsEnabled() const {
  return state_.enabled;
}

void AccessibilityManager::SetScreenReaderActive(bool active) {
  state_.screen_reader_active = active;
  NotifyAccessibilityStateChanged(state_);
}

bool AccessibilityManager::IsScreenReaderActive() const {
  return state_.screen_reader_active;
}

void AccessibilityManager::SetHighContrastEnabled(bool enabled) {
  state_.high_contrast_enabled = enabled;
  NotifyAccessibilityStateChanged(state_);
}

bool AccessibilityManager::IsHighContrastEnabled() const {
  return state_.high_contrast_enabled;
}

void AccessibilityManager::SetReducedMotionEnabled(bool enabled) {
  state_.reduced_motion_enabled = enabled;
  NotifyAccessibilityStateChanged(state_);
}

bool AccessibilityManager::IsReducedMotionEnabled() const {
  return state_.reduced_motion_enabled;
}

void AccessibilityManager::SetKeyboardNavigationEnabled(bool enabled) {
  state_.keyboard_navigation_enabled = enabled;
  NotifyAccessibilityStateChanged(state_);
}

bool AccessibilityManager::IsKeyboardNavigationEnabled() const {
  return state_.keyboard_navigation_enabled;
}

void AccessibilityManager::SetFocusIndicatorsEnabled(bool enabled) {
  state_.focus_indicators_enabled = enabled;
  NotifyAccessibilityStateChanged(state_);
}

bool AccessibilityManager::AreFocusIndicatorsEnabled() const {
  return state_.focus_indicators_enabled;
}

void AccessibilityManager::Announce(const std::u16string& text) {
  if (state_.announcements_enabled && state_.screen_reader_active) {
    NotifyAnnouncementRequested(text);
  }
}

void AccessibilityManager::SetFocus(views::View* view) {
  if (focused_view_ != view) {
    focused_view_ = view;
    NotifyFocusChanged(view);

    // Announce the focused view
    if (view) {
      for (auto* accessible_view : registered_views_) {
        if (accessible_view->GetView() == view) {
          std::u16string announcement = accessible_view->GetAccessibleName();
          if (announcement.empty()) {
            announcement = accessible_view->GetAccessibleDescription();
          }
          if (!announcement.empty()) {
            Announce(announcement);
          }
          break;
        }
      }
    }
  }
}

views::View* AccessibilityManager::GetFocusedView() const {
  return focused_view_;
}

void AccessibilityManager::MoveFocusNext() {
  std::vector<AccessibleView*> focusable_views = GetFocusableViews();
  if (focusable_views.empty()) {
    return;
  }

  // Find current focus index
  int current_index = -1;
  for (size_t i = 0; i < focusable_views.size(); ++i) {
    if (focusable_views[i]->GetView() == focused_view_) {
      current_index = static_cast<int>(i);
      break;
    }
  }

  // Move to next view
  int next_index = (current_index + 1) % focusable_views.size();
  SetFocus(focusable_views[next_index]->GetView());
}

void AccessibilityManager::MoveFocusPrevious() {
  std::vector<AccessibleView*> focusable_views = GetFocusableViews();
  if (focusable_views.empty()) {
    return;
  }

  // Find current focus index
  int current_index = -1;
  for (size_t i = 0; i < focusable_views.size(); ++i) {
    if (focusable_views[i]->GetView() == focused_view_) {
      current_index = static_cast<int>(i);
      break;
    }
  }

  // Move to previous view
  int prev_index = (current_index - 1 + focusable_views.size()) %
                   focusable_views.size();
  SetFocus(focusable_views[prev_index]->GetView());
}

void AccessibilityManager::RegisterView(AccessibleView* view) {
  auto it = std::find(registered_views_.begin(), registered_views_.end(), view);
  if (it == registered_views_.end()) {
    registered_views_.push_back(view);
  }
}

void AccessibilityManager::UnregisterView(AccessibleView* view) {
  auto it = std::find(registered_views_.begin(), registered_views_.end(), view);
  if (it != registered_views_.end()) {
    registered_views_.erase(it);
  }
}

std::vector<AccessibleView*> AccessibilityManager::GetRegisteredViews() const {
  return registered_views_;
}

std::vector<AccessibleView*> AccessibilityManager::GetFocusableViews() const {
  std::vector<AccessibleView*> focusable_views;
  for (auto* view : registered_views_) {
    if (view->IsFocusable() && view->IsVisible()) {
      focusable_views.push_back(view);
    }
  }

  // Sort by tab index
  std::sort(focusable_views.begin(), focusable_views.end(),
            [](const AccessibleView* a, const AccessibleView* b) {
              return a->GetTabIndex() < b->GetTabIndex();
            });

  return focusable_views;
}

bool AccessibilityManager::IsViewFocusable(const views::View* view) const {
  for (auto* accessible_view : registered_views_) {
    if (accessible_view->GetView() == view) {
      return accessible_view->IsFocusable();
    }
  }
  return false;
}

// static
std::string AccessibilityManager::GetRoleName(AccessibilityRole role) {
  switch (role) {
    case AccessibilityRole::kNone:
      return "none";
    case AccessibilityRole::kButton:
      return "button";
    case AccessibilityRole::kLink:
      return "link";
    case AccessibilityRole::kHeading:
      return "heading";
    case AccessibilityRole::kTextField:
      return "textbox";
    case AccessibilityRole::kCheckBox:
      return "checkbox";
    case AccessibilityRole::kRadioButton:
      return "radio";
    case AccessibilityRole::kComboBox:
      return "combobox";
    case AccessibilityRole::kSlider:
      return "slider";
    case AccessibilityRole::kTab:
      return "tab";
    case AccessibilityRole::kTabList:
      return "tablist";
    case AccessibilityRole::kTabPanel:
      return "tabpanel";
    case AccessibilityRole::kMenuItem:
      return "menuitem";
    case AccessibilityRole::kMenu:
      return "menu";
    case AccessibilityRole::kToolbar:
      return "toolbar";
    case AccessibilityRole::kStatusBar:
      return "status";
    case AccessibilityRole::kDialog:
      return "dialog";
    case AccessibilityRole::kAlert:
      return "alert";
    case AccessibilityRole::kArticle:
      return "article";
    case AccessibilityRole::kNavigation:
      return "navigation";
    case AccessibilityRole::kMain:
      return "main";
    case AccessibilityRole::kComplementary:
      return "complementary";
    case AccessibilityRole::kRegion:
      return "region";
    case AccessibilityRole::kTable:
      return "table";
    case AccessibilityRole::kRow:
      return "row";
    case AccessibilityRole::kCell:
      return "cell";
    case AccessibilityRole::kList:
      return "list";
    case AccessibilityRole::kListItem:
      return "listitem";
    case AccessibilityRole::kImage:
      return "img";
    case AccessibilityRole::kVideo:
      return "video";
    case AccessibilityRole::kAudio:
      return "audio";
    default:
      return "unknown";
  }
}

// static
std::u16string AccessibilityManager::GetStateDescription(
    const AccessibilityState& state) {
  std::u16string description;

  if (state.screen_reader_active) {
    description += u"Screen reader active. ";
  }
  if (state.high_contrast_enabled) {
    description += u"High contrast mode enabled. ";
  }
  if (state.reduced_motion_enabled) {
    description += u"Reduced motion enabled. ";
  }
  if (!state.keyboard_navigation_enabled) {
    description += u"Keyboard navigation disabled. ";
  }
  if (!state.focus_indicators_enabled) {
    description += u"Focus indicators disabled. ";
  }

  return description;
}

void AccessibilityManager::AddObserver(Observer* observer) {
  observers_.AddObserver(observer);
}

void AccessibilityManager::RemoveObserver(Observer* observer) {
  observers_.RemoveObserver(observer);
}

void AccessibilityManager::NotifyAccessibilityStateChanged(
    const AccessibilityState& state) {
  for (Observer& observer : observers_) {
    observer.OnAccessibilityStateChanged(state);
  }
}

void AccessibilityManager::NotifyFocusChanged(views::View* focused_view) {
  for (Observer& observer : observers_) {
    observer.OnFocusChanged(focused_view);
  }
}

void AccessibilityManager::NotifyAnnouncementRequested(
    const std::u16string& text) {
  for (Observer& observer : observers_) {
    observer.OnAnnouncementRequested(text);
  }
}

void AccessibilityManager::UpdateFromSystemSettings() {
  // TODO: Query system for accessibility settings
  // On Windows: Check accessibility API
  // On macOS: Check NSAccessibility
  // On Linux: Check AT-SPI
  state_.enabled = true;
  state_.keyboard_navigation_enabled = true;
  state_.focus_indicators_enabled = true;
  state_.announcements_enabled = true;
}

}  // namespace oint
