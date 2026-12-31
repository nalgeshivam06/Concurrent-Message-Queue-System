
#pragma once

class RetryPolicy {
private:
    int maxRetries;

public:
    explicit RetryPolicy(int maxRetries = 3)
        : maxRetries(maxRetries) {}

    bool shouldRetry(int retryCount) const {
        return retryCount <= maxRetries;
    }
};
