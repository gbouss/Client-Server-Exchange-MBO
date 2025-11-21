#include <gtest/gtest.h>
#include <thread>
#include <vector>
#include <atomic>

#include "common/msg_queue/msg_queue.h"

// Basic functionality tests for msg_queue (SPSC lock-free-ish queue)

TEST(MsgQueueBasic, PushPopSingleThread) {
    msg_queue<int> q(8, 0);
    EXPECT_TRUE(q.empty());
    q.push(std::move(1));
    EXPECT_FALSE(q.empty());
    int v = 0;
    q.pop(v);
    EXPECT_EQ(v, 1);
    EXPECT_TRUE(q.empty());
}

TEST(MsgQueueBasic, PushNonBlocking) {
    msg_queue<int> q(2, 0);
    // msg_queue enforces a minimum internal capacity (>=256). Fill until full.
    int pushed = 0;
    while (q.push_non_blocking(std::move(pushed))) ++pushed;
    // Now queue is full; next push_non_blocking should fail
    EXPECT_FALSE(q.push_non_blocking(-1));
    int v;
    // Pop all pushed values and verify ordering 0..pushed-1
    for (int i = 0; i < pushed; ++i) {
        EXPECT_TRUE(q.pop_non_blocking(v));
        EXPECT_EQ(v, i);
    }
}

TEST(MsgQueueBasic, WrapAround) {
    msg_queue<int> q(4, 0);
    // Determine actual internal capacity by filling until push_non_blocking fails
    int cap = 0;
    while (q.push_non_blocking(std::move(cap))) ++cap;
    ASSERT_GT(cap, 0);

    // push values 0..cap-1 already done by filling
    // pop two values
    int v;
    EXPECT_TRUE(q.pop_non_blocking(v)); EXPECT_EQ(v, 0);
    EXPECT_TRUE(q.pop_non_blocking(v)); EXPECT_EQ(v, 1);

    // now push two more to force wraparound
    EXPECT_TRUE(q.push_non_blocking(100));
    EXPECT_TRUE(q.push_non_blocking(101));

    std::vector<int> got;
    while (q.pop_non_blocking(v)) { got.push_back(v); }

    // remaining should be 2..cap-1,100,101
    ASSERT_EQ(got.size(), (size_t)(cap - 2 + 2));
    for (int i = 0; i < cap-2; ++i) EXPECT_EQ(got[i], i+2);
    EXPECT_EQ(got[cap-2], 100);
    EXPECT_EQ(got[cap-1], 101);
}

TEST(MsgQueueConcurrency, ProducerConsumerMany) {
    const int N = 100000;
    msg_queue<int> q(1024, 10);
    std::atomic<int> produced{0};
    std::atomic<int> consumed{0};

    std::thread producer([&]() {
        for (int i = 1; i <= N; ++i) {
            int k = i;
            q.push(std::move(k));
            produced.fetch_add(1, std::memory_order_relaxed);
        }
    });

    std::thread consumer([&]() {
        int v;
        while (consumed.load(std::memory_order_relaxed) < N) {
            if (q.pop_non_blocking(v)) {
                consumed.fetch_add(1, std::memory_order_relaxed);
            } else {
                // yield a bit
                std::this_thread::yield();
            }
        }
    });

    producer.join();
    consumer.join();

    EXPECT_EQ(produced.load(), N);
    EXPECT_EQ(consumed.load(), N);
}

TEST(MsgQueueConcurrency, PushNonBlockingUnderPressure) {
    msg_queue<int> q(16, 5);
    const int N = 10000;
    std::atomic<int> pushed{0};
    std::atomic<int> popped{0};

    std::thread producer([&]() {
        for (int i = 0; i < N; ++i) {
            int k = i;
            while (!q.push_non_blocking(std::move(i))) {
                // backoff
                std::this_thread::yield();
            }
            pushed.fetch_add(1, std::memory_order_relaxed);
        }
    });

    std::thread consumer([&]() {
        int v;
        while (popped.load(std::memory_order_relaxed) < N) {
            if (q.pop_non_blocking(v)) {
                popped.fetch_add(1, std::memory_order_relaxed);
            } else {
                std::this_thread::yield();
            }
        }
    });

    producer.join();
    consumer.join();

    EXPECT_EQ(pushed.load(), N);
    EXPECT_EQ(popped.load(), N);
}

TEST(MsgQueueEdge, MoveSemantics) {
    struct Obj {
        int x;
        Obj() : x(0) {}
        Obj(int v) : x(v) {}
        Obj(Obj&& o) noexcept : x(o.x) { o.x = -1; }
        Obj& operator=(Obj&& o) noexcept { x = o.x; o.x = -1; return *this; }
    };

    msg_queue<Obj> q(8, 0);
    q.push(Obj(5));
    Obj o;
    q.pop(o);
    EXPECT_EQ(o.x, 5);
}

TEST(MsgQueueStress, ManySmallOps) {
    msg_queue<int> q(64, 2);
    const int N = 50000;
    std::thread p([&]() {
        for (int i=0;i<N;i++) {
            int k = i;
            q.push(std::move(i));
        }
    });
    std::thread c([&]() {
        int v; int count=0;
        while (count < N) {
            if (q.pop_non_blocking(v)) ++count;
            else std::this_thread::yield();
        }
    });
    p.join(); c.join();
    EXPECT_TRUE(q.empty());
}

// Run all tests
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
