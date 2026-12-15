// This file is part of the Hain package.
//
// Copyright (c) 2026, Michael Multerer
//
// All rights reserved.
//
// This source code is subject to the GNU Affero General Public License v3.0
// license and without any warranty, see <https://github.com/muchip/hain>
// for further information.
//
#ifndef HAIN_UTIL_TICTOC__
#define HAIN_UTIL_TICTOC__

#include "Macros.h"

namespace Hain {
class Tictoc {
 public:
  void tic(void) { start_ = Clock::now(); }
  Scalar toc(void) {
    const std::chrono::duration<Scalar> dtime = Clock::now() - start_;
    return dtime.count();
  }
  Scalar toc(const std::string &message) {
    const Scalar dtime = toc();
    std::cout << message << " " << dtime << "sec.\n";
    return dtime;
  }

 private:
  using Clock = std::chrono::steady_clock;
  Clock::time_point start_;
};
}  // namespace Hain
#endif
