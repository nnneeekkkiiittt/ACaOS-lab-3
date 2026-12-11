#include <consumer/consumer.hpp>
#include <parser/parser.hpp>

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
    int chunk_valid_contacts = 0, chunk_invalid_contacts = 0;

    for (string& record : chunk.data) {
        optional<Contact> contact = parseContact(record);

        if (contact.has_value()) {
            valid_contacts++;
            chunk_valid_contacts++;
        }
        else {
            invalid_contacts++;
            chunk_invalid_contacts++;
        }
    }

    lock_guard<mutex> lock(mut);

    cout << "Consumer " << id << " processed Chunk #" << chunk.id << endl << "valid: " << chunk_valid_contacts
         << ", invalid: " << chunk_invalid_contacts << endl;
}

int Consumer::getValidContacts() {
    return valid_contacts;
}

int Consumer::getInvalidContacts() {
    return invalid_contacts;
}