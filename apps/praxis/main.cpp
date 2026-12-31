#include "sqs_message_queue.hpp"
#include "sdk_runtime.hpp"
#include "praxis/worker/worker.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>

int main() {
  praxis::infrastructure::aws::SdkRuntime sdk_runtime;

  int exit_code = 0;

  {
    try {
      const char *queue_url = std::getenv("PRAXIS_QUEUE_URL");

      if (!queue_url) {
        throw std::runtime_error("Missing PRAXIS_QUEUE_URL");
      }

      praxis::infrastructure::aws::SqsMessageQueue queue{queue_url};

      praxis::Worker worker{queue};
      worker.run();

    } catch (const std::exception &e) {
      std::cerr << e.what() << '\n';
      exit_code = 1;
    }
  }

  return exit_code;
}
