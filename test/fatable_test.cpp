#include <gtest/gtest.h>
#include "common/fatable/fatable.h"

struct Foo : public fatable_element {
    int value = 0;
};

TEST(FatableBasic, AllocateAndReturn) {
    fatable<Foo> pool(2);

    Foo* a = pool.get_element();
    ASSERT_NE(a, nullptr);
    a->value = 42;

    Foo* b = pool.get_element();
    ASSERT_NE(b, nullptr);
    b->value = 43;

    // return a and b
    pool.return_element(a);
    pool.return_element(b);

    // next allocations should reuse freed elements (but order may vary)
    Foo* c = pool.get_element();
    ASSERT_NE(c, nullptr);
    Foo* d = pool.get_element();
    ASSERT_NE(d, nullptr);

    // They should be distinct
    EXPECT_NE(c, d);
}

TEST(FatableResize, ResizingBehavior) {
    fatable<Foo> pool(3);
    // initial free_list empty -> first get_element triggers resize
    Foo* prev = nullptr;
    std::vector<Foo*> list;
    for (int i = 0; i < 5000; ++i) {
        Foo* p = pool.get_element();
        ASSERT_NE(p, nullptr);
        list.push_back(p);
    }
    // return all
    for (auto p : list) pool.return_element(p);
    // allocate again
    Foo* q = pool.get_element();
    ASSERT_NE(q, nullptr);
}

// Run tests
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
