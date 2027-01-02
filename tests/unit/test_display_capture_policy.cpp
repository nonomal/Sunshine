/**
 * @file tests/unit/test_display_capture_policy.cpp
 * @brief Tests for Windows capture output eligibility.
 */
// test includes
#include "../tests_common.h"

// local includes
#include "src/platform/windows/display_capture_policy.h"

namespace {
  constexpr auto succeed = [] {
    return true;
  };
  constexpr auto fail = [] {
    return false;
  };
  constexpr auto unexpected = [] {
    ADD_FAILURE() << "This probe should be skipped";
    return true;
  };
}  // namespace

TEST(DisplayCapturePolicy, ExplicitWgcRequiresOnlyDevice) {
  EXPECT_TRUE(platf::dxgi::is_capture_output_eligible(true, "wgc", succeed, unexpected));
  EXPECT_FALSE(platf::dxgi::is_capture_output_eligible(true, "wgc", fail, unexpected));
}

TEST(DisplayCapturePolicy, DesktopDuplicationAndAutoRequireBothProbes) {
  for (auto capture : {"ddx", ""}) {
    EXPECT_TRUE(platf::dxgi::is_capture_output_eligible(true, capture, succeed, succeed));
    EXPECT_FALSE(platf::dxgi::is_capture_output_eligible(true, capture, succeed, fail));
    EXPECT_FALSE(platf::dxgi::is_capture_output_eligible(true, capture, fail, unexpected));
  }
}

TEST(DisplayCapturePolicy, DetachedOutputsSkipProbes) {
  for (auto capture : {"wgc", "ddx", ""}) {
    EXPECT_FALSE(platf::dxgi::is_capture_output_eligible(false, capture, unexpected, unexpected));
  }
}
