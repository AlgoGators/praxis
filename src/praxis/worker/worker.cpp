#include "praxis/worker/worker.hpp"

#include <print>

namespace praxis {

Worker::Worker(messaging::MessageQueue &queue) : queue_(queue) {}

void Worker::run() {
  while (true) {
    auto message = queue_.receive();

    if (!message) {
      continue;
    }

    try {
      // TODO: Execute strategy.
      std::print("Message received: {}\n", message->body);

      queue_.acknowledge(*message);
    } catch (const std::exception &e) {
      std::print(stderr, "Processing failed: {}\n", e.what());
    }
  }
}

} // namespace praxis
