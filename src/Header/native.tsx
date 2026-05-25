import React, { Component, ReactNode } from 'react';
import type { ViewProps } from 'react-native';
import { PullToRefreshOffsetChangedEvent, PullToRefreshStateChangedEvent } from '../types';

interface NativePullToRefreshHeaderProps extends ViewProps {
  onRefresh?: () => void;
  onStateChanged?: (event: PullToRefreshStateChangedEvent) => void;
  onOffsetChanged?: (event: PullToRefreshOffsetChangedEvent) => void;
  refreshing: boolean;
}

// 检测是否启用了新架构 (Fabric)
const isFabricEnabled = (globalThis as any).nativeFabricUIManager != null;

// 使用惰性加载避免 Metro bundler 静态分析问题
let NativeRefreshHeaderComponent: any;
let FabricCommands: any = null;

if (isFabricEnabled) {
  const NativeModule = require('./RefreshHeaderNativeComponent');
  NativeRefreshHeaderComponent = NativeModule.default;
  FabricCommands = NativeModule.Commands;
} else {
  const { requireNativeComponent } = require('react-native');
  NativeRefreshHeaderComponent = requireNativeComponent('RefreshHeader');
}

type NativePullToRefreshHeaderInstance = InstanceType<typeof NativeRefreshHeaderComponent>;

const PullToRefreshHeaderCommands = {
  setNativeRefreshing(componentOrHandle: NativePullToRefreshHeaderInstance, refreshing: boolean) {
    if (isFabricEnabled && FabricCommands) {
      FabricCommands.setNativeRefreshing(componentOrHandle, refreshing);
    } else {
      const { findNodeHandle, UIManager } = require('react-native');
      UIManager.dispatchViewManagerCommand(
        findNodeHandle(componentOrHandle),
        'setNativeRefreshing',
        [refreshing]
      );
    }
  },
};

class PullToRefreshHeader extends Component<NativePullToRefreshHeaderProps> {
  _nativeRef: NativePullToRefreshHeaderInstance | null = null;
  _lastNativeRefreshing = false;

  _onRefresh = () => {
    this._lastNativeRefreshing = true;
    this.props?.onRefresh?.();
    this.forceUpdate();
  };

  _setNativeRef = (ref: NativePullToRefreshHeaderInstance) => {
    this._nativeRef = ref;
  };

  componentDidMount() {
    this._lastNativeRefreshing = this.props.refreshing;
  }

  componentDidUpdate(prevProps: NativePullToRefreshHeaderProps) {
    if (this.props.refreshing !== prevProps.refreshing) {
      this._lastNativeRefreshing = this.props.refreshing;
    } else if (this.props.refreshing !== this._lastNativeRefreshing && this._nativeRef) {
      PullToRefreshHeaderCommands.setNativeRefreshing(this._nativeRef, this.props.refreshing);
      this._lastNativeRefreshing = this.props.refreshing;
    }
  }

  render(): ReactNode {
    const NativeComponent = NativeRefreshHeaderComponent;
    // Fabric Header 在 Yoga 布局占据高度，把内容的 measure() 坐标推高，但 SmartRefreshLayout 在 native 层把 header 藏在屏幕外、内容从顶部开始渲染，导致触摸坐标与 RN 的 bounds check 坐标不在同一坐标系，手指点在 RN view 上时被判定为"移出按压区域"而丢失 onPress。
    const fabricStyle = isFabricEnabled ? { position: 'absolute' as const, left: 0, right: 0 } : undefined;
    return (
      <NativeComponent
        {...this.props}
        style={[this.props.style, fabricStyle]}
        ref={this._setNativeRef}
        onRefresh={this._onRefresh}
      />
    );
  }
}

export { PullToRefreshHeader };
