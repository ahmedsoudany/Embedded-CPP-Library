/*
#include <gtest/gtest.h>
#include "StaticVector.h"


// A simple test to verfiy the setup
TEST(StaticVectorTest, CanCreateVector) {
	// Create a vector of ints with capacity 10
	StaticVector<int, 10> vec;


	// Assert that it starts empty
	EXPECT_EQ(vec.size(), 0);
	EXPECT_EQ(vec.capacity(), 10);
	EXPECT_TRUE(vec.empty());
}


// Note: We don't need a main() function!
// Linking against 'GTest::gtest_main' in CMake provides a default main().

*/

#include <gtest/gtest.h>
#include "StaticVector.h"

// Test 1: Basic Functionality
// Requirement: push_back should add elements and increase size.
TEST(StaticVectorTest, PushBackIncreasesSize) {
    StaticVector<int, 5> vec;

    EXPECT_TRUE(vec.push_back(10));
    EXPECT_EQ(vec.size(), 1);
    EXPECT_EQ(vec[0], 10);

    EXPECT_TRUE(vec.push_back(20));
    EXPECT_EQ(vec.size(), 2);
    EXPECT_EQ(vec[1], 20);
}

// Test 2: Data Integrity
// Requirement: We should be able to read back what we wrote.
TEST(StaticVectorTest, ReadWriteAccess) {
    StaticVector<float, 3> vec;
    vec.push_back(1.1f);
    vec.push_back(2.2f);

    // Check values
    EXPECT_FLOAT_EQ(vec[0], 1.1f);
    EXPECT_FLOAT_EQ(vec[1], 2.2f);

    // Modify value
    vec[0] = 9.9f;
    EXPECT_FLOAT_EQ(vec[0], 9.9f);
}

// Test 3: The Critical Edge Case (MISRA Safety)
// Requirement: push_back MUST return false if full. It MUST NOT crash.
TEST(StaticVectorTest, RejectsPushBackWhenFull) {
    StaticVector<int, 3> vec;

    // Fill it up to capacity
    EXPECT_TRUE(vec.push_back(1));
    EXPECT_TRUE(vec.push_back(2));
    EXPECT_TRUE(vec.push_back(3));

    // Verify it is full
    EXPECT_EQ(vec.size(), 3);
    EXPECT_TRUE(vec.full());

    // THE CRITICAL TEST: Try to push one more
    bool result = vec.push_back(4);

    // Expectations:
    EXPECT_FALSE(result);       // Should return false (failure)
    EXPECT_EQ(vec.size(), 3);   // Size should NOT increase
    // (Optional) Verify memory wasn't corrupted? 
    // Hard to do here, but ensuring size didn't change is good.
}

// Test 4: Clearing
TEST(StaticVectorTest, ClearResetsSize) {
    StaticVector<int, 5> vec;
    vec.push_back(1);
    vec.push_back(2);

    vec.clear();

    EXPECT_EQ(vec.size(), 0);
    EXPECT_TRUE(vec.empty());
}