#include <consumer/consumer.hpp>

#include <iostream>

using namespace std;

Consumer::Consumer(int id, blockingQueue<Chunk>& q, std::mutex& mut) : id(id), q(q), mut(mut) {}

void Consumer::run() {
    while (true) {
        optional<Chunk> chunk = q.pop();

        if (!chunk.has_value()) break;

        processChunk(*chunk);
    }

    lock_guard<mutex> lock(mut);

    cout << "Consumer " << id << " finished his task" << endl;
}

void Consumer::processChunk(Chunk& chunk) {
    lock_guard<mutex> lock(mut);

    cout << "Consumer " << id << " received chunk " << chunk.id << " с " << chunk.data.size() << " записями" << endl; 
}