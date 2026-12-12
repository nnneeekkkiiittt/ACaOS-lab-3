#include <producer/producer.hpp>

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>

using namespace std;

Producer::Producer(const std::string& file_path, blockingQueue<Chunk>& q, std::size_t chunk_size) : 
    file_path(file_path), q(q), chunk_size(chunk_size) {
        if (chunk_size == 0) throw invalid_argument("Chunk size is zero");
}

bool Producer::run() {
    ifstream input(file_path);

    if (!input.is_open()) {
        cerr << "failed to open file " << file_path << endl;
        q.close();
        return false;
    }

    int chunk_id = 1;
    Chunk chunk{chunk_id, {}};

    string line;
    while (getline(input, line)) {
        chunk.data.push_back(move(line));

        if (chunk.data.size() == chunk_size) {
            if (!q.push(move(chunk))) return false;

            chunk_id++;
            chunk = Chunk{chunk_id, {}};
        }
    }

    if (input.bad()) {
        cerr << "An error occurred while reading the file " << file_path << endl;
        q.close();
        return false;
    }

    if (!chunk.data.empty()) {
        if (!q.push(move(chunk))) return false;
    }

    q.close();
    return true;
}