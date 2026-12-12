#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

#include <blocking_queue/blocking_queue.hpp>
#include <models/chunk_result.hpp>

class Aggregator {
    private:
    blockingQueue<ChunkResult>& result_q;

    int valid_contacts = 0;
    int invalid_contacts = 0;

    std::unordered_map<std::string, std::vector<Contact>> second_name_index;
    std::unordered_map<std::string, std::vector<Contact>> phone_index;

    void mergeResult(ChunkResult& result);

    public:
        explicit Aggregator(blockingQueue<ChunkResult>& result_q);

        void run();

        int getValidContacts() const;
        int getInvalidContacts() const;
        int getUniqueSecondNames() const;
        int getUniquePhones() const;

        const std::unordered_map<std::string, std::vector<Contact>>& getSecondNameIndex() const;
        const std::unordered_map<std::string, std::vector<Contact>>& getPhoneIndex() const;

        bool saveIndexes(std::string& file_path) const;
};