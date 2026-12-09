#pragma once

#include <mutex>
#include <queue>
#include <optional>
#include <condition_variable>

template <typename T>
class blockingQueue {
private:
    std::queue<T> q;
    std::mutex mut;
    std::condition_variable is_empty;
    std::condition_variable is_full;
    std::size_t capacity;
    bool is_closed = false;

public:
    explicit blockingQueue(std::size_t c);

    bool push(T item);
    std::optional<T> pop();
    void close();
};

#include <blocking_queue/blocking_queue.tpp>