// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_ACCESSIBILITY_ACCESSIBILITY_MANAGER_H_
#define CHROME_BROWSER_UI_VIEWS_ACCESSIBILITY_ACCESSIBILITY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "base/observer_list.h"
#include "base/observer_list_types.h"
#include "ui/views/view.h"

namespace oint {

// Accessibility role
enum class AccessibilityRole {
  kNone,
  kButton,
  kLink,
  kHeading,
  kTextField,
  kCheckBox,
  kRadioButton,
  kComboBox,
  kSlider,
  kTab,
  kTabList,
  kTabPanel,
  kMenuItem,
  kMenu,
  kToolbar,
  kStatusBar,
  kDialog,
  kAlert,
  kArticle,
  kNavigation,
  kMain,
  kComplementary,
  kRegion,
  kTable,
  kRow,
  kCell,
  kList,
  kListItem,
  kImage,
  kVideo,
  kAudio,
};

// Accessibility state
struct AccessibilityState {
  bool enabled = true;
  bool screen_reader_active = false;
  bool high_contrast_enabled = false;
  bool reduced_motion_enabled = false;
  bool keyboard_navigation_enabled = true;
  bool focus_indicators_enabled = true;
  bool announcements_enabled = true;
};

// Accessible view wrapper
class AccessibleView {
 public:
  AccessibleView(views::View* view);
  ~AccessibleView();

  // Set/get accessible name
  void SetAccessibleName(const std::u16string& name);
  const std::u16string& GetAccessibleName() const;

  // Set/get accessible description
  void SetAccessibleDescription(const std::u16string& description);
  const std::u16string& GetAccessibleDescription() const;

  // Set/get accessible role
  void SetRole(AccessibilityRole role);
  AccessibilityRole GetRole() const;

  // Set/get accessible state
  void SetState(const AccessibilityState& state);
  const AccessibilityState& GetState() const;

  // Set/get tab index
  void SetTabIndex(int index);
  int GetTabIndex() const;

  // Set/get accessible value
  void SetValue(const std::u16string& value);
  const std::u16string& GetValue() const;

  // Set/get accessible bounds
  void SetBounds(const gfx::Rect& bounds);
  const gfx::Rect& GetBounds() const;

  // Check if view is focusable
  bool IsFocusable() const;

  // Set focusable state
  void SetFocusable(bool focusable);

  // Check if view is visible to screen readers
  bool IsVisible() const;

  // Set visible state
  void SetVisible(bool visible);

  // Get underlying view
  views::View* GetView() const;

 private:
  raw_ptr<views::View> view_ = nullptr;
  std::u16string accessible_name_;
  std::u16string accessible_description_;
  AccessibilityRole role_ = AccessibilityRole::kNone;
  AccessibilityState state_;
  int tab_index_ = 0;
  std::u16string value_;
  gfx::Rect bounds_;
  bool focusable_ = true;
  bool visible_ = true;
};

// Accessibility manager
class AccessibilityManager {
 public:
  class Observer : public base::CheckedObserver {
   public:
    virtual void OnAccessibilityStateChanged(
        const AccessibilityState& state) = 0;
    virtual void OnFocusChanged(views::View* focused_view) = 0;
    virtual void OnAnnouncementRequested(const std::u16string& text) = 0;
  };

  AccessibilityManager();
  ~AccessibilityManager();

  // Get singleton instance
  static AccessibilityManager* Get();

  // Get current accessibility state
  const AccessibilityState& GetState() const;

  // Set accessibility state
  void SetState(const AccessibilityState& state);

  // Enable/disable accessibility
  void SetEnabled(bool enabled);
  bool IsEnabled() const;

  // Screen reader support
  void SetScreenReaderActive(bool active);
  bool IsScreenReaderActive() const;

  // High contrast mode
  void SetHighContrastEnabled(bool enabled);
  bool IsHighContrastEnabled() const;

  // Reduced motion
  void SetReducedMotionEnabled(bool enabled);
  bool IsReducedMotionEnabled() const;

  // Keyboard navigation
  void SetKeyboardNavigationEnabled(bool enabled);
  bool IsKeyboardNavigationEnabled() const;

  // Focus indicators
  void SetFocusIndicatorsEnabled(bool enabled);
  bool AreFocusIndicatorsEnabled() const;

  // Make announcement to screen reader
  void Announce(const std::u16string& text);

  // Set focus to view
  void SetFocus(views::View* view);

  // Get focused view
  views::View* GetFocusedView() const;

  // Move focus to next/previous focusable view
  void MoveFocusNext();
  void MoveFocusPrevious();

  // Register accessible view
  void RegisterView(AccessibleView* view);

  // Unregister accessible view
  void UnregisterView(AccessibleView* view);

  // Get all registered views
  std::vector<AccessibleView*> GetRegisteredViews() const;

  // Get focusable views
  std::vector<AccessibleView*> GetFocusableViews() const;

  // Check if view is focusable
  bool IsViewFocusable(const views::View* view) const;

  // Get accessible role name
  static std::string GetRoleName(AccessibilityRole role);

  // Get accessible state description
  static std::u16string GetStateDescription(const AccessibilityState& state);

  // Observer management
  void AddObserver(Observer* observer);
  void RemoveObserver(Observer* observer);

 private:
  void NotifyAccessibilityStateChanged(const AccessibilityState& state);
  void NotifyFocusChanged(views::View* focused_view);
  void NotifyAnnouncementRequested(const std::u16string& text);

  // Update from system settings
  void UpdateFromSystemSettings();

  // Accessibility state
  AccessibilityState state_;

  // Focus management
  raw_ptr<views::View> focused_view_ = nullptr;
  std::vector<raw_ptr<AccessibleView>> registered_views_;

  // Observer list
  base::ObserverList<Observer> observers_;

  // Singleton instance
  static AccessibilityManager* instance_;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_ACCESSIBILITY_ACCESSIBILITY_MANAGER_H_
