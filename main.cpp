#include <blocking_queue/blocking_queue.hpp>
#include <models/chunk.hpp>
#include <producer/producer.hpp>
#include <consumer/consumer.hpp>

#include <charconv>
#include <cstddef>
#include <exception>
#include <iostream>
#include <mutex>
#include <stdexcept>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

using namespace std;

size_t parseSize(const char* arg, const string& name) {
    string input(arg);
    size_t value = 0;

    auto [ptr, error] = from_chars( // из чаров читаем size
        input.data(),
        input.data() + input.size(),
        value
    );

    if (error != errc{} || ptr != input.data() + input.size() || value == 0) { // errc - ошибка каста
        throw invalid_argument(name + " must be a positive integer");
    }

    return value;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        cerr << "Usage: " << argv[0]
             << " <input_file> <queue_capacity> <consumer_count>\n";
        return 1;
    }

    try {
        string input_path = argv[1];

        size_t queue_capacity =
            parseSize(argv[2], "Queue capacity");

        size_t consumer_count =
            parseSize(argv[3], "Consumer count");

        const size_t chunk_size = 100;

        blockingQueue<Chunk> task_queue(queue_capacity);

        mutex mut;

        Producer producer(input_path, task_queue, chunk_size);

        vector<thread> consumers_thread;
        vector<Consumer> consumers;
        consumers.reserve(consumer_count);
        consumers_thread.reserve(consumer_count);

        for (size_t i = 0; i < consumer_count; ++i) {
            Consumer consumer(static_cast<int>(i + 1), task_queue, mut);
            consumers.push_back(consumer);
            };

        for (Consumer& consumer : consumers) {
            consumers_thread.push_back(thread(&Consumer::run, &consumer));
        }
        bool producer_success = false;

        thread producer_thread([&] {
            producer_success = producer.run();
        });

        producer_thread.join();

        for (auto& consumer_thread : consumers_thread) {
            consumer_thread.join();
        }

        int total_valid = 0;
        int total_invalid = 0;

        for (Consumer& consumer : consumers) {
            total_valid += consumer.getValidContacts();
            total_invalid += consumer.getInvalidContacts();
        }

        cout << "\nProcessing completed successfully" << endl;
        cout << "Valid contacts: " << total_valid << endl;
        cout << "Invalid contacts: " << total_invalid << endl;

        if (!producer_success) {
            return 1;
        }

        cout << "Processing completed successfully\n";
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
