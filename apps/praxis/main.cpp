#include "praxis/infrastructure/aws/sqs_message_queue.hpp"
#include "praxis/worker.hpp"

#include <aws/core/Aws.h>

#include <cstdlib>
#include <stdexcept>

int main() {
  Aws::SDKOptions options;
  Aws::InitAPI(options);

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

  Aws::ShutdownAPI(options);
  return exit_code;
}
