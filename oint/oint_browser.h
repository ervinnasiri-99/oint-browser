// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_OINT_OINT_BROWSER_H_
#define CHROME_BROWSER_OINT_OINT_BROWSER_H_

#include <memory>
#include <string>

#include "base/memory/raw_ptr.h"
#include "base/memory/weak_ptr.h"
#include "chrome/browser/ui/browser.h"
#include "chrome/browser/ui/views/frame/browser_view.h"

namespace oint {

// Oint Browser - Main browser integration class
class OintBrowser : public Browser::TabStripModelObserver {
 public:
  OintBrowser(Browser* browser);
  ~OintBrowser() override;

  // Get the Oint browser instance for a given Browser
  static OintBrowser* From(Browser* browser);

  // Initialize Oint browser features
  void Initialize();

  // Shutdown Oint browser
  void Shutdown();

  // Get the browser
  Browser* GetBrowser() const;

  // Get the browser view
  BrowserView* GetBrowserView() const;

  // Tab management
  void SetupVerticalTabs();
  void SetupSidebar();
  void SetupCommandPalette();

  // Workspace management
  void SwitchToWorkspace(const std::string& workspace_id);
  std::string GetCurrentWorkspaceId() const;

  // Session management
  void AutoSaveSession();
  void RestoreLastSession();

  // Privacy
  void UpdatePrivacyMode();
  void ClearBrowsingData(bool cookies, bool cache, bool history);

  // Customization
  void ApplyTheme(const std::string& theme_id);
  void ApplyLayout(const std::string& layout_id);

  // Browser::TabStripModelObserver
  void OnTabStripModelChanged(
      TabStripModel* tab_strip_model,
      const TabStripModelChange& change,
      const TabStripSelectionChange& selection) override;
  void OnTabChanged(TabStripModel* tab_strip_model,
                    content::WebContents* web_contents,
                    TabChangeType change_type) override;

 private:
  void InitializeDesignSystem();
  void InitializeServices();
  void SetupUIComponents();
  void LoadUserSettings();

  raw_ptr<Browser> browser_ = nullptr;
  raw_ptr<BrowserView> browser_view_ = nullptr;

  std::string current_workspace_id_;
  bool initialized_ = false;

  base::WeakPtrFactory<OintBrowser> weak_ptr_factory_{this};
};

}  // namespace oint

#endif  // CHROME_BROWSER_OINT_OINT_BROWSER_H_
