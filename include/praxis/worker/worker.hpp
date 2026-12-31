#pragma once

#include "praxis/messaging/message_queue.hpp"

namespace praxis {

class Worker {
public:
  explicit Worker(messaging::MessageQueue &queue);

  void run();

private:
  messaging::MessageQueue &queue_;
};

} // namespace praxis
