//
//  RCTMJRefreshHeader.m
//  RNPullToRefresh
//
//  Created by junpu on 2025/12/5.
//

#import "RCTMJRefreshHeader.h"

@interface RCTMJRefreshHeader ()

@property (nonatomic, assign, getter=isStateChanged) BOOL stateChanged;

@end

@implementation RCTMJRefreshHeader

- (void)setState:(MJRefreshState)state {
    [super setState:state];

    if (!self.isStateChanged) {
        self.stateChanged = YES;
        return;
    }
    
    if ([self.delegate respondsToSelector:@selector(rctMJRefreshHeader:didChangeState:)]) {
        [self.delegate rctMJRefreshHeader:self didChangeState:state];
    }
}

- (void)scrollViewContentOffsetDidChange:(NSDictionary *)change {
    [super scrollViewContentOffsetDidChange:change];
    
    if ([self.delegate respondsToSelector:@selector(rctMJRefreshHeader:didChangeOffset:)]) {
        [self.delegate rctMJRefreshHeader:self didChangeOffset:self.scrollView.mj_offsetY];
    }
}

@end
