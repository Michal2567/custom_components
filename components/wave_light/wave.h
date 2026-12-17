#pragma once
#include <algorithm>
#include <array>
#include <cstdint>

namespace esphome::wave_light {

// Each edge is a delayed step response. Alternating signs yield a travelling
// pulse even when the off command arrives inside the soft leading edge.
class Wave {
 public:
  void advance(uint32_t now) {
    while (count_ && now - times_[head_] >= duration_) {
      base_ = !base_;
      head_ = (head_ + 1) % times_.size();
      --count_;
    }
  }

  void command(uint32_t now, bool on, uint32_t duration, int width, int length, bool reverse) {
    advance(now);
    if (on == requested_) return;
    requested_ = on;
    if (!count_) {
      // Hold geometry and speed until the train of edges has passed.
      duration_ = std::clamp<uint32_t>(duration, 500u, 10000u);
      length_ = std::max(1, length);
      reverse_ = reverse;
      const float w = std::clamp(width, 1, length_);
      fade_ = duration_ * w / (length_ - 1 + w);
    }
    // More than 100 edges/s cannot be displayed. Merge the newest opposite
    // pair under overload without losing the requested final state.
    if (count_ == times_.size()) {
      --count_;
      return;
    }
    times_[(head_ + count_++) % times_.size()] = now;
  }

  bool active() const { return count_ != 0; }
  bool requested() const { return requested_; }
  float level(uint32_t now, int pixel) const {
    if (!count_) return base_ ? 1.f : 0.f;
    const int pos = reverse_ ? length_ - 1 - pixel : pixel;
    const float delay = (duration_ - fade_) * pos / std::max(1, length_ - 1);
    float y = base_ ? 1.f : 0.f;
    float sign = base_ ? -1.f : 1.f;
    for (unsigned i = 0; i < count_; ++i) {
      const auto elapsed = now - times_[(head_ + i) % times_.size()];
      const float t = (static_cast<float>(elapsed) - delay) / fade_;
      if (t <= 0) break;
      y += sign * (t >= 1 ? 1.f : t*t*t*(10.f + t*(-15.f + 6.f*t)));
      sign = -sign;
    }
    return std::clamp(y, 0.f, 1.f);
  }

 private:
  std::array<uint32_t, 1002> times_{};
  unsigned head_{0}, count_{0};
  uint32_t duration_{2500};
  int length_{1};
  float fade_{1};
  bool reverse_{false}, base_{false}, requested_{false};
};
}  // namespace esphome::wave_light
