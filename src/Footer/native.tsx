import React, { Component, ReactNode } from 'react';
import type { ViewProps } from 'react-native';
import { PullToRefreshOffsetChangedEvent, PullToRefreshStateChangedEvent } from '../types';

interface NativePullToRefreshFooterProps extends ViewProps {
  onRefresh?: () => void;
  onStateChanged?: (event: PullToRefreshStateChangedEvent) => void;
  onOffsetChanged?: (event: PullToRefreshOffsetChangedEvent) => void;
  refreshing: boolean;
  noMoreData?: boolean;
  manual?: boolean;
}

// 检测是否启用了新架构 (Fabric)
const isFabricEnabled = (globalThis as any).nativeFabricUIManager != null;

// 使用惰性加载避免 Metro bundler 静态分析问题
let NativeRefreshFooterComponent: any;
let FabricCommands: any = null;

if (isFabricEnabled) {
  const NativeModule = require('./RefreshFooterNativeComponent');
  NativeRefreshFooterComponent = NativeModule.default;
  FabricCommands = NativeModule.Commands;
} else {
  const { requireNativeComponent } = require('react-native');
  NativeRefreshFooterComponent = requireNativeComponent('RefreshFooter');
}

type NativePullToRefreshFooterInstance = InstanceType<typeof NativeRefreshFooterComponent>;

const PullToRefreshFooterCommands = {
  setNativeRefreshing(componentOrHandle: NativePullToRefreshFooterInstance, refreshing: boolean) {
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

class PullToRefreshFooter extends Component<NativePullToRefreshFooterProps> {
  _nativeRef: NativePullToRefreshFooterInstance | null = null;
  _lastNativeRefreshing = false;

  _onRefresh = () => {
    this._lastNativeRefreshing = true;
    this.props?.onRefresh?.();
    this.forceUpdate();
  };

  _setNativeRef = (ref: NativePullToRefreshFooterInstance) => {
    this._nativeRef = ref;
  };

  componentDidMount() {
    this._lastNativeRefreshing = this.props.refreshing;
  }

  componentDidUpdate(prevProps: NativePullToRefreshFooterProps) {
    if (this.props.refreshing !== prevProps.refreshing) {
      this._lastNativeRefreshing = this.props.refreshing;
    } else if (this.props.refreshing !== this._lastNativeRefreshing && this._nativeRef) {
      PullToRefreshFooterCommands.setNativeRefreshing(this._nativeRef, this.props.refreshing);
      this._lastNativeRefreshing = this.props.refreshing;
    }
  }

  render(): ReactNode {
    const NativeComponent = NativeRefreshFooterComponent;
    return (
      <NativeComponent
        {...this.props}
        ref={this._setNativeRef}
        onRefresh={this._onRefresh}
      />
    );
  }
}

export { PullToRefreshFooter };
