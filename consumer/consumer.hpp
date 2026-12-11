#pragma once

#include <mutex>

#include <blocking_queue/blocking_queue.hpp>
#include <models/chunk.hpp>
#include <models/chunk_result.hpp>

class Consumer {
private:
    int id;
    blockingQueue<Chunk>& q;
    blockingQueue<ChunkResult>& result_q;
    std::mutex& mut;

    ChunkResult processChunk(Chunk& chunk);

public:
    Consumer(
        int id,
        blockingQueue<Chunk>& q,
        blockingQueue<ChunkResult>& result_q,
        std::mutex& mut
    );

    void run();
};