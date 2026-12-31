#include "sdk_runtime.hpp"

namespace praxis::infrastructure::aws {

SdkRuntime::SdkRuntime() { Aws::InitAPI(options_); }

SdkRuntime::~SdkRuntime() { Aws::ShutdownAPI(options_); }

} // namespace praxis::infrastructure::aws
