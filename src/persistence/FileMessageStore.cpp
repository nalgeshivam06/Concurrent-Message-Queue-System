
#include "persistence/FileMessageStore.h"

#include <fstream>
#include <iomanip>
#include <stdexcept>

FileMessageStore::FileMessageStore(const std::string& filePath)
    : filePath(filePath) {
}

std::vector<Message> FileMessageStore::loadPending() {
    std::lock_guard<std::mutex> lock(mutex);

    std::vector<Message> messages;
    std::ifstream file(filePath);

    if (!file.is_open()) {
        return messages;
    }

    int id;
    int retries;
    std::string payload;

    while (file >> id >> retries >> std::quoted(payload)) {
        Message message(id, payload);

        for (int i = 0; i < retries; ++i) {
            message.incrementRetry();
        }

        messages.push_back(message);
    }

    return messages;
}

void FileMessageStore::writeAll(
    const std::vector<Message>& messages) {

    std::ofstream file(filePath, std::ios::trunc);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open message store");
    }

    for (const auto& message : messages) {
        file << message.getId() << ' '
             << message.getRetryCount() << ' '
             << std::quoted(message.getPayload()) << '\n';
    }

    file.flush();

    if (!file.good()) {
        throw std::runtime_error("Failed to write message store");
    }
}

void FileMessageStore::savePending(const Message& message) {
    std::lock_guard<std::mutex> lock(mutex);

    std::vector<Message> messages;
    std::ifstream file(filePath);

    int id;
    int retries;
    std::string payload;

    while (file >> id >> retries >> std::quoted(payload)) {
        Message existing(id, payload);

        for (int i = 0; i < retries; ++i) {
            existing.incrementRetry();
        }

        messages.push_back(existing);
    }

    file.close();

    messages.push_back(message);
    writeAll(messages);
}

void FileMessageStore::updatePending(const Message& message) {
    std::lock_guard<std::mutex> lock(mutex);

    std::vector<Message> messages;
    std::ifstream file(filePath);

    int id;
    int retries;
    std::string payload;

    while (file >> id >> retries >> std::quoted(payload)) {
        Message existing(id, payload);

        for (int i = 0; i < retries; ++i) {
            existing.incrementRetry();
        }

        if (id == message.getId()) {
            existing = message;
        }

        messages.push_back(existing);
    }

    file.close();
    writeAll(messages);
}

void FileMessageStore::acknowledge(int messageId) {
    std::lock_guard<std::mutex> lock(mutex);

    std::vector<Message> messages;
    std::ifstream file(filePath);

    int id;
    int retries;
    std::string payload;

    while (file >> id >> retries >> std::quoted(payload)) {
        if (id == messageId) {
            continue;
        }

        Message existing(id, payload);

        for (int i = 0; i < retries; ++i) {
            existing.incrementRetry();
        }

        messages.push_back(existing);
    }

    file.close();
    writeAll(messages);
}
