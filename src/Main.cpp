
#include "core/Message.h"
#include "queue/ThreadSafeQueue.h"
#include "workers/Producer.h"
#include "workers/Consumer.h"
#include "reliability/DeadLetterQueue.h"
#include "persistence/FileMessageStore.h"

#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::cout << "===== Concurrent Message Queue System =====\n\n";

    ThreadSafeQueue<Message> messageQueue;
    DeadLetterQueue dlq;
    FileMessageStore store("data/messages.dat");

    // Recover unacknowledged messages.
    std::vector<Message> recovered = store.loadPending();

    int lastMessageId = 0;

    for (const auto& message : recovered) {
        messageQueue.push(message);
        lastMessageId = std::max(lastMessageId, message.getId());

        std::cout << "[Recovery] Restored message "
                  << message.getId() << '\n';
    }

    std::cout << "[Recovery] Total restored: "
              << recovered.size() << "\n\n";

    Producer producer(messageQueue, store, lastMessageId);

    Consumer consumer1(messageQueue, dlq, store, "Consumer-1");
    Consumer consumer2(messageQueue, dlq, store, "Consumer-2");

    consumer1.start();
    consumer2.start();

    producer.publish("Hello World");
    producer.publish("Order #101");
    producer.publish("RETRY");
    producer.publish("FAIL");
    producer.publish("Payment Successful");

    messageQueue.close();

    consumer1.join();
    consumer2.join();

    dlq.display();

    std::cout << "\nPending messages on disk: "
              << store.loadPending().size() << '\n';

    std::cout << "\n===== Processing completed =====\n";

    return 0;
}
