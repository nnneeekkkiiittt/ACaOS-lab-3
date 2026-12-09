#include <blocking_queue/blocking_queue.hpp>
#include <stdexcept>

template <typename T>
blockingQueue<T>::blockingQueue(std::size_t c) : capacity(c) {
    if (c == 0) {
        throw std::invalid_argument("Queue capacity is 0");
    }
}

template <typename T>
bool blockingQueue<T>::push(T item) {
    std::unique_lock<std::mutex> lock(mut);

    is_full.wait(lock, [this] {
        return is_closed || q.size() < capacity;
    });

    if (is_closed) {
        return false;
    }

    q.push(std::move(item));

    lock.unlock();
    is_empty.notify_one();

    return true;
}

template <typename T>
std::optional<T> blockingQueue<T>::pop() {
    std::unique_lock<std::mutex> lock(mut);

    is_empty.wait(lock, [this] {
        return is_closed || !q.empty();
    });

    if (q.empty()) {
        return std::nullopt;
    }

    std::optional<T> item(std::move(q.front()));
    q.pop();

    lock.unlock();
    is_full.notify_one();

    return item;
}

template <typename T>
void blockingQueue<T>::close() {
    {
        std::lock_guard<std::mutex> lock(mut);
        is_closed = true;
    }

    is_empty.notify_all();
    is_full.notify_all();
}
