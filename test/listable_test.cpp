#include <gtest/gtest.h>
#include "common/listable/listable.h"

struct Node : public listable_element {
    int v;
    Node(int vv=0): v(vv) {}
};

TEST(ListableBasic, InsertFirstLast) {
    listable l;
    Node a(1), b(2), c(3);

    EXPECT_EQ(l.head(), nullptr);
    l.insert_first(&a);
    EXPECT_NE(l.head(), nullptr);
    EXPECT_EQ(reinterpret_cast<Node*>(l.head())->v, 1);

    l.insert_last(&b);
    // head should still be a
    EXPECT_EQ(reinterpret_cast<Node*>(l.head())->v, 1);
    // tail should be b
    EXPECT_EQ(reinterpret_cast<Node*>(l.tail())->v, 2);

    l.insert_first(&c);
    EXPECT_EQ(reinterpret_cast<Node*>(l.head())->v, 3);
}

TEST(ListableOps, InsertBeforeAfterDetach) {
    listable l;
    Node a(1), b(2), c(3), d(4);

    l.insert_last(&a); // a
    l.insert_last(&b); // a,b
    l.insert_last(&c); // a,b,c

    // insert d before b -> a,d,b,c
    l.insert_before(&d, &b);
    // traverse to verify order by repeatedly reading tail() and detaching it
    std::vector<int> values_rev;
    while (l.tail() != nullptr) {
        listable_element* t = l.tail();
        values_rev.push_back(static_cast<Node*>(t)->v);
        // detach tail to move to previous element
        l.detach(t);
    }
    // values_rev contains elements from tail->head, so reverse to get head->tail
    std::reverse(values_rev.begin(), values_rev.end());
    ASSERT_EQ(values_rev.size(), 4u);
    EXPECT_EQ(values_rev[0], 1);
    EXPECT_EQ(values_rev[1], 4);
    EXPECT_EQ(values_rev[2], 2);
    EXPECT_EQ(values_rev[3], 3);

    // reinsert elements to recreate list: a,b,c
    l.insert_last(&a);
    l.insert_last(&b);
    l.insert_last(&c);

    // detach b (middle element)
    l.detach(&b);
    // now iterate tail->head again
    values_rev.clear();
    while (l.tail() != nullptr) {
        listable_element* t = l.tail();
        values_rev.push_back(static_cast<Node*>(t)->v);
        l.detach(t);
    }
    std::reverse(values_rev.begin(), values_rev.end());
    ASSERT_EQ(values_rev.size(), 2u);
}

// The listable_element's prev/next are private; to access them in tests we rely on friend behavior in header.

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
