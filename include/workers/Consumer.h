
#pragma once

#include "queue/ThreadSafeQueue.h"
#include "core/Message.h"
#include "reliability/RetryPolicy.h"
#include "reliability/DeadLetterQueue.h"
#include "persistence/FileMessageStore.h"

#include <iostream>
#include <thread>
#include <string>
#include <utility>

class Consumer {
private:
    ThreadSafeQueue<Message>& queue;
    DeadLetterQueue& dlq;
    FileMessageStore& store;
    RetryPolicy retryPolicy;
    std::thread worker;
    std::string name;

    bool processMessage(const Message& message) {
        if (message.getPayload() == "FAIL") {
            return false;
        }

        if (message.getPayload() == "RETRY" &&
            message.getRetryCount() < 2) {
            return false;
        }

        return true;
    }

    void run() {
        while (true) {
            auto message = queue.waitAndPop();

            if (!message) {
                break;
            }

            message->setStatus(MessageStatus::PROCESSING);

            std::cout << "[" << name << "] Processing message "
                      << message->getId() << '\n';

            if (processMessage(*message)) {
                store.acknowledge(message->getId());

                message->setStatus(MessageStatus::ACKNOWLEDGED);

                std::cout << "[" << name << "] ACK: Message "
                          << message->getId() << '\n';
            } else {
                message->incrementRetry();

                std::cout << "[" << name
                          << "] Processing failed. Retry "
                          << message->getRetryCount() << '\n';

                if (retryPolicy.shouldRetry(
                        message->getRetryCount())) {

                    store.updatePending(*message);
                    queue.requeue(std::move(*message));

                } else {
                   message->setStatus(MessageStatus::FAILED);

                    int failedId = message->getId();

                    dlq.add(std::move(*message));
                    store.acknowledge(failedId);
                }
            }
        }
    }

public:
    Consumer(ThreadSafeQueue<Message>& queue,
             DeadLetterQueue& dlq,
             FileMessageStore& store,
             const std::string& name)
        : queue(queue),
          dlq(dlq),
          store(store),
          name(name) {
    }

    void start() {
        worker = std::thread(&Consumer::run, this);
    }

    void join() {
        if (worker.joinable()) {
            worker.join();
        }
    }
};
