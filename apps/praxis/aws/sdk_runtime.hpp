#pragma once

#include <aws/core/Aws.h>

namespace praxis::infrastructure::aws {

class SdkRuntime final {
public:
  SdkRuntime();
  ~SdkRuntime();

  SdkRuntime(const SdkRuntime &) = delete;
  SdkRuntime &operator=(const SdkRuntime &) = delete;

private:
  Aws::SDKOptions options_;
};

} // namespace praxis::infrastructure::aws
