#include "sqs_message_queue.hpp"

#include <aws/sqs/model/DeleteMessageRequest.h>
#include <aws/sqs/model/ReceiveMessageRequest.h>

#include <stdexcept>
#include <utility>

namespace praxis::infrastructure::aws {

SqsMessageQueue::SqsMessageQueue(std::string queue_url)
    : queue_url_(std::move(queue_url)), client_([] {
        Aws::Client::ClientConfiguration config;
        config.region = "us-east-1";
        config.requestTimeoutMs = 30'000;
        return Aws::SQS::SQSClient(config);
      }()) {}

std::optional<messaging::Message> SqsMessageQueue::receive() {
  Aws::SQS::Model::ReceiveMessageRequest request;
  request.SetQueueUrl(queue_url_);
  request.SetMaxNumberOfMessages(1);
  request.SetWaitTimeSeconds(20);
  request.SetVisibilityTimeout(300);

  auto outcome = client_.ReceiveMessage(request);

  if (!outcome.IsSuccess()) {
    throw std::runtime_error(outcome.GetError().GetMessage());
  }

  const auto &messages = outcome.GetResult().GetMessages();

  if (messages.empty()) {
    return std::nullopt;
  }

  const auto &message = messages.front();

  return messaging::Message{.id = message.GetMessageId(),
                            .body = message.GetBody(),
                            .receipt_handle = message.GetReceiptHandle()};
}

void SqsMessageQueue::acknowledge(const messaging::Message &message) {
  if (!message.receipt_handle) {
    throw std::invalid_argument("SQS message has no receipt handle");
  }

  Aws::SQS::Model::DeleteMessageRequest request;
  request.SetQueueUrl(queue_url_);
  request.SetReceiptHandle(*message.receipt_handle);

  auto outcome = client_.DeleteMessage(request);

  if (!outcome.IsSuccess()) {
    throw std::runtime_error(outcome.GetError().GetMessage());
  }
}

} // namespace praxis::infrastructure::aws
