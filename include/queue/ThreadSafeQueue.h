
#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>
#include <utility>
#include <cstddef>

template <typename T>
class ThreadSafeQueue {
private:
    std::queue<T> queue;
    mutable std::mutex mutex;
    std::condition_variable condition;
    bool closed = false;

public:
    bool push(T item) {
        {
            std::lock_guard<std::mutex> lock(mutex);

            if (closed) {
                return false;
            }

            queue.push(std::move(item));
        }

        condition.notify_one();
        return true;
    }

    void requeue(T item) {
        {
            std::lock_guard<std::mutex> lock(mutex);
            queue.push(std::move(item));
        }

        condition.notify_one();
    }

    std::optional<T> waitAndPop() {
        std::unique_lock<std::mutex> lock(mutex);

        condition.wait(lock, [this]() {
            return closed || !queue.empty();
        });

        if (queue.empty()) {
            return std::nullopt;
        }

        T item = std::move(queue.front());
        queue.pop();

        return item;
    }

    void close() {
        {
            std::lock_guard<std::mutex> lock(mutex);
            closed = true;
        }

        condition.notify_all();
    }

    std::size_t size() const {
        std::lock_guard<std::mutex> lock(mutex);
        return queue.size();
    }
};
