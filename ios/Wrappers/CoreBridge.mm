#import "CoreBridge.h"

#include "omnisync/core_api.h"

@implementation CoreBridge {
  omnisync::CoreApi _api;
}

- (NSString*)handleQuery:(NSString*)query {
  std::string q([query UTF8String] ? [query UTF8String] : "");
  std::string out = _api.handle_query(q);
  return [NSString stringWithUTF8String:out.c_str()];
}

@end
