#pragma once

#include "praxis/messaging/message.hpp"

#include <optional>

namespace praxis::messaging {

class MessageQueue {
public:
  virtual ~MessageQueue() = default;

  virtual std::optional<Message> receive() = 0;
  virtual void acknowledge(const Message &message) = 0;
};

} // namespace praxis::messaging
