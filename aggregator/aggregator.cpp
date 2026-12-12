#include <aggregator/aggregator.hpp>

#include <optional>
#include <utility>
#include <algorithm>
#include <fstream>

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

bool Aggregator::saveIndexes(string& file_path) const {
    ofstream output(file_path);

    if (!output.is_open()) return false;

    vector<string> second_names;

    for (const auto& entry : second_name_index) {
        second_names.push_back(entry.first);
    }

    sort(second_names.begin(), second_names.end());

    output << "========== INDEX BY SECOND_NAME ==========" << endl;

    for (const string& surname : second_names) {
        const vector<Contact>& contacts = second_name_index.at(surname);

        output << surname << " (" << contacts.size() << "):" << endl;

        for (const Contact& contact : contacts) {
            output << "    "
                   << contact.second_name << "; "
                   << contact.first_name << "; "
                   << contact.patronymic << "; "
                   << contact.phone_number << endl;
        }

        output << endl;
    }

    output << "======================================" << endl;

    vector<string> phone_numbers;

    for (const auto& entry : phone_index) {
        phone_numbers.push_back(entry.first);
    }

    sort(phone_numbers.begin(), phone_numbers.end());

    output << "========== INDEX BY PHONE ==========" << endl;

    for (const string& phone : phone_numbers) {
        const vector<Contact>& contacts = phone_index.at(phone);

        output << phone << " (" << contacts.size() << "):" << endl;

        for (const Contact& contact : contacts) {
            output << "    "
                   << contact.second_name << "; "
                   << contact.first_name << "; "
                   << contact.patronymic << endl;
        }

        output << endl;
    }

    output << "====================================" << endl;

    return output.good();
}