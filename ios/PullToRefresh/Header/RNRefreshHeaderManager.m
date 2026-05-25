//
//  RNRefreshHeaderManager.m
//  RNPullToRefresh
//
//  Created by junpu on 2025/12/4.
//

#import "RNRefreshHeaderManager.h"

@implementation RNRefreshHeaderManager

RCT_EXPORT_MODULE(FabricRefreshHeader)

RCT_EXPORT_VIEW_PROPERTY(onRefresh, RCTDirectEventBlock)
RCT_EXPORT_VIEW_PROPERTY(onStateChanged, RCTDirectEventBlock)
RCT_EXPORT_VIEW_PROPERTY(onOffsetChanged, RCTDirectEventBlock)
RCT_EXPORT_VIEW_PROPERTY(refreshing, BOOL)

@end
