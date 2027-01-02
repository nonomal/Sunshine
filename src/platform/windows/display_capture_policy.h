/**
 * @file src/platform/windows/display_capture_policy.h
 * @brief Output eligibility for Windows capture backends.
 */
#pragma once

#include <string_view>

namespace platf::dxgi {
  /**
   * @brief Check whether an attached output is eligible for the configured capture backend.
   * @param attached Whether the output is attached to the desktop.
   * @param capture The configured capture backend.
   * @param device_probe Callable that creates the D3D11 device required by both backends.
   * @param duplication_probe Callable that tests Desktop Duplication using that device.
   * @return Whether to consider the output for capture.
   */
  template<class DeviceProbe, class DuplicationProbe>
  constexpr bool is_capture_output_eligible(bool attached, std::string_view capture, DeviceProbe device_probe, DuplicationProbe duplication_probe) {
    return attached && device_probe() && (capture == "wgc" || duplication_probe());
  }
}  // namespace platf::dxgi
