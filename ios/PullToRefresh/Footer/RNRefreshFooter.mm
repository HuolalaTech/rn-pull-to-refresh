#import "RNRefreshFooter.h"

#import <React/RCTConversions.h>
#import <React/RCTConvert.h>
#import <react/renderer/components/RNPullToRefreshSpec/ComponentDescriptors.h>
#import <react/renderer/components/RNPullToRefreshSpec/EventEmitters.h>
#import <react/renderer/components/RNPullToRefreshSpec/Props.h>
#import <react/renderer/components/RNPullToRefreshSpec/RCTComponentViewHelpers.h>

#import "RCTFabricComponentsPlugins.h"

using namespace facebook::react;

@interface RNRefreshFooter () <RCTFabricRefreshFooterViewProtocol>

@end

@implementation RNRefreshFooter

- (instancetype)initWithFrame:(CGRect)frame {
    if (self = [super initWithFrame:frame]) {
        static const auto defaultProps = std::make_shared<const FabricRefreshFooterProps>();
        _props = defaultProps;
    }
    return self;
}

#pragma mark - RCTFabricRefreshFooterViewProtocol

- (void)setNativeRefreshing:(BOOL)refreshing {
    
}

#pragma mark - RCTComponentViewProtocol

+ (ComponentDescriptorProvider)componentDescriptorProvider {
    return concreteComponentDescriptorProvider<FabricRefreshFooterComponentDescriptor>();
}

Class<RCTComponentViewProtocol> FabricRefreshFooterCls(void) {
    return [RNRefreshFooter class];
}

@end
