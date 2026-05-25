//
//  RNRefreshHeader.h
//  RNPullToRefresh
//
//  Created by junpu on 2025/12/4.
//

#import <UIKit/UIKit.h>
#import <React/RCTViewComponentView.h>

@class RCTScrollViewComponentView;

NS_ASSUME_NONNULL_BEGIN

@interface RNRefreshHeader : RCTViewComponentView

@property (nonatomic, weak) RCTScrollViewComponentView *scrollViewComponentView;

@end

NS_ASSUME_NONNULL_END
