#pragma once
#include "esphome/components/light/addressable_light.h"
#include "esphome/components/number/number.h"
#include "esphome/core/hal.h"
#include "wave.h"
#include <cmath>

namespace esphome::wave_light {
class WaveLight : public light::LightOutput, public Component {
 public:
  void configure(light::AddressableLightState *strip, number::Number *duration, int width, bool reverse) {
    strip_ = static_cast<light::AddressableLight *>(strip->get_output());
    duration_ = duration;
    width_ = width;
    reverse_ = reverse;
  }

  light::LightTraits get_traits() override {
    light::LightTraits traits;
    traits.set_supported_color_modes({light::ColorMode::RGB});
    return traits;
  }

  void write_state(light::LightState *state) override {
    if (!strip_ || strip_->is_failed() || strip_->size() < 1) return;
    const auto now = millis();
    wave_.advance(now);
    const bool dark = !wave_.requested() && !wave_.active();
    const bool on = state->remote_values.is_on();
    if (on) {
      // Keep the previous color while the OFF edge follows the ON edge.
      std::array<float, 3> rgb{};
      state->current_values_as_rgb(&rgb[0], &rgb[1], &rgb[2]);
      if (dark) {
        from_ = goal_ = rgb;
        blending_ = false;
      } else if (rgb != goal_) {
        from_ = color_at_(now);
        goal_ = rgb;
        blend_at_ = now;
        blending_ = true;
      }
    }
    const float seconds = std::isfinite(duration_->state) && duration_->state > 0
                              ? std::clamp(duration_->state, .5f, 10.f) : 2.5f;
    wave_.command(now, on, uint32_t(seconds*1000 + .5f), width_, strip_->size(), reverse_);
    enable_loop();
  }

  void loop() override {
    if (!strip_ || strip_->is_failed() || strip_->size() < 1) { disable_loop(); return; }
    const uint32_t now = millis();
    if (now - frame_at_ < 10) return;
    frame_at_ = now;
    wave_.advance(now);
    const auto rgb = color_at_(now);
    for (int i = 0; i < strip_->size(); ++i) {
      const float level = wave_.level(now, i);
      const auto channel = [level](float x) { return uint8_t(255.f*x*level + .5f); };
      // The public RGB light already applied gamma and brightness. The private
      // RMT light stays logically off, so bypass its zero brightness multiplier.
      (*strip_)[i].set_raw(Color(channel(rgb[0]), channel(rgb[1]), channel(rgb[2])));
    }
    strip_->schedule_show();
    if (!wave_.active() && !blending_) disable_loop();
  }

 protected:
  std::array<float, 3> color_at_(uint32_t now) {
    if (!blending_ || now - blend_at_ >= 150) { blending_ = false; return goal_; }
    const float t = (now - blend_at_) / 150.f;
    auto rgb = from_;
    for (unsigned i = 0; i < rgb.size(); ++i) rgb[i] += (goal_[i]-rgb[i])*t;
    return rgb;
  }
  Wave wave_;
  light::AddressableLight *strip_{nullptr};
  number::Number *duration_{nullptr};
  int width_{20};
  bool reverse_{false}, blending_{false};
  uint32_t frame_at_{0}, blend_at_{0};
  std::array<float, 3> from_{}, goal_{};
};
}  // namespace esphome::wave_light
