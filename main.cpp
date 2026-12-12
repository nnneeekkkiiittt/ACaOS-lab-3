#include <blocking_queue/blocking_queue.hpp>
#include <models/chunk.hpp>
#include <models/chunk_result.hpp>
#include <producer/producer.hpp>
#include <consumer/consumer.hpp>
#include <aggregator/aggregator.hpp>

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

    auto [ptr, error] = from_chars(
        input.data(),
        input.data() + input.size(),
        value
    );

    if (error != errc{} || ptr != input.data() + input.size() || value == 0) {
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

        size_t queue_capacity = parseSize(argv[2], "Queue capacity");
        size_t consumer_count = parseSize(argv[3], "Consumer count");

        const size_t chunk_size = 2;

        blockingQueue<Chunk> task_queue(queue_capacity);
        blockingQueue<ChunkResult> result_queue(queue_capacity);

        mutex mut;

        Producer producer(input_path, task_queue, chunk_size);
        Aggregator aggregator(result_queue);

        thread aggregator_thread(&Aggregator::run, &aggregator);

        vector<thread> consumers_thread;
        vector<Consumer> consumers;
        consumers.reserve(consumer_count);
        consumers_thread.reserve(consumer_count);

        for (size_t i = 0; i < consumer_count; ++i) {
            Consumer consumer(
                static_cast<int>(i + 1),
                task_queue,
                result_queue,
                mut
            );

            consumers.push_back(consumer);
        }

        for (Consumer& consumer : consumers) {
            consumers_thread.push_back(thread(&Consumer::run, &consumer));
        }

        bool producer_success = false;

        thread producer_thread([&] {
            producer_success = producer.run();
        });

        producer_thread.join();

        for (thread& consumer_thread : consumers_thread) {
            consumer_thread.join();
        }

        result_queue.close();
        aggregator_thread.join();

        if (!producer_success) {
            cerr << "Processing failed" << endl;
            return 1;
        }

        string index_file = "indexes.txt";

        if (!aggregator.saveIndexes(index_file)) {
            cerr << "Failed to save indexes to file: " << index_file << endl;
            return 1;
        }

        cout << "\nProcessing completed successfully" << endl;
        cout << "Valid contacts: " << aggregator.getValidContacts() << endl;
        cout << "Invalid contacts: " << aggregator.getInvalidContacts() << endl;
        cout << "Unique surnames: " << aggregator.getUniqueSecondNames() << endl;
        cout << "Unique phone numbers: " << aggregator.getUniquePhones() << endl;
        cout << "Indexes saved to: " << index_file << endl;
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
