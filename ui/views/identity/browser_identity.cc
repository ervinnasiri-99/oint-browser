// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/identity/browser_identity.h"

#include "base/strings/string_util.h"
#include "chrome/browser/ui/views/design_system/design_tokens.h"

namespace oint {

// Browser identity constants
const std::u16string kBrowserName = u"Oint Browser";
const std::u16string kVersionString = u"1.0.0";
const std::u16string kCopyright = u"© 2026 The Oint Browser Authors";
const std::u16string kDescription = u"A next-generation browser for productivity";
const std::string kBrowserNameASCII = "Oint Browser";
const std::string kInternalName = "oint";

// Brand colors (matching accent color from design tokens)
const SkColor kBrandColor = kColorAccent;           // #6C5CE7
const SkColor kSecondaryBrandColor = SkColorSetRGB(0x00, 0xB8, 0x94);  // #00B894

// Static getter methods
const std::u16string& BrowserIdentity::GetBrowserName() {
  return kBrowserName;
}

const std::u16string& BrowserIdentity::GetVersionString() {
  return kVersionString;
}

const std::u16string& BrowserIdentity::GetCopyright() {
  return kCopyright;
}

const std::u16string& BrowserIdentity::GetDescription() {
  return kDescription;
}

SkColor BrowserIdentity::GetBrandColor() {
  return kBrandColor;
}

SkColor BrowserIdentity::GetSecondaryBrandColor() {
  return kSecondaryBrandColor;
}

const std::string& BrowserIdentity::GetBrowserNameASCII() {
  return kBrowserNameASCII;
}

const std::string& BrowserIdentity::GetInternalName() {
  return kInternalName;
}

}  // namespace oint
