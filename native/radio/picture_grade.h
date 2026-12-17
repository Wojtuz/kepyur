// A measure of the picture (analog: the sync's depth over its noise; HDZero: the share of its blocks damaged) held
// over half seconds, for the apps' edges: poor once a window's mean is past `line`, ok again only once one is past
// `back`, so a picture on the line does not flicker. Which way is worse follows from the two: back above line, lower
// is worse; back below line, higher is worse.
#pragma once
#include <cstdint>

namespace kp {

class PictureGrade {
 public:
  static constexpr int64_t kWindowMs = 500;
  PictureGrade(float line, float back) : line_(line), back_(back) {}

  // weight 0: ignored. A window closes on the first add kWindowMs or more after it opened, that add's value with it.
  void add(float value, double weight, int64_t now_ms) {
    if (weight <= 0) return;
    if (w_ == 0) t0_ = now_ms;
    sum_ += value * weight, w_ += weight;
    if (now_ms - t0_ < kWindowMs) return;
    const double mean = sum_ / w_;
    const bool lower_worse = back_ > line_;
    if (!poor_ && (lower_worse ? mean < line_ : mean > line_)) poor_ = true;
    else if (poor_ && (lower_worse ? mean > back_ : mean < back_)) poor_ = false;
    sum_ = w_ = 0;
  }
  bool poor() const { return poor_; }
  void reset() { poor_ = false, sum_ = w_ = 0; }

 private:
  float line_, back_;
  bool poor_ = false;
  double sum_ = 0, w_ = 0;
  int64_t t0_ = 0;
};

}  // namespace kp
