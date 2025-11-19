#include <gtest/gtest.h>
#include "block_memory_resource.h"
#include "forward_list.h"
#include <memory_resource>

TEST(BlockMemoryResourceTest, BasicAllocation) {
    BlockMemoryResource resource;
    
    void* ptr1 = resource.allocate(100);
    void* ptr2 = resource.allocate(200);
    
    EXPECT_NE(ptr1, nullptr);
    EXPECT_NE(ptr2, nullptr);
    EXPECT_NE(ptr1, ptr2);
    
    resource.deallocate(ptr1, 100);
    resource.deallocate(ptr2, 200);
}

TEST(BlockMemoryResourceTest, MemoryReuse) {
    BlockMemoryResource resource;
    
    void* ptr1 = resource.allocate(100);
    resource.deallocate(ptr1, 100);
    
    void* ptr2 = resource.allocate(100);

    EXPECT_EQ(ptr1, ptr2);
    
    resource.deallocate(ptr2, 100);
}

TEST(BlockMemoryResourceTest, DifferentSizesNoReuse) {
    BlockMemoryResource resource;
    
    void* ptr1 = resource.allocate(100);
    resource.deallocate(ptr1, 100);
    
    void* ptr2 = resource.allocate(150);

    EXPECT_NE(ptr1, ptr2);
    
    resource.deallocate(ptr2, 150);
}

TEST(BlockMemoryResourceTest, IsEqual) {
    BlockMemoryResource resource1;
    BlockMemoryResource resource2;
    
    EXPECT_TRUE(resource1.is_equal(resource1));
    EXPECT_FALSE(resource1.is_equal(resource2));
}

TEST(ForwardListTest, EmptyList) {
    ForwardList<int> list;
    
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());
}

TEST(ForwardListTest, PushFront) {
    ForwardList<int> list;
    
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);
    
    EXPECT_FALSE(list.empty());
    EXPECT_EQ(list.front(), 3);
}

TEST(ForwardListTest, PopFront) {
    ForwardList<int> list;
    
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);
    
    list.pop_front();
    EXPECT_EQ(list.front(), 2);
    
    list.pop_front();
    EXPECT_EQ(list.front(), 1);
    
    list.pop_front();
    EXPECT_TRUE(list.empty());
}

TEST(ForwardListTest, Iterator) {
    ForwardList<int> list;
    
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);
    
    auto it = list.begin();
    EXPECT_EQ(*it, 3);
    
    ++it;
    EXPECT_EQ(*it, 2);
    
    ++it;
    EXPECT_EQ(*it, 1);
    
    ++it;
    EXPECT_EQ(it, list.end());
}

TEST(ForwardListTest, RangeBasedFor) {
    ForwardList<int> list;
    
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);
    
    std::vector<int> result;
    for (const auto& item : list) {
        result.push_back(item);
    }
    
    EXPECT_EQ(result, std::vector<int>({3, 2, 1}));
}

TEST(ForwardListTest, CopyConstructor) {
    ForwardList<int> list1;
    list1.push_front(1);
    list1.push_front(2);
    
    ForwardList<int> list2 = list1;
    
    EXPECT_FALSE(list2.empty());
    
    auto it1 = list1.begin();
    auto it2 = list2.begin();
    
    while (it1 != list1.end() && it2 != list2.end()) {
        EXPECT_EQ(*it1, *it2);
        ++it1;
        ++it2;
    }
}

TEST(ForwardListTest, AssignmentOperator) {
    ForwardList<int> list1;
    list1.push_front(1);
    list1.push_front(2);
    
    ForwardList<int> list2;
    list2.push_front(5);
    
    list2 = list1;
    
    EXPECT_EQ(list2.front(), 2);
    list2.pop_front();
    EXPECT_EQ(list2.front(), 1);
}

TEST(ForwardListTest, ComplexType) {
    struct TestStruct {
        int a;
        double b;
        std::string c;

        TestStruct(int a_val = 0, double b_val = 0.0, const std::string& c_val = "") 
            : a(a_val), b(b_val), c(c_val) {}
        
        bool operator==(const TestStruct& other) const {
            return a == other.a && b == other.b && c == other.c;
        }
    };
    
    ForwardList<TestStruct> list;
    
    list.emplace_front(1, 3.14, "first");
    list.emplace_front(2, 2.71, "second");
    
    auto it = list.begin();
    EXPECT_EQ(it->a, 2);
    EXPECT_EQ(it->b, 2.71);
    EXPECT_EQ(it->c, "second");
    
    ++it;
    EXPECT_EQ(it->a, 1);
    EXPECT_EQ(it->b, 3.14);
    EXPECT_EQ(it->c, "first");
}

TEST(ForwardListTest, WithCustomMemoryResource) {
    BlockMemoryResource block_resource;
    ForwardList<int> list(&block_resource);

    for (int i = 0; i < 100; ++i) {
        list.push_front(i);
    }

    int expected = 99;
    for (const auto& item : list) {
        EXPECT_EQ(item, expected);
        expected--;
    }

    list.clear();
    EXPECT_TRUE(list.empty());

    for (int i = 0; i < 50; ++i) {
        list.push_front(i);
    }
    EXPECT_FALSE(list.empty());
}

TEST(ForwardListTest, IteratorCategories) {
    ForwardList<int> list;

    using iterator_type = decltype(list.begin());
    using category = typename std::iterator_traits<iterator_type>::iterator_category;
    
    static_assert(std::is_same_v<category, std::forward_iterator_tag>, 
                  "Iterator should be forward iterator");
    
    EXPECT_TRUE(true);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}