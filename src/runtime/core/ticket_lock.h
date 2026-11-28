// A fair lock: threads get it in the order they ask. A holder that unlocks and locks again goes behind a thread
// already waiting, which a plain mutex does not promise. tests/ticket_lock_test.cpp
#pragma once

#include <atomic>
#include <cstdint>

class TicketLock {
public:
    void lock() {
        const uint32_t mine = next_.fetch_add(1, std::memory_order_relaxed);
        for (uint32_t now = serving_.load(std::memory_order_acquire); now != mine;
             now = serving_.load(std::memory_order_acquire))
            serving_.wait(now, std::memory_order_acquire);
    }
    void unlock() {
        serving_.fetch_add(1, std::memory_order_release);
        serving_.notify_all();  // each waiter waits for its own ticket
    }
    // another thread waits for the lock; call it only while holding the lock
    bool contended() const {
        return next_.load(std::memory_order_relaxed) - serving_.load(std::memory_order_relaxed) > 1;
    }

private:
    std::atomic<uint32_t> next_{0};
    std::atomic<uint32_t> serving_{0};
};
