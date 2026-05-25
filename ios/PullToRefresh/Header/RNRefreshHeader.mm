//
//  RNRefreshHeader.m
//  RNPullToRefresh
//
//  Created by junpu on 2025/12/4.
//

#import "RNRefreshHeader.h"
#import "RCTMJRefreshHeader.h"
#import <React/RCTScrollViewComponentView.h>
#import <React/RCTConversions.h>
#import <React/RCTConvert.h>
#import <react/renderer/components/RNPullToRefreshSpec/ComponentDescriptors.h>
#import <react/renderer/components/RNPullToRefreshSpec/EventEmitters.h>
#import <react/renderer/components/RNPullToRefreshSpec/Props.h>
#import <react/renderer/components/RNPullToRefreshSpec/RCTComponentViewHelpers.h>
#import "RCTFabricComponentsPlugins.h"

using namespace facebook::react;

@interface RNRefreshHeader () <RCTFabricRefreshHeaderViewProtocol, RCTMJRefreshHeaderDelegate>

@property (nonatomic, assign) CGRect refreshHeaderFrame;
@property (nonatomic, assign) BOOL refreshing;

@end

@implementation RNRefreshHeader

#pragma mark - Life Cycle

- (instancetype)initWithFrame:(CGRect)frame {
    if (self = [super initWithFrame:frame]) {
        static const auto defaultProps = std::make_shared<const FabricRefreshHeaderProps>();
        _props = defaultProps;
    }
    return self;
}

#pragma mark - Public Method

- (void)onRefresh {
    if (!_eventEmitter) {
        return;
    }
    std::static_pointer_cast<FabricRefreshHeaderEventEmitter const>(_eventEmitter)->onRefresh({});
}

#pragma mark - RCTComponentViewProtocol

+ (ComponentDescriptorProvider)componentDescriptorProvider {
    return concreteComponentDescriptorProvider<FabricRefreshHeaderComponentDescriptor>();
}

Class<RCTComponentViewProtocol> FabricRefreshHeaderCls(void) {
    return [RNRefreshHeader class];
}

- (void)updateProps:(Props::Shared const &)props oldProps:(Props::Shared const &)oldProps {
    const auto &oldViewProps = *std::static_pointer_cast<FabricRefreshHeaderProps const>(oldProps == nullptr ? _props : oldProps);
    const auto &newViewProps = *std::static_pointer_cast<FabricRefreshHeaderProps const>(props);

    if (oldViewProps.refreshing != newViewProps.refreshing) {
        if (newViewProps.refreshing) {
            if (self.scrollViewComponentView.scrollView.mj_header.refreshing) {
                return;
            }
            [self.scrollViewComponentView.scrollView.mj_header beginRefreshing];
            self.refreshing = YES;
        } else {
            [self.scrollViewComponentView.scrollView.mj_header endRefreshing];
            self.refreshing = NO;
        }
    }

    [super updateProps:props oldProps:oldProps];
}

- (void)updateLayoutMetrics:(LayoutMetrics const &)layoutMetrics oldLayoutMetrics:(LayoutMetrics const &)oldLayoutMetrics {
    [super updateLayoutMetrics:layoutMetrics oldLayoutMetrics:oldLayoutMetrics];
 
    self.refreshHeaderFrame = RCTCGRectFromRect(_layoutMetrics.getContentFrame());
}

- (void)handleCommand:(const NSString *)commandName args:(const NSArray *)args {
    RCTFabricRefreshHeaderHandleCommand(self, commandName, args);
}

#pragma mark - RCTFabricRefreshHeaderViewProtocol

- (void)setNativeRefreshing:(BOOL)refreshing {
    if (refreshing) {
        [self.scrollViewComponentView.scrollView.mj_header beginRefreshing];
    } else {
        [self.scrollViewComponentView.scrollView.mj_header endRefreshing];
    }
}

#pragma mark - RCTMJRefreshHeaderDelegate

- (void)rctMJRefreshHeader:(RCTMJRefreshHeader *)refreshHeader didChangeState:(MJRefreshState)state {
    if (!_eventEmitter) {
        return;
    }

    switch (state) {
        case MJRefreshStateIdle:
            std::static_pointer_cast<FabricRefreshHeaderEventEmitter const>(_eventEmitter)->onStateChanged({0});
            break;
        case MJRefreshStatePulling:
            std::static_pointer_cast<FabricRefreshHeaderEventEmitter const>(_eventEmitter)->onStateChanged({1});
            break;
        case MJRefreshStateRefreshing:
            std::static_pointer_cast<FabricRefreshHeaderEventEmitter const>(_eventEmitter)->onStateChanged({2});
            break;
        default:
            break;
    }
}

- (void)rctMJRefreshHeader:(RCTMJRefreshHeader *)refreshHeader didChangeOffset:(CGFloat)offset {
    if (!_eventEmitter) {
        return;
    }
    std::static_pointer_cast<FabricRefreshHeaderEventEmitter const>(_eventEmitter)->onOffsetChanged({offset});
}

#pragma mark - Setter

- (void)setScrollViewComponentView:(RCTScrollViewComponentView *)scrollViewComponentView {
    if (scrollViewComponentView) {
        /*
        * 防止重复设置RCTMJRefreshHeader, 旧的RCTMJRefreshHeader状态还没处理完，新的RCTMJRefreshHeader加上去，会出现位置错误等问题
        */
        if (scrollViewComponentView == _scrollViewComponentView) {
            return;
        }

        RCTMJRefreshHeader *refreshHeader = [RCTMJRefreshHeader headerWithRefreshingBlock:^{
            [self onRefresh];
        }];
        refreshHeader.bounds = self.refreshHeaderFrame;
        refreshHeader.delegate = self;
        [refreshHeader addSubview:self];
        scrollViewComponentView.scrollView.mj_header = refreshHeader;
    } else {
        UIScrollView *scrollView = _scrollViewComponentView.scrollView;
        __weak RNRefreshHeader *weakSelf = self;
        if (scrollView.mj_header.isRefreshing) {
            [scrollView.mj_header endRefreshingWithCompletionBlock:^{
                scrollView.mj_header = nil;
                __strong RNRefreshHeader *strongSelf = weakSelf;
                [strongSelf removeFromSuperview];
            }];
        } else {
            scrollView.mj_header = nil;
            [self removeFromSuperview];
        }
    }

    _scrollViewComponentView = scrollViewComponentView;
}

@end
