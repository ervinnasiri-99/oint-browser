// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_ANIMATIONS_ANIMATION_SYSTEM_H_
#define CHROME_BROWSER_UI_VIEWS_ANIMATIONS_ANIMATION_SYSTEM_H_

#include <memory>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "base/time/time.h"
#include "ui/gfx/animation/animation.h"
#include "ui/gfx/animation/animation_delegate.h"
#include "ui/gfx/geometry/vector2d_f.h"

namespace oint {

// Animation type
enum class AnimationType {
  kFadeIn,
  kFadeOut,
  kSlideInLeft,
  kSlideInRight,
  kSlideInUp,
  kSlideInDown,
  kSlideOutLeft,
  kSlideOutRight,
  kSlideOutUp,
  kSlideOutDown,
  kScaleIn,
  kScaleOut,
  kCollapse,
  kExpand,
};

// Animation curve
enum class AnimationCurve {
  kEaseIn,
  kEaseOut,
  kEaseInOut,
  kLinear,
  kSpring,
};

// Animation configuration
struct AnimationConfig {
  AnimationType type = AnimationType::kFadeIn;
  AnimationCurve curve = AnimationCurve::kEaseOut;
  base::TimeDelta duration = base::Milliseconds(200);
  float start_opacity = 0.0f;
  float end_opacity = 1.0f;
  gfx::Vector2dF start_offset;
  gfx::Vector2dF end_offset;
  float start_scale = 1.0f;
  float end_scale = 1.0f;
  bool respect_reduced_motion = true;
};

// Animation delegate for callbacks
class AnimationSystemDelegate {
 public:
  virtual void OnAnimationStarted(AnimationType type) = 0;
  virtual void OnAnimationProgress(float progress) = 0;
  virtual void OnAnimationCompleted(AnimationType type) = 0;
  virtual void OnAnimationCanceled(AnimationType type) = 0;
};

// Animation instance
class AnimationInstance : public gfx::AnimationDelegate {
 public:
  AnimationInstance(const AnimationConfig& config,
                    AnimationSystemDelegate* delegate);
  ~AnimationInstance() override;

  // Start the animation
  void Start();

  // Stop the animation
  void Stop();

  // Pause the animation
  void Pause();

  // Resume the animation
  void Resume();

  // Get current progress (0.0 to 1.0)
  float GetProgress() const;

  // Get current value based on animation type
  float GetOpacityValue() const;
  gfx::Vector2dF GetOffsetValue() const;
  float GetScaleValue() const;

  // Check if animation is running
  bool IsRunning() const;

  // Check if animation is paused
  bool IsPaused() const;

  // gfx::AnimationDelegate
  void AnimationProgressed(const gfx::Animation* animation) override;
  void AnimationCanceled(const gfx::Animation* animation) override;
  void AnimationEnded(const gfx::Animation* animation) override;

 private:
  AnimationConfig config_;
  raw_ptr<AnimationSystemDelegate> delegate_ = nullptr;
  std::unique_ptr<gfx::Animation> animation_;
  bool running_ = false;
  bool paused_ = false;
  float current_progress_ = 0.0f;
};

// Animation system manages all animations
class AnimationSystem {
 public:
  AnimationSystem();
  ~AnimationSystem();

  // Get singleton instance
  static AnimationSystem* Get();

  // Create an animation
  std::unique_ptr<AnimationInstance> CreateAnimation(
      const AnimationConfig& config,
      AnimationSystemDelegate* delegate);

  // Check if animations are enabled
  bool IsAnimationsEnabled() const;

  // Enable/disable animations
  void SetAnimationsEnabled(bool enabled);

  // Check if reduced motion is preferred
  bool IsReducedMotionPreferred() const;

  // Set reduced motion preference
  void SetReducedMotionPreference(bool prefer_reduced_motion);

  // Get animation duration multiplier
  float GetDurationMultiplier() const;

  // Set animation duration multiplier
  void SetDurationMultiplier(float multiplier);

  // Create preset animations
  static AnimationConfig CreateFadeInConfig(
      base::TimeDelta duration = base::Milliseconds(200));
  static AnimationConfig CreateFadeOutConfig(
      base::TimeDelta duration = base::Milliseconds(200));
  static AnimationConfig CreateSlideInLeftConfig(
      base::TimeDelta duration = base::Milliseconds(250));
  static AnimationConfig CreateSlideInRightConfig(
      base::TimeDelta duration = base::Milliseconds(250));
  static AnimationConfig CreateSlideInUpConfig(
      base::TimeDelta duration = base::Milliseconds(200));
  static AnimationConfig CreateSlideInDownConfig(
      base::TimeDelta duration = base::Milliseconds(200));
  static AnimationConfig CreateScaleInConfig(
      base::TimeDelta duration = base::Milliseconds(150));
  static AnimationConfig CreateCollapseConfig(
      base::TimeDelta duration = base::Milliseconds(200));
  static AnimationConfig CreateExpandConfig(
      base::TimeDelta duration = base::Milliseconds(200));

 private:
  // Check system reduced motion setting
  void UpdateReducedMotionFromSystem();

  // Animation settings
  bool animations_enabled_ = true;
  bool reduced_motion_preferred_ = false;
  float duration_multiplier_ = 1.0f;

  // Active animations
  std::vector<std::unique_ptr<AnimationInstance>> active_animations_;

  // Singleton instance
  static AnimationSystem* instance_;
};

}  // namespace oint

#endif  // CHROME_BROWSER_UI_VIEWS_ANIMATIONS_ANIMATION_SYSTEM_H_
