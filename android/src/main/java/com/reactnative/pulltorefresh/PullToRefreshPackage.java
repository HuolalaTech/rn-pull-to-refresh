package com.reactnative.pulltorefresh;

import androidx.annotation.NonNull;

import com.facebook.react.ReactPackage;
import com.facebook.react.bridge.NativeModule;
import com.facebook.react.bridge.ReactApplicationContext;
import com.facebook.react.defaults.DefaultNewArchitectureEntryPoint;
import com.facebook.react.uimanager.ViewManager;
import com.reactnative.pulltorefresh.fabric.FabricPullToRefreshFooterManager;
import com.reactnative.pulltorefresh.fabric.FabricPullToRefreshHeaderManager;
import com.reactnative.pulltorefresh.fabric.FabricPullToRefreshManager;

import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public class PullToRefreshPackage implements ReactPackage {
    @NonNull
    @Override
    public List<NativeModule> createNativeModules(@NonNull ReactApplicationContext reactContext) {
        return Collections.emptyList();
    }

    @NonNull
    @Override
    public List<ViewManager> createViewManagers(@NonNull ReactApplicationContext reactContext) {
        if (DefaultNewArchitectureEntryPoint.getFabricEnabled()) {
            return Arrays.asList(
                    new FabricPullToRefreshManager(),
                    new FabricPullToRefreshHeaderManager(),
                    new FabricPullToRefreshFooterManager()
            );
        }

        return Arrays.asList(
                new PullToRefreshManager(),
                new PullToRefreshHeaderManager(),
                new PullToRefreshFooterManager()
        );
    }
}
