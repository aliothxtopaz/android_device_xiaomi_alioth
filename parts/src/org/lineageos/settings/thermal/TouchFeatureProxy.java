/*
 * Copyright (C) 2023 The LineageOS Project
 *
 * SPDX-License-Identifier: Apache-2.0
 */

package org.lineageos.settings.thermal;

import android.util.Log;

import java.lang.reflect.Method;

/**
 * Reflection wrapper around vendor.xiaomi.hardware.touchfeature@1.0, which is
 * not linked into this build. Calls become no-ops when the HAL is absent.
 */
public final class TouchFeatureProxy {

    private static final String TAG = "XiaomiParts";
    private static final String SERVICE_CLASS =
            "vendor.xiaomi.hardware.touchfeature.V1_0.ITouchFeature";

    private final Object mService;
    private final Method mSetTouchMode;
    private final Method mResetTouchMode;

    private TouchFeatureProxy(Object service, Method setTouchMode, Method resetTouchMode) {
        mService = service;
        mSetTouchMode = setTouchMode;
        mResetTouchMode = resetTouchMode;
    }

    public static TouchFeatureProxy create() {
        try {
            Class<?> clazz = Class.forName(SERVICE_CLASS);
            Object service = clazz.getMethod("getService").invoke(null);
            return new TouchFeatureProxy(service,
                    clazz.getMethod("setTouchMode", int.class, int.class),
                    clazz.getMethod("resetTouchMode", int.class));
        } catch (Throwable t) {
            Log.d(TAG, "TouchFeature HAL not available", t);
            return new TouchFeatureProxy(null, null, null);
        }
    }

    public void setTouchMode(int mode, int value) {
        if (mService == null) return;
        try {
            mSetTouchMode.invoke(mService, mode, value);
        } catch (Throwable t) {
            Log.w(TAG, "setTouchMode failed", t);
        }
    }

    public void resetTouchMode(int mode) {
        if (mService == null) return;
        try {
            mResetTouchMode.invoke(mService, mode);
        } catch (Throwable t) {
            Log.w(TAG, "resetTouchMode failed", t);
        }
    }
}
