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
        result.second_name_index[parsed_contact.second_name].push_back(move(parsed_contact));
        result.phone_index[parsed_contact.phone_number].push_back(move(parsed_contact));
    }

    return result;
}