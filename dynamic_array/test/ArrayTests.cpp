#include <gtest/gtest.h>

#include "Array.h"


namespace
{
    struct TestObject
    {
        inline static int alive = 0;

        int value;

        explicit TestObject(const int v = 0) : value(v)
        {
            ++alive;
        }

        TestObject(const TestObject& other) : value(other.value)
        {
            ++alive;
        }

        TestObject(TestObject&& other) noexcept : value(other.value)
        {
            other.value = -1;
            ++alive;
        }

        TestObject& operator=(const TestObject& other)
        {
            value = other.value;
            return *this;
        }

        TestObject& operator=(TestObject&& other) noexcept
        {
            value = other.value;
            other.value = -1;
            return *this;
        }

        ~TestObject()
        {
            --alive;
        }
    };
}

TEST(ArrayConstruction, DefaultConstructorUseInitialCapacity)
{
    const Array<std::string> arr;

    EXPECT_EQ(arr.size(), 0);
    EXPECT_EQ(arr.capacity(), 8);
}

TEST(ArrayConstruction, ExplicitCapacityIsPreserved)
{
    const Array<std::string> arr(16);

    EXPECT_EQ(arr.size(), 0);
    EXPECT_EQ(arr.capacity(), 16);
}

TEST(ArrayAccess, InsertedStringsAreAccessibleAndModifiable)
{
    Array<std::string> arr;

    arr.insert("alpha");
    arr.insert("beta");
    arr.insert("gamma");

    EXPECT_EQ(arr[0], "alpha");
    EXPECT_EQ(arr[1], "beta");
    EXPECT_EQ(arr[2], "gamma");

    arr[1] = "changed";

    EXPECT_EQ(arr[1], "changed");
}

TEST(ArrayInsert, AppendingPreserveInsertionOrder)
{
    Array<std::string> arr;

    arr.insert("first");
    arr.insert("second");
    arr.insert("third");

    ASSERT_EQ(arr.size(), 3);

    EXPECT_EQ(arr[0], "first");
    EXPECT_EQ(arr[1], "second");
    EXPECT_EQ(arr[2], "third");
}

TEST(ArrayInsert, InsertingInMiddleShiftElementsToTheRight)
{
    Array<std::string> arr;

    arr.insert("A");
    arr.insert("B");
    arr.insert("D");
    arr.insert("E");
    arr.insert(2, "C");

    ASSERT_EQ(arr.size(), 5);

    EXPECT_EQ(arr[0], "A");
    EXPECT_EQ(arr[1], "B");
    EXPECT_EQ(arr[2], "C");
    EXPECT_EQ(arr[3], "D");
    EXPECT_EQ(arr[4], "E");
}

TEST(ArrayInsert, InsertingAtBeginningPreserveAllElements)
{
    Array<std::string> arr;

    arr.insert("second");
    arr.insert("third");
    arr.insert(0, "first");

    ASSERT_EQ(arr.size(), 3);

    EXPECT_EQ(arr[0], "first");
    EXPECT_EQ(arr[1], "second");
    EXPECT_EQ(arr[2], "third");
}

TEST(ArrayInsert, CapacityGrowsWhenArrayBecomesFull)
{
    Array<int> arr(2);
    size_t previous_capacity = arr.capacity();

    int i = 0;

    arr.insert(i++);
    arr.insert(i++);

    ASSERT_EQ(arr.size(), 2);
    ASSERT_EQ(arr.capacity(), previous_capacity);

    arr.insert(i++);

    EXPECT_EQ(arr.size(), 3);
    EXPECT_GE(arr.capacity(), previous_capacity);

    previous_capacity = arr.capacity();

    while (i < 100)
    {
        arr.insert(i++);
    }

    EXPECT_EQ(arr.size(), 100);
    EXPECT_GE(arr.capacity(), previous_capacity);

    EXPECT_EQ(arr[0], 0);
    EXPECT_EQ(arr[1], 1);
    EXPECT_EQ(arr[3], 3);
    EXPECT_EQ(arr[42], 42);
    EXPECT_EQ(arr[99], 99);
}

TEST(ArrayInsert, InsertingExistingElementIsSafeAfterReallocation)
{
    Array<std::string> arr(8);

    for (int i = 0; i < 8; ++i)
    {
        arr.insert("value_" + std::to_string(i));
    }

    arr.insert(0, arr[3]);

    ASSERT_EQ(arr.size(), 9);

    EXPECT_EQ(arr[0], "value_3");
    EXPECT_EQ(arr[1], "value_0");
    EXPECT_EQ(arr[4], "value_3");
    EXPECT_EQ(arr[8], "value_7");
}

TEST(ArrayRemove, RemovingMiddleElementPreserveRemainingOrder)
{
    Array<std::string> arr;

    arr.insert("A");
    arr.insert("B");
    arr.insert("C");
    arr.insert("D");
    arr.insert("E");

    arr.remove(2);

    ASSERT_EQ(arr.size(), 4);

    EXPECT_EQ(arr[0], "A");
    EXPECT_EQ(arr[1], "B");
    EXPECT_EQ(arr[2], "D");
    EXPECT_EQ(arr[3], "E");
}

TEST(ArrayRemove, RemovingFirstAndLastElementsWorksCorrectly)
{
    Array<std::string> arr;

    arr.insert("A");
    arr.insert("B");
    arr.insert("C");
    arr.insert("D");

    arr.remove(0);
    arr.remove(arr.size() - 1);

    ASSERT_EQ(arr.size(), 2);

    EXPECT_EQ(arr[0], "B");
    EXPECT_EQ(arr[1], "C");
}

TEST(ArrayClear, ClearingArrayResetsSizeButKeepsCapacity)
{
    Array<std::string> arr(12);

    arr.insert("one");
    arr.insert("two");
    arr.insert("three");

    arr.clear();

    EXPECT_EQ(arr.size(), 0);
    EXPECT_EQ(arr.capacity(), 12);

    arr.insert("new value");

    ASSERT_EQ(arr.size(), 1);
    EXPECT_EQ(arr[0], "new value");
}

TEST(ArrayCopy, CopyConstructorCreateIndependentArray)
{
    Array<std::string> original;

    original.insert("red");
    original.insert("green");
    original.insert("blue");

    Array copy(original);

    ASSERT_EQ(copy.size(), original.size());
    EXPECT_EQ(copy.capacity(), original.capacity());

    copy[0] = "black";
    copy.insert("white");

    EXPECT_EQ(original[0], "red");
    EXPECT_EQ(original.size(), 3);

    EXPECT_EQ(copy[0], "black");
    EXPECT_EQ(copy.size(), 4);
}

TEST(ArrayCopy, CopyAssignmentReplacePreviousContents)
{
    Array<std::string> source;
    source.insert("new_A");
    source.insert("new_B");

    Array<std::string> destination;
    destination.insert("old_A");
    destination.insert("old_B");
    destination.insert("old_C");

    destination = source;

    ASSERT_EQ(destination.size(), 2);

    EXPECT_EQ(destination[0], "new_A");
    EXPECT_EQ(destination[1], "new_B");

    destination[0] = "modified";

    EXPECT_EQ(destination[0], "modified");
    EXPECT_EQ(source[0], "new_A");
}

TEST(ArrayCopy, SelfAssignmentPreserveContents)
{
    Array<std::string> arr;

    arr.insert("first");
    arr.insert("second");

    arr = std::move(arr);

    ASSERT_EQ(arr.size(), 2);

    EXPECT_EQ(arr[0], "first");
    EXPECT_EQ(arr[1], "second");
}

TEST(ArrayMove, MoveConstructorTransferStorageAndContents)
{
    Array<std::string> source;

    source.insert("alpha");
    source.insert("beta");

    const size_t old_capacity = source.capacity();

    Array destination(source);

    ASSERT_EQ(destination.size(), 2);
    EXPECT_EQ(destination.capacity(), old_capacity);

    EXPECT_EQ(destination[0], "alpha");
    EXPECT_EQ(destination[1], "beta");
}

TEST(ArrayMove, MoveAssignmentReplaceDestinationContents)
{
    Array<std::string> source;
    source.insert("new_A");
    source.insert("new_B");

    Array<std::string> destination;
    destination.insert("old_A");
    destination.insert("old_B");
    destination.insert("old_C");

    destination = std::move(source);

    ASSERT_EQ(destination.size(), 2);

    EXPECT_EQ(destination[0], "new_A");
    EXPECT_EQ(destination[1], "new_B");
}

TEST(ArrayMove, SelfMoveAssignmentPreservesContents)
{
    Array<std::string> arr;

    arr.insert("first");
    arr.insert("second");

    arr = std::move(arr);

    ASSERT_EQ(arr.size(), 2);

    EXPECT_EQ(arr[0], "first");
    EXPECT_EQ(arr[1], "second");
}

TEST(ArrayIterator, IteratorCanModifyCurrentElement)
{
    Array<std::string> arr;

    arr.insert("old_A");
    arr.insert("old_B");

    auto it = arr.iterator();

    it.set("new_B");

    EXPECT_EQ(arr[0], "new_B");
}

TEST(ArrayLifetime, ClearDestroyEveryStoredObjectExactlyOnce)
{
    const int initial_alive = TestObject::alive;

    {
        Array<TestObject> arr;

        for (int i = 0; i < 5; ++i) {
            TestObject value(i);
            arr.insert(value);
        }

        ASSERT_EQ(TestObject::alive, initial_alive + 5);

        arr.clear();

        EXPECT_EQ(arr.size(), 0);
        EXPECT_EQ(TestObject::alive, initial_alive);
    }

    EXPECT_EQ(TestObject::alive, initial_alive);
}
