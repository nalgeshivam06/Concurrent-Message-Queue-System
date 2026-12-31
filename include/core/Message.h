
#pragma once

#include <string>

enum class MessageStatus {
    PENDING,
    PROCESSING,
    ACKNOWLEDGED,
    FAILED
};

class Message {
private:
    int id;
    std::string payload;
    int retryCount;
    MessageStatus status;

public:
    Message(int id, const std::string& payload);

    int getId() const;
    std::string getPayload() const;
    int getRetryCount() const;
    MessageStatus getStatus() const;

    void incrementRetry();
    void setStatus(MessageStatus newStatus);
};
