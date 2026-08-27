// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_IDENTITY_BROWSER_IDENTITY_H_
#define CHROME_BROWSER_UI_VIEWS_IDENTITY_BROWSER_IDENTITY_H_

#include <string>

#include "base/strings/string_util_forward.h"
#include "third_party/skia/include/core/SkColor.h"

namespace oint {

// Browser identity information for Oint Browser
class BrowserIdentity {
 public:
  // Get the browser name
  static const std::u16string& GetBrowserName();

  // Get the browser version string
  static const std::u16string& GetVersionString();

  // Get the browser copyright
  static const std::u16string& GetCopyright();

  // Get the browser description
  static const std::u16string& GetDescription();

  // Get the primary brand color
  static SkColor GetBrandColor();

  // Get the secondary brand color
  static SkColor GetSecondaryBrandColor();

  // Get the browser name as ASCII string
  static const std::string& GetBrowserNameASCII();

  // Get the internal name (for build system)
  static const std::string& GetInternalName();

 private:
  BrowserIdentity() = delete;
  ~BrowserIdentity() = delete;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_IDENTITY_BROWSER_IDENTITY_H_
