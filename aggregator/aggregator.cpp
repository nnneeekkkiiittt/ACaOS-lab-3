#include <aggregator/aggregator.hpp>

#include <optional>
#include <utility>

using namespace std;

Aggregator::Aggregator(blockingQueue<ChunkResult>& result_q) : result_q(result_q) {}

void Aggregator::run() {
    while (true) {
        optional<ChunkResult> result = result_q.pop();

        if (!result.has_value()) {
            break;
        }

        valid_contacts += result->valid_contacts;
        invalid_contacts += result->invalid_contacts;

        mergeResult(result.value());
    }
}

void Aggregator::mergeResult(ChunkResult& result) {
    for (auto& entry : result.second_name_index) {
        vector<Contact>& contacts = second_name_index[entry.first];

        for (Contact& contact : entry.second) {
            contacts.push_back(move(contact));
        }
    }

    for (auto& entry : result.phone_index) {
        vector<Contact>& contacts = phone_index[entry.first];

        for (Contact& contact : entry.second) {
            contacts.push_back(move(contact));
        }
    }
}

int Aggregator::getValidContacts() const {
    return valid_contacts;
}

int Aggregator::getInvalidContacts() const {
    return invalid_contacts;
}

int Aggregator::getUniqueSecondNames() const {
    return second_name_index.size();
}

int Aggregator::getUniquePhones() const {
    return phone_index.size();
}

const unordered_map<string, vector<Contact>>& Aggregator::getSecondNameIndex() const {
    return second_name_index;
}

const unordered_map<string, vector<Contact>>& Aggregator::getPhoneIndex() const {
    return phone_index;
}