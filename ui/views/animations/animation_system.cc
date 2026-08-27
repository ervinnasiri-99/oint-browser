// Copyright 2026 The Oint Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/views/animations/animation_system.h"

#include "base/no_destructor.h"
#include "ui/gfx/animation/linear_animation.h"
#include "ui/gfx/animation/tween.h"

namespace oint {

// AnimationInstance
AnimationInstance::AnimationInstance(const AnimationConfig& config,
                                   AnimationSystemDelegate* delegate)
    : config_(config), delegate_(delegate) {}

AnimationInstance::~AnimationInstance() {
  if (animation_) {
    animation_->Stop();
  }
}

void AnimationInstance::Start() {
  if (running_) {
    return;
  }

  // Check if animations are disabled or reduced motion is preferred
  AnimationSystem* system = AnimationSystem::Get();
  if (!system->IsAnimationsEnabled() ||
      (config_.respect_reduced_motion &&
       system->IsReducedMotionPreferred())) {
    // Skip animation, jump to end state
    current_progress_ = 1.0f;
    if (delegate_) {
      delegate_->OnAnimationStarted(config_.type);
      delegate_->OnAnimationProgress(1.0f);
      delegate_->OnAnimationCompleted(config_.type);
    }
    return;
  }

  // Calculate actual duration with multiplier
  base::TimeDelta actual_duration =
      base::Milliseconds(config_.duration.InMilliseconds() *
                         system->GetDurationMultiplier());

  // Create animation
  animation_ = std::make_unique<gfx::LinearAnimation>(
      actual_duration, gfx::Tween::TYPE_EASE_OUT, this);

  running_ = true;
  paused_ = false;

  if (delegate_) {
    delegate_->OnAnimationStarted(config_.type);
  }

  animation_->Start();
}

void AnimationInstance::Stop() {
  if (!running_) {
    return;
  }

  if (animation_) {
    animation_->Stop();
  }

  running_ = false;
  paused_ = false;
}

void AnimationInstance::Pause() {
  if (!running_ || paused_) {
    return;
  }

  if (animation_) {
    animation_->Stop();
  }

  paused_ = true;
}

void AnimationInstance::Resume() {
  if (!running_ || !paused_) {
    return;
  }

  paused_ = false;

  // Resume animation from current progress
  AnimationSystem* system = AnimationSystem::Get();
  base::TimeDelta remaining =
      base::Milliseconds(config_.duration.InMilliseconds() *
                         system->GetDurationMultiplier() *
                         (1.0f - current_progress_));

  animation_ = std::make_unique<gfx::LinearAnimation>(
      remaining, gfx::Tween::TYPE_EASE_OUT, this);

  animation_->Start();
}

float AnimationInstance::GetProgress() const {
  return current_progress_;
}

float AnimationInstance::GetOpacityValue() const {
  return gfx::Tween::CalculateValue(
      gfx::Tween::EASE_OUT, current_progress_,
      config_.start_opacity, config_.end_opacity);
}

gfx::Vector2dF AnimationInstance::GetOffsetValue() const {
  float progress = gfx::Tween::CalculateValue(
      gfx::Tween::EASE_OUT, current_progress_, 0.0f, 1.0f);

  return gfx::Vector2dF(
      config_.start_offset.x() +
          (config_.end_offset.x() - config_.start_offset.x()) * progress,
      config_.start_offset.y() +
          (config_.end_offset.y() - config_.start_offset.y()) * progress);
}

float AnimationInstance::GetScaleValue() const {
  return gfx::Tween::CalculateValue(
      gfx::Tween::EASE_OUT, current_progress_,
      config_.start_scale, config_.end_scale);
}

bool AnimationInstance::IsRunning() const {
  return running_;
}

bool AnimationInstance::IsPaused() const {
  return paused_;
}

void AnimationInstance::AnimationProgressed(const gfx::Animation* animation) {
  current_progress_ = animation->GetCurrentValue();

  if (delegate_) {
    delegate_->OnAnimationProgress(current_progress_);
  }
}

void AnimationInstance::AnimationCanceled(const gfx::Animation* animation) {
  running_ = false;

  if (delegate_) {
    delegate_->OnAnimationCanceled(config_.type);
  }
}

void AnimationInstance::AnimationEnded(const gfx::Animation* animation) {
  current_progress_ = 1.0f;
  running_ = false;

  if (delegate_) {
    delegate_->OnAnimationProgress(1.0f);
    delegate_->OnAnimationCompleted(config_.type);
  }
}

// AnimationSystem
AnimationSystem* AnimationSystem::instance_ = nullptr;

AnimationSystem::AnimationSystem() {
  instance_ = this;
  UpdateReducedMotionFromSystem();
}

AnimationSystem::~AnimationSystem() {
  instance_ = nullptr;
}

// Static getter
AnimationSystem* AnimationSystem::Get() {
  if (!instance_) {
    static base::NoDestructor<AnimationSystem> instance;
    instance_ = instance.get();
  }
  return instance_;
}

std::unique_ptr<AnimationInstance> AnimationSystem::CreateAnimation(
    const AnimationConfig& config,
    AnimationSystemDelegate* delegate) {
  auto animation = std::make_unique<AnimationInstance>(config, delegate);
  active_animations_.push_back(std::move(animation));
  return active_animations_.back().get();
}

bool AnimationSystem::IsAnimationsEnabled() const {
  return animations_enabled_;
}

void AnimationSystem::SetAnimationsEnabled(bool enabled) {
  animations_enabled_ = enabled;
}

bool AnimationSystem::IsReducedMotionPreferred() const {
  return reduced_motion_preferred_;
}

void AnimationSystem::SetReducedMotionPreference(bool prefer_reduced_motion) {
  reduced_motion_preferred_ = prefer_reduced_motion;
}

float AnimationSystem::GetDurationMultiplier() const {
  return duration_multiplier_;
}

void AnimationSystem::SetDurationMultiplier(float multiplier) {
  duration_multiplier_ = multiplier;
}

// static
AnimationConfig AnimationSystem::CreateFadeInConfig(
    base::TimeDelta duration) {
  AnimationConfig config;
  config.type = AnimationType::kFadeIn;
  config.curve = AnimationCurve::kEaseOut;
  config.duration = duration;
  config.start_opacity = 0.0f;
  config.end_opacity = 1.0f;
  return config;
}

// static
AnimationConfig AnimationSystem::CreateFadeOutConfig(
    base::TimeDelta duration) {
  AnimationConfig config;
  config.type = AnimationType::kFadeOut;
  config.curve = AnimationCurve::kEaseOut;
  config.duration = duration;
  config.start_opacity = 1.0f;
  config.end_opacity = 0.0f;
  return config;
}

// static
AnimationConfig AnimationSystem::CreateSlideInLeftConfig(
    base::TimeDelta duration) {
  AnimationConfig config;
  config.type = AnimationType::kSlideInLeft;
  config.curve = AnimationCurve::kEaseOut;
  config.duration = duration;
  config.start_offset = gfx::Vector2dF(-100, 0);
  config.end_offset = gfx::Vector2dF(0, 0);
  return config;
}

// static
AnimationConfig AnimationSystem::CreateSlideInRightConfig(
    base::TimeDelta duration) {
  AnimationConfig config;
  config.type = AnimationType::kSlideInRight;
  config.curve = AnimationCurve::kEaseOut;
  config.duration = duration;
  config.start_offset = gfx::Vector2dF(100, 0);
  config.end_offset = gfx::Vector2dF(0, 0);
  return config;
}

// static
AnimationConfig AnimationSystem::CreateSlideInUpConfig(
    base::TimeDelta duration) {
  AnimationConfig config;
  config.type = AnimationType::kSlideInUp;
  config.curve = AnimationCurve::kEaseOut;
  config.duration = duration;
  config.start_offset = gfx::Vector2dF(0, 50);
  config.end_offset = gfx::Vector2dF(0, 0);
  return config;
}

// static
AnimationConfig AnimationSystem::CreateSlideInDownConfig(
    base::TimeDelta duration) {
  AnimationConfig config;
  config.type = AnimationType::kSlideInDown;
  config.curve = AnimationCurve::kEaseOut;
  config.duration = duration;
  config.start_offset = gfx::Vector2dF(0, -50);
  config.end_offset = gfx::Vector2dF(0, 0);
  return config;
}

// static
AnimationConfig AnimationSystem::CreateScaleInConfig(
    base::TimeDelta duration) {
  AnimationConfig config;
  config.type = AnimationType::kScaleIn;
  config.curve = AnimationCurve::kEaseOut;
  config.duration = duration;
  config.start_scale = 0.8f;
  config.end_scale = 1.0f;
  return config;
}

// static
AnimationConfig AnimationSystem::CreateCollapseConfig(
    base::TimeDelta duration) {
  AnimationConfig config;
  config.type = AnimationType::kCollapse;
  config.curve = AnimationCurve::kEaseOut;
  config.duration = duration;
  config.start_scale = 1.0f;
  config.end_scale = 0.0f;
  return config;
}

// static
AnimationConfig AnimationSystem::CreateExpandConfig(
    base::TimeDelta duration) {
  AnimationConfig config;
  config.type = AnimationType::kExpand;
  config.curve = AnimationCurve::kEaseOut;
  config.duration = duration;
  config.start_scale = 0.0f;
  config.end_scale = 1.0f;
  return config;
}

void AnimationSystem::UpdateReducedMotionFromSystem() {
  // TODO: Query system for reduced motion preference
  // On Windows: Check accessibility settings
  // On macOS: Check NSUserDefaults "reduceMotionEnabled"
  // On Linux: Check prefers-reduced-motion media query
  reduced_motion_preferred_ = false;
}

}  // namespace oint
