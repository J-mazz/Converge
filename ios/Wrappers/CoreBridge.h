#pragma once

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface CoreBridge : NSObject

- (NSString*)handleQuery:(NSString*)query;

@end

NS_ASSUME_NONNULL_END
