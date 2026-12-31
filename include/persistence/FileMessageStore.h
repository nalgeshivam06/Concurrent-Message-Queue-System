
#pragma once

#include "core/Message.h"

#include <string>
#include <vector>
#include <mutex>

class FileMessageStore {
private:
    std::string filePath;
    mutable std::mutex mutex;

    void writeAll(const std::vector<Message>& messages);

public:
    explicit FileMessageStore(const std::string& filePath);

    void savePending(const Message& message);
    void updatePending(const Message& message);
    void acknowledge(int messageId);

    std::vector<Message> loadPending();
};
