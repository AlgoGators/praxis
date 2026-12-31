#pragma once

#include <optional>
#include <string>

namespace praxis::messaging {

struct Message {
  std::string id;
  std::string body;
  std::optional<std::string> receipt_handle;
};

} // namespace praxis::messaging
