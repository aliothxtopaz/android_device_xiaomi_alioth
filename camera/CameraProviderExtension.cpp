/*
 * Copyright (C) 2024 LibreMobileOS Foundation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "CameraProviderExtension.h"

#include <fstream>

#define TORCH_BRIGHTNESS "brightness"
#define TORCH_MAX_BRIGHTNESS "max_brightness"

#define PM8150L_LEDS \
    "/sys/devices/platform/soc/c440000.qcom,spmi/spmi-0/spmi0-05/" \
    "c440000.qcom,spmi:qcom,pm8150l@5:qcom,leds@d300/leds/"

#define TOGGLE_SWITCH PM8150L_LEDS "led:switch_0/brightness"

static const char* kTorchLedPaths[] = {
        PM8150L_LEDS "led:torch_0",
        PM8150L_LEDS "led:torch_1",
};

template <typename T>
static void set(const std::string& path, const T& value) {
    std::ofstream file(path);
    file << value;
}

template <typename T>
static T get(const std::string& path, const T& def) {
    std::ifstream file(path);
    T result;
    file >> result;
    return file.fail() ? def : result;
}

bool supportsTorchStrengthControlExt() {
    return true;
}

int32_t getTorchDefaultStrengthLevelExt() {
    // Half of the LED maximum is a sane default; 7/255 would be almost off.
    const int32_t max = getTorchMaxStrengthLevelExt();
    return max > 1 ? max / 2 : 1;
}

int32_t getTorchMaxStrengthLevelExt() {
    // Both LEDs have the same maximum, read one.
    return get(std::string(kTorchLedPaths[0]) + "/" + TORCH_MAX_BRIGHTNESS, 0);
}

int32_t getTorchStrengthLevelExt() {
    // Both LEDs are written with the same value, read one.
    return get(std::string(kTorchLedPaths[0]) + "/" + TORCH_BRIGHTNESS, 0);
}

void setTorchStrengthLevelExt(int32_t torchStrength) {
    set(TOGGLE_SWITCH, 0);
    for (const auto& path : kTorchLedPaths) {
        set(std::string(path) + "/" + TORCH_BRIGHTNESS, torchStrength);
    }
    if (torchStrength > 0) set(TOGGLE_SWITCH, 255);
}
