// The guest lock's ticket lock (src/runtime/core/ticket_lock.h):
// c++ -std=c++20 -O2 -I src/runtime tests/ticket_lock_test.cpp -o /tmp/ticket_lock_test
#include <atomic>
#include <cstdio>
#include <thread>
#include <vector>

#include "core/ticket_lock.h"

static int failures = 0;
#define CHECK(what, cond) do { std::printf("%-72s %s\n", what, (cond) ? "ok" : "FAILED"); failures += !(cond); } while (0)

int main() {
    // 1. one holder at a time: a plain counter, changed only under the lock, comes out exact
    {
        TicketLock lock;
        long counter = 0;
        std::atomic<int> inside{0}, most{0};
        std::vector<std::thread> threads;
        for (int t = 0; t < 8; t++)
            threads.emplace_back([&] {
                for (int i = 0; i < 20000; i++) {
                    lock.lock();
                    int now = ++inside;
                    if (now > most) most = now;
                    counter++;
                    --inside;
                    lock.unlock();
                }
            });
        for (auto& t : threads) t.join();
        CHECK("8 threads x 20000: one holder at a time, the count exact", counter == 160000 && most == 1);
    }
    // 2. writes before an unlock are seen after the next lock, on any core (acquire and release)
    {
        TicketLock lock;
        int data = 0;
        bool ready = false, seen_bad = false;
        std::thread writer([&] {
            for (int i = 1; i <= 100000; i++) {
                lock.lock();
                data = i;
                ready = true;
                lock.unlock();
            }
        });
        std::thread reader([&] {
            int last = 0;
            for (int i = 0; i < 100000; i++) {
                lock.lock();
                if (ready && data < last) seen_bad = true;
                last = data;
                lock.unlock();
            }
        });
        writer.join();
        reader.join();
        CHECK("a value written under the lock never goes backwards for a reader", !seen_bad);
    }
    // 3. fair: a thread that unlocks and locks again goes behind one already waiting
    {
        TicketLock lock;
        std::atomic<bool> waiting{false};
        std::atomic<int> order{0};
        int waiter_got = -1, again_got = -1;
        lock.lock();
        std::thread waiter([&] {
            waiting = true;
            lock.lock();
            waiter_got = order++;
            lock.unlock();
        });
        while (!waiting || !lock.contended()) std::this_thread::yield();
        lock.unlock();
        lock.lock();  // straight back: must queue behind the waiter
        again_got = order++;
        lock.unlock();
        waiter.join();
        CHECK("the waiter gets the lock before its holder can take it back", waiter_got == 0 && again_got == 1);
    }
    // 4. contended: false when nobody waits
    {
        TicketLock lock;
        lock.lock();
        CHECK("contended is false with one holder and no waiter", !lock.contended());
        lock.unlock();
    }
    std::printf("%s\n", failures ? "FAILED" : "all ok");
    return failures != 0;
}
