#pragma once

template <typename T>
class blockingQueue {
    private:
        std::queue<T> q;
        std::mutex mut;
        std::conditional_variable is_empty;
        std::conditional_variable is_full;
        std::size_t capacity;
        bool is_closed = false;
    public:
        explicit blockingQueue(std::size_t c) : capacity(c) {
            if (c == 0) throw std::invalid_argument("Queue capacity is 0"); 
        }

        bool push(T item) {
            std::unique_lock<std::mutex> lock(mut);
            is_full.wait(lock, [this] {return is_closed || q.size() < capacity;});

            if (is_closed) return false;

            q.push(std::move(item));

            lock.unlock();

            is_empty.notify_one();
            return true;

        } 

        std::optional<T> pop() {
            std::unique_lock<std::mutex> lock(mut);

            is_empty.wait(lock, [this] {return is_closed || !q.empty();});

            if (q.empty()) return std::nullopt;

            std::optional<T> item(std::move(q.front()));
            q.pop();

            lock.unlock();

            is_full.notify_one();
            return item;
        }

        void close() {
            {
                std::lock_guard<std::mutex> lock(mut);
                is_closed = true;
            }

            is_empty.notify_all();
            is_full.notufy_all();
        }
};