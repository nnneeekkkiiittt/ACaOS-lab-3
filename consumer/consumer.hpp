#pragma once

#include <mutex>
#include <blocking_queue/blocking_queue.hpp>
#include <models/chunk.hpp>

class Consumer {
    private:
        int id;
        blockingQueue<Chunk>& q;
        std::mutex& mut; // конкурентный вывод в консоль
        void processChunk(Chunk&);
        int valid_contacts = 0;
        int invalid_contacts = 0;
    
    public:
        Consumer(int id, blockingQueue<Chunk>& q, std::mutex& mut);
        void run();
        int getValidContacts();
        int getInvalidContacts();
};