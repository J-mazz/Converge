#pragma once

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef void (^ConvergeStateBlock)(NSString* jsonState);

/// Phase 5 iOS bridge wrapper over converge-core's C ABI.
///
/// Threading: callbacks may originate on background threads; this wrapper hops
/// to the main queue before invoking the Swift/UI closure.
@interface ConvergeBridge : NSObject

- (instancetype)init NS_DESIGNATED_INITIALIZER;

/// Initialize the underlying native controller.
- (void)initializeWithStoragePath:(NSString*)storagePath;

/// Subscribe to state snapshots.
- (void)observeState:(ConvergeStateBlock)onState;

/// Dispatch an action JSON object.
- (void)dispatchActionJson:(NSString*)actionJson;

/// Convenience helper.
- (void)dispatchUserQuery:(NSString*)text;

/// Last state snapshot JSON.
- (NSString*)lastStateJson;

@end

NS_ASSUME_NONNULL_END
