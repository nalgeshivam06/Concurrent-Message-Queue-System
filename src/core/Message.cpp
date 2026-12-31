
#include "core/Message.h"

Message::Message(int id, const std::string& payload)
    : id(id),
      payload(payload),
      retryCount(0),
      status(MessageStatus::PENDING) {
}

int Message::getId() const {
    return id;
}

std::string Message::getPayload() const {
    return payload;
}

int Message::getRetryCount() const {
    return retryCount;
}

MessageStatus Message::getStatus() const {
    return status;
}

void Message::incrementRetry() {
    ++retryCount;
}

void Message::setStatus(MessageStatus newStatus) {
    status = newStatus;
}
