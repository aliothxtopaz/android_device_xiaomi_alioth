/*
 * Copyright (C) 2021 Paranoid Android
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include <string>
#include <vector>

#include <android-base/logging.h>
#include <android-base/properties.h>
#define _REALLY_INCLUDE_SYS__SYSTEM_PROPERTIES_H_
#include <sys/_system_properties.h>
#include <sys/sysinfo.h>

using android::base::GetProperty;

static const std::vector<std::string> ro_props_default_source_order = {
    "odm.", "product.", "system.", "system_ext.", "vendor.", "",
};

void property_override(char const prop[], char const value[], bool add = true) {
    prop_info* pi;

    pi = (prop_info*)__system_property_find(prop);
    if (pi)
        __system_property_update(pi, value, strlen(value));
    else if (add)
        __system_property_add(prop, strlen(prop), value, strlen(value));
}

void set_ro_build_prop(const std::string& prop, const std::string& value, bool product = false) {
    for (const auto& source : ro_props_default_source_order) {
        std::string prop_name = product
                ? ("ro.product." + source + prop)
                : ("ro." + source + "build." + prop);
        property_override(prop_name.c_str(), value.c_str(), true);
    }
}

void set_variant_props(const char* marketname, const char* sku, const char* brand,
                       const char* device, const char* model, const char* name,
                       const char* mod_device, const char* fingerprint,
                       const char* build_id, const char* incremental,
                       const char* description) {
    property_override("bluetooth.device.default_name", marketname);
    property_override("vendor.usb.product_string", marketname);
    property_override("ro.boot.hardware.sku", sku);

    set_ro_build_prop("brand", brand, true);
    set_ro_build_prop("device", device, true);
    set_ro_build_prop("manufacturer", "Xiaomi", true);
    set_ro_build_prop("marketname", marketname, true);
    set_ro_build_prop("mod_device", mod_device, true);
    set_ro_build_prop("model", model, true);
    set_ro_build_prop("name", name, true);

    set_ro_build_prop("fingerprint", fingerprint);
    property_override("ro.bootimage.build.fingerprint", fingerprint);
    set_ro_build_prop("id", build_id);
    set_ro_build_prop("version.incremental", incremental);
    property_override("ro.build.description", description);
}

void load_dalvikvm_properties() {
    struct sysinfo sys;
    sysinfo(&sys);
    if(sys.totalram > 6144ull * 1024 * 1024) {
    // from - phone-xhdpi-8192-dalvik-heap.mk
        property_override("dalvik.vm.heapstartsize", "24m");
        property_override("dalvik.vm.heaptargetutilization", "0.46");
        property_override("dalvik.vm.heapmaxfree", "48m");
    }
}

void load_redmi_k40() {
    set_variant_props(
        "Redmi K40", "pro", "Redmi", "alioth", "M2012K11AC", "alioth", "alioth",
        "Redmi/alioth/alioth:13/TKQ1.221114.001/V816.0.6.0.TKHCNXM:user/release-keys",
        "TKQ1.221114.001", "V816.0.6.0.TKHCNXM",
        "alioth-user 13 TKQ1.221114.001 V816.0.6.0.TKHCNXM release-keys");
}

void load_poco_f3() {
    set_variant_props(
        "POCO F3", "pro", "POCO", "alioth", "M2012K11AG", "alioth_global", "alioth_global",
        "POCO/alioth_global/alioth:13/TKQ1.221114.001/V816.0.3.0.TKHMIXM:user/release-keys",
        "TKQ1.221114.001", "V816.0.3.0.TKHMIXM",
        "alioth_global-user 13 TKQ1.221114.001 V816.0.3.0.TKHMIXM release-keys");
}

void load_xiaomi_mi11x() {
    set_variant_props(
        "Mi 11X", "std", "Mi", "aliothin", "M2012K11AI", "aliothin", "aliothin",
        "Mi/aliothin/aliothin:13/TKQ1.221114.001/V816.0.2.0.TKHINXM:user/release-keys",
        "TKQ1.221114.001", "V816.0.2.0.TKHINXM",
        "aliothin-user 13 TKQ1.221114.001 V816.0.2.0.TKHINXM release-keys");
}

void vendor_load_properties() {
    std::string region = GetProperty("ro.boot.hwc", "");
    if (access("/system/bin/recovery", F_OK) != 0) {
        if (region.find("INDIA") != std::string::npos) {
            load_xiaomi_mi11x();
        } else if (region.find("CN") != std::string::npos) {
            load_redmi_k40();
        } else {
            load_poco_f3();
        }
    }

    load_dalvikvm_properties();
}
