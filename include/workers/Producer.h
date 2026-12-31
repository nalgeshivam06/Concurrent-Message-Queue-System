
#pragma once

#include "queue/ThreadSafeQueue.h"
#include "core/Message.h"
#include "persistence/FileMessageStore.h"

#include <atomic>
#include <iostream>
#include <string>
#include <utility>

class Producer {
private:
    ThreadSafeQueue<Message>& queue;
    FileMessageStore& store;
    std::atomic<int> nextId;

public:
    Producer(ThreadSafeQueue<Message>& queue,
             FileMessageStore& store,
             int lastMessageId = 0)
        : queue(queue), store(store), nextId(lastMessageId) {
    }

    void publish(const std::string& payload) {
        int id = ++nextId;
        Message message(id, payload);

        store.savePending(message);

        if (queue.push(std::move(message))) {
            std::cout << "[Producer] Published message "
                      << id << '\n';
        } else {
            store.acknowledge(id);
            std::cout << "[Producer] Queue is closed\n";
        }
    }
};
