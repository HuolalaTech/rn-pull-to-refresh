<div align="center">

# rn-pull-to-refresh

**面向 React Native 的跨平台原生下拉刷新组件 — 支持新架构（Fabric）**

[English](./README.md) | 中文

</div>

## 介绍

本仓库基于 [listenzz/react-native-troika](https://github.com/listenzz/react-native-troika/tree/master) 中的 [PullToRefresh](https://github.com/listenzz/react-native-troika/tree/master/packages/pull-to-refresh) 模块**二次开发与维护**。

我们保留了上游成熟的三端原生实现（Android SmartRefreshLayout、iOS MJRefresh、鸿蒙原生层）与 React 层自定义 Header/Footer 能力，并在此基础上补齐了 **React Native 新架构（Fabric）** 在 Android、iOS、鸿蒙上的支持，解决上游 0.x 线无法启用新架构的核心痛点。

> **上游项目：** [listenzz/react-native-troika](https://github.com/listenzz/react-native-troika/tree/master) · 原始 PullToRefresh 文档：[packages/pull-to-refresh](https://github.com/listenzz/react-native-troika/tree/master/packages/pull-to-refresh)

## 为何需要本仓库？（行业痛点）

下拉刷新是列表类页面的标配，但在 React Native 生态里选型往往意味着一系列难以回避的妥协：

| 库 | 平台 | 下拉 + 上拉 | 新架构 Fabric | 最近发布 |
| --- | --- | --- | --- | --- |
| [react-native-troika/pull-to-refresh](https://github.com/listenzz/react-native-troika)（上游 0.x） | Android · iOS · 鸿蒙 | ✅ 较完善（Android 基于 SmartRefresh） | ❌ 不支持 | 2025 |
| [react-native-MJRefresh](https://github.com/react-native-studio/react-native-MJRefresh) | 仅 iOS · 鸿蒙 | 能力有限 | ❌ | 2019 |
| [react-native-pull](https://github.com/greatbsky/react-native-pull) | 全平台（纯 RN） | 有缺陷 | ✅ | 2017 |
| [react-native-SmartRefreshLayout](https://github.com/react-native-oh-library/react-native-SmartRefreshLayout) | 仅 Android · 鸿蒙 | 部分能力 | ❌ | 2019 |
| 基于 Gesture / Reanimated 的方案 | 全平台 | 不一 | ✅ | 通常要求 **RN ≥ 0.74** |

### 我们在业务中遇到的具体问题

1. **最好用的一体化方案不支持新架构**  
   上游 [react-native-troika](https://github.com/listenzz/react-native-troika) 0.x 在 Android / iOS / 鸿蒙上体验统一，支持 React 自定义刷新头、上拉加载，但 [官方 0.x 仅支持旧架构](https://github.com/listenzz/react-native-troika/tree/master)。业务启用新架构后无法直接沿用。

2. **支持 Fabric 的替代方案升级成本极高**  
   基于手势/Reanimated 的下拉刷新往往要求 **React Native 0.74 及以上**，并连带升级 `react-native-gesture-handler`、`react-native-reanimated` 等依赖。大量存量项目停留在更低版本，短期内无法迁移。

3. **平台能力割裂**  
   不少库只覆盖 iOS（MJRefresh 系）或只覆盖 Android / 鸿蒙（SmartRefresh 系）。双端/三端各引一套库，集成与回归成本翻倍。

4. **社区库长期停更**  
   部分方案最近发布停留在 **2017–2019**，与现代 RN、Gradle、Xcode 工具链兼容性差，问题只能自行 fork 修。

5. **纯 JS 方案与原生滚动冲突**  
   纯 RN 实现接入快，但在嵌套滚动、`FlatList` 手势、与系统级刷新交互上容易出现体验问题和边界 bug。

### 本仓库的定位

- ✅ **延续 troika 的使用方式** — `PullToRefresh`、自定义 `PullToRefreshHeader` / `PullToRefreshFooter`、上拉加载
- ✅ **Android · iOS · 鸿蒙** 一套 API
- ✅ **旧架构 + 新架构（Fabric）** — 运行时检测，在启用 Fabric 时使用原生 Fabric 组件

## 功能特性

- 原生下拉刷新与上拉加载（Footer）
- 在 React 层完全自定义刷新头、加载尾
- 刷新状态、位移事件，便于做自定义动画
- Android：[SmartRefreshLayout](https://github.com/scwang90/SmartRefreshLayout)
- iOS：[MJRefresh](https://github.com/CoderMJLee/MJRefresh)
- 鸿蒙：C++ Fabric 原生实现
- 提供与 RN `RefreshControl` 对齐的 Android 辅助封装

## 版本兼容

| 版本 | RN 版本 | 架构 |
| --- | --- | --- |
| 0.x | >= 0.67 | 旧架构（Paper） |
| 1.x（开发中） | >= 0.76 | 新架构（Fabric） |

| RN 版本 | 说明 |
| --- | --- |
| 0.72+ | 旧架构使用基线 |
| 0.76+ | 启用 Fabric / 1.x 线建议版本 |

## 安装

```bash
yarn add rn-pull-to-refresh
# 或
npm install rn-pull-to-refresh
```

### iOS

```bash
cd ios && pod install
```

依赖 `MJRefresh`（见 `RNPullToRefresh.podspec`）。

### Android

通过 React Native autolinking 自动接入，底层使用 SmartRefreshLayout。

### 鸿蒙

按所在 monorepo 规范，将 `harmony/library` 模块接入 OpenHarmony / RNOH 工程。

## 快速上手

```tsx
import React, {useState, useCallback} from 'react';
import {FlatList, Text} from 'react-native';
import {PullToRefresh} from 'rn-pull-to-refresh';

export function ListScreen() {
  const [refreshing, setRefreshing] = useState(false);
  const [data, setData] = useState<string[]>([]);

  const onRefresh = useCallback(async () => {
    setRefreshing(true);
    await fetchData();
    setRefreshing(false);
  }, []);

  return (
    <PullToRefresh style={{flex: 1}} onRefresh={onRefresh} refreshing={refreshing}>
      <FlatList
        data={data}
        renderItem={({item}) => <Text>{item}</Text>}
        keyExtractor={(_, i) => String(i)}
      />
    </PullToRefresh>
  );
}
```

### 自定义 Header

```tsx
import {PullToRefresh, PullToRefreshHeader} from 'rn-pull-to-refresh';

function MyHeader(props) {
  return (
    <PullToRefreshHeader {...props}>
      {/* 自定义 UI */}
    </PullToRefreshHeader>
  );
}

<PullToRefresh header={<MyHeader onRefresh={onRefresh} refreshing={refreshing} />} ... />
```

### 上拉加载

```tsx
<PullToRefresh
  onLoadMore={loadMore}
  loadingMore={loadingMore}
  noMoreData={noMoreData}
  ...
/>
```

### 全局默认 Header / Footer

```tsx
import {PullToRefresh} from 'rn-pull-to-refresh';

PullToRefresh.setDefaultHeader(MyHeader);
PullToRefresh.setDefaultFooter(MyFooter);
```

## API 概览

| 导出 | 说明 |
| --- | --- |
| `PullToRefresh` | 包裹可滚动子组件的容器 |
| `PullToRefreshHeader` | 原生 Header 插槽，用于自定义 UI |
| `PullToRefreshFooter` | 原生 Footer 插槽（上拉加载） |
| `RefreshControl` | 与 RN `RefreshControl` 属性对齐的 Android 辅助组件 |

类型定义见 `src/types.ts`（含 `PullToRefreshStateIdle` 等状态常量与事件类型）。

## 效果预览

<img src="./pull2refresh.gif" width="320" alt="下拉刷新演示" />

## 许可证

MIT — 见 [LICENSE](./LICENSE)。

代码衍生自 [react-native-troika](https://github.com/listenzz/react-native-troika)（MIT），再分发时请保留上游署名。
