#pragma once

#include "praxis/messaging/message_queue.hpp"

#include <aws/sqs/SQSClient.h>

#include <string>

namespace praxis::infrastructure::aws {

class SqsMessageQueue final : public messaging::MessageQueue {
public:
  explicit SqsMessageQueue(std::string queue_url);

  std::optional<messaging::Message> receive() override;
  void acknowledge(const messaging::Message &message) override;

private:
  std::string queue_url_;
  Aws::SQS::SQSClient client_;
};

} // namespace praxis::infrastructure::aws
