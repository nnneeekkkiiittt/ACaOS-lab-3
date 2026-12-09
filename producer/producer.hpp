#pragma once

#include <string>
#include <blocking_queue/blocking_queue.hpp>
#include <models/chunk.hpp>

class Producer {
    private:
        std::string file_path;
        blockingQueue<Chunk>& q;
        std::size_t chunk_size;
    
    public:
        Producer(const std::string& file_path, blockingQueue<Chunk>& q, std::size_t chunk_size);

        bool run();

};