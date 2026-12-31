
#pragma once

#include "core/Message.h"

#include <vector>
#include <mutex>
#include <iostream>

class DeadLetterQueue
{
private:
    std::vector<Message> messages;
    mutable std::mutex mutex;

public:
    void add(Message message)
    {
        std::lock_guard<std::mutex> lock(mutex);

        messages.push_back(std::move(message));

        std::cout << "[DLQ] Message moved to dead-letter queue\n";
    }

    std::size_t size() const
    {
        std::lock_guard<std::mutex> lock(mutex);
        return messages.size();
    }

    void display()
    {
        std::lock_guard<std::mutex> lock(mutex);

        std::cout << "\n===== Dead Letter Queue =====\n";

        for (const auto &message : messages)
        {
            std::cout << "Message ID: " << message.getId()
                      << " | Payload: " << message.getPayload()
                      << " | Retries: " << message.getRetryCount()
                      << '\n';
        }

        std::cout << "Total failed messages: "
                  << messages.size() << '\n';
    }
};
