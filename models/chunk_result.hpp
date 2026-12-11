#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

#include <models/contact.hpp>

struct ChunkResult {
    int chunk_id;
    int valid_contacts = 0;
    int invalid_contacts = 0;

    std::unordered_map<std::string, std::vector<Contact>> second_name_index;
    std::unordered_map<std::string, std::vector<Contact>> phone_index;
};