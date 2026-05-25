import type { ViewProps } from 'react-native';

export interface NativePullToRefreshProps extends ViewProps {
  overflow?: string;
}

// 检测是否启用了新架构 (Fabric)
const isFabricEnabled = (globalThis as any).nativeFabricUIManager != null;

// 使用惰性加载避免 Metro bundler 静态分析问题
let NativePullToRefreshComponent: any;

if (isFabricEnabled) {
  NativePullToRefreshComponent = require('./PullToRefreshNativeComponent').default;
} else {
  const { requireNativeComponent } = require('react-native');
  NativePullToRefreshComponent = requireNativeComponent('PullToRefresh');
}

export const NativePullToRefresh = NativePullToRefreshComponent;
