#include <consumer/consumer.hpp>
#include <parser/parser.hpp>
#include <models/chunk_result.hpp>

#include <iostream>
#include <optional>
#include <string>
#include <utility>

using namespace std;

Consumer::Consumer(
    int id,
    blockingQueue<Chunk>& q,
    blockingQueue<ChunkResult>& result_q,
    mutex& mut
)
    : id(id), q(q), result_q(result_q), mut(mut) {
}

void Consumer::run() {
    while (true) {
        optional<Chunk> chunk = q.pop();

        if (!chunk.has_value()) {
            break;
        }

        ChunkResult result = processChunk(chunk.value());

        {
            lock_guard<mutex> lock(mut);
            cout << "Consumer " << id
                 << " processed Chunk #" << result.chunk_id
                 << ": valid = " << result.valid_contacts
                 << ", invalid = " << result.invalid_contacts << endl;
        }

        if (!result_q.push(move(result))) {
            break;
        }
    }

    lock_guard<mutex> lock(mut);
    cout << "Consumer " << id << " finished his task" << endl;
}


string getFirstLetter(string& surname) {
    if (surname.empty()) {
        return "";
    }

    unsigned char first = static_cast<unsigned char>(surname[0]);
    size_t length;

    if ((first & 0x80) == 0) {
        length = 1;
    }
    else if ((first & 0xE0) == 0xC0) {
        length = 2;
    }
    else if ((first & 0xF0) == 0xE0) {
        length = 3;
    }
    else if ((first & 0xF8) == 0xF0) {
        length = 4;
    }
    else {
        return "";
    }

    if (surname.size() < length) {
        return "";
    }

    return surname.substr(0, length);
}

ChunkResult Consumer::processChunk(Chunk& chunk) {
    ChunkResult result;
    result.chunk_id = chunk.id;

    for (string& record : chunk.data) {
        optional<Contact> contact = parseContact(record);

        if (!contact.has_value()) {
            result.invalid_contacts++;
            continue;
        }

        result.valid_contacts++;

        Contact parsed_contact = move(contact.value());
        result.second_name_index[getFirstLetter(parsed_contact.second_name)].push_back(parsed_contact);
    }

    return result;
}