//
//  RNPullToRefresh.m
//  RNPullToRefresh
//
//  Created by junpu on 2025/12/4.
//

#import "RNPullToRefresh.h"
#import "RNRefreshHeader.h"
#import "RCTMJRefreshHeader.h"
#import "RNRefreshFooter.h"
#import <React/RCTConversions.h>
#import <React/RCTConvert.h>
#import <React/RCTScrollViewComponentView.h>
#import <react/renderer/components/RNPullToRefreshSpec/ComponentDescriptors.h>
#import <react/renderer/components/RNPullToRefreshSpec/EventEmitters.h>
#import <react/renderer/components/RNPullToRefreshSpec/Props.h>
#import <react/renderer/components/RNPullToRefreshSpec/RCTComponentViewHelpers.h>
#import "RCTFabricComponentsPlugins.h"

using namespace facebook::react;

@interface RNPullToRefresh () <RCTFabricPullToRefreshViewProtocol>

@property (nonatomic, weak) RNRefreshHeader *header;
@property (nonatomic, weak) RNRefreshFooter *footer;
@property (nonatomic, weak) RCTScrollViewComponentView *scrollViewComponentView;

@end

@implementation RNPullToRefresh

#pragma mark - Life Cycle

- (instancetype)initWithFrame:(CGRect)frame {
    if (self = [super initWithFrame:frame]) {
        static const auto defaultProps = std::make_shared<const FabricPullToRefreshProps>();
        _props = defaultProps;
    }
    return self;
}

#pragma mark - RCTComponentViewProtocol

+ (ComponentDescriptorProvider)componentDescriptorProvider {
    return concreteComponentDescriptorProvider<FabricPullToRefreshComponentDescriptor>();
}

Class<RCTComponentViewProtocol> FabricPullToRefreshCls(void) {
    return [RNPullToRefresh class];
}

- (void)mountChildComponentView:(UIView<RCTComponentViewProtocol> *)childComponentView index:(NSInteger)index {
    if ([childComponentView isKindOfClass:[RNRefreshHeader class]]) {
        self.header = (RNRefreshHeader *)childComponentView;
        [self attach];
    } else {
        [super mountChildComponentView:childComponentView index:index];
    }
}

- (void)unmountChildComponentView:(UIView<RCTComponentViewProtocol> *)childComponentView index:(NSInteger)index {
    if ([childComponentView isKindOfClass:[RNRefreshHeader class]]) {
        if (self.header) {
            self.header.scrollViewComponentView = nil;
            self.header = nil;
        }
    }
    if (!self.header && !self.footer) {
        self.scrollViewComponentView = nil;
    }
    [childComponentView removeFromSuperview];
}

- (void)updateLayoutMetrics:(LayoutMetrics const &)layoutMetrics oldLayoutMetrics:(LayoutMetrics const &)oldLayoutMetrics {
    [super updateLayoutMetrics:layoutMetrics oldLayoutMetrics:oldLayoutMetrics];
    
    [self setNeedsLayout];
}

#pragma mark - Set Up UI

- (void)didMoveToWindow {
    if (self.window) {
        [self attach];
    }
}

- (void)attach {
    if (!self.scrollViewComponentView) {
        self.scrollViewComponentView = [self findScrollViewComponentView:self];
    }

    if (!self.scrollViewComponentView) {
        return;
    }

    self.scrollViewComponentView.scrollView.bounces = YES;

    if (self.header) {
        self.header.scrollViewComponentView = self.scrollViewComponentView;
    }
}

- (void)detach {
    if (!self.scrollViewComponentView) {
        return;
    }
    
    if (self.header) {
        self.header.scrollViewComponentView = nil;
        self.header = nil;
    }

    [self setNeedsLayout];
}

- (void)layoutSubviews {
    [super layoutSubviews];

    CGRect contentFrame = RCTCGRectFromRect(_layoutMetrics.getContentFrame());
    CGRect frame = CGRectMake(0, 0, contentFrame.size.width, contentFrame.size.height);
    for (UIView *child in self.subviews) {
        child.frame = frame;
    }
    self.scrollViewComponentView.frame = frame;
}

#pragma mark - Private Method

- (RCTScrollViewComponentView *)findScrollViewComponentView:(UIView *)superview {
    for (UIView *subview in superview.subviews) {
        if ([subview isKindOfClass:[RCTScrollViewComponentView class]]) {
            return (RCTScrollViewComponentView *)subview;
        }
    }
    for (UIView *subview in superview.subviews) {
        RCTScrollViewComponentView *target = [self findScrollViewComponentView:subview];
        if (target != nil) {
            return target;
        }
    }
    return nil;
}

@end
