//
//  RCTMJRefreshHeader.h
//  RNPullToRefresh
//
//  Created by junpu on 2025/12/5.
//

#import <MJRefresh/MJRefresh.h>

@class RCTMJRefreshHeader;

NS_ASSUME_NONNULL_BEGIN

@protocol RCTMJRefreshHeaderDelegate <NSObject>

- (void)rctMJRefreshHeader:(RCTMJRefreshHeader *)refreshHeader didChangeState:(MJRefreshState)state;

- (void)rctMJRefreshHeader:(RCTMJRefreshHeader *)refreshHeader didChangeOffset:(CGFloat)offset;

@end

@interface RCTMJRefreshHeader : MJRefreshHeader

@property (nonatomic, weak) id<RCTMJRefreshHeaderDelegate> delegate;

@end

NS_ASSUME_NONNULL_END
