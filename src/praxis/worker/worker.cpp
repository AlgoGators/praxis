#include "praxis/worker/worker.hpp"

#include <iostream>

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
      std::cout << message->body << '\n';

      queue_.acknowledge(*message);
    } catch (const std::exception &e) {
      std::cerr << "Processing failed: " << e.what() << '\n';
    }
  }
}

} // namespace praxis
