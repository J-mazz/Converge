#import "ConvergeBridge.h"

#include "converge/bridge/c_api.h"

#import <dispatch/dispatch.h>

namespace {

static NSString* escapeJsonNSString(NSString* s) {
  if (!s) return @"";
  NSMutableString* out = [NSMutableString stringWithCapacity:s.length + 8];
  for (NSUInteger i = 0; i < s.length; ++i) {
    unichar c = [s characterAtIndex:i];
    switch (c) {
      case '\\': [out appendString:@"\\\\"]; break;
      case '"': [out appendString:@"\\\"" ]; break;
      case '\n': [out appendString:@"\\n"]; break;
      case '\r': [out appendString:@"\\r"]; break;
      case '\t': [out appendString:@"\\t"]; break;
      default: [out appendFormat:@"%C", c]; break;
    }
  }
  return out;
}

static void StateCallbackThunk(const char* json_state, void* user_data) {
  ConvergeBridge* bridge = (__bridge ConvergeBridge*)user_data;
  if (!bridge) return;

  NSString* s = json_state ? [NSString stringWithUTF8String:json_state] : @"{}";

  // Hop to main thread before touching any UI/Swift published state.
  dispatch_async(dispatch_get_main_queue(), ^{
    [bridge _deliverState:s];
  });
}

} // namespace

@implementation ConvergeBridge {
  ConvergeAppController* _controller;
  ConvergeStateBlock _onState;
  BOOL _initialized;
}

- (instancetype)init {
  self = [super init];
  if (self) {
    _controller = converge_app_controller_create();
    _initialized = NO;
  }
  return self;
}

- (void)dealloc {
  if (_controller) {
    converge_app_controller_destroy(_controller);
    _controller = nullptr;
  }
}

- (void)initializeWithStoragePath:(NSString*)storagePath {
  if (!_controller) return;
  const char* p = storagePath ? [storagePath UTF8String] : "";
  converge_app_controller_initialize(_controller, p);
  _initialized = YES;
}

- (void)observeState:(ConvergeStateBlock)onState {
  _onState = [onState copy];
  if (!_controller) return;

  // Register C callback.
  converge_app_controller_observe_state(_controller, &StateCallbackThunk, (__bridge void*)self);

  // Immediately deliver current snapshot.
  if (_onState) {
    _onState([self lastStateJson]);
  }
}

- (void)dispatchActionJson:(NSString*)actionJson {
  if (!_controller) return;
  if (!_initialized) {
    // Best-effort: still allow dispatch. AppController will warn & continue.
  }
  const char* a = actionJson ? [actionJson UTF8String] : "{}";
  converge_app_controller_dispatch_action(_controller, a);
}

- (void)dispatchUserQuery:(NSString*)text {
  NSString* escaped = escapeJsonNSString(text ?: @"");
  NSString* json = [NSString stringWithFormat:@"{\"type\":\"USER_QUERY\",\"payload\":\"%@\"}", escaped];
  [self dispatchActionJson:json];
}

- (NSString*)lastStateJson {
  if (!_controller) return @"{}";
  const char* s = converge_app_controller_last_state_json(_controller);
  return s ? [NSString stringWithUTF8String:s] : @"{}";
}

// Internal: called on main thread.
- (void)_deliverState:(NSString*)jsonState {
  if (_onState) {
    _onState(jsonState ?: @"{}");
  }
}

@end
