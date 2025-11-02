#include "gtest/gtest.h"
#include "StackArray.h"
#include <sstream>

TEST(TStackArray, DefaultConstructor_CreatesEmptyStack)
{
    Stack::TStackArray<int> stack;
    EXPECT_TRUE(stack.IsEmpty());
    EXPECT_FALSE(stack.IsFull());
}

TEST(TStackArray, ConstructorWithCapacity_CreatesEmptyStack)
{
    Stack::TStackArray<int> stack(5);
    EXPECT_TRUE(stack.IsEmpty());
    EXPECT_FALSE(stack.IsFull());
}

TEST(TStackArray, InitializerListConstructor_FillsStackCorrectly)
{
    Stack::TStackArray<int> stack({ 1, 2, 3 });
    EXPECT_FALSE(stack.IsEmpty());
    EXPECT_EQ(3, stack.Get());
    EXPECT_EQ(2, stack.Get());
    EXPECT_EQ(1, stack.Get());
}

TEST(TStackArray, CopyConstructor_CreatesIndependentCopy)
{
    Stack::TStackArray<int> stack1({ 1, 2, 3 });
    Stack::TStackArray<int> stack2(stack1);

    EXPECT_TRUE(stack1 == stack2);

    stack1.Get();
    EXPECT_FALSE(stack1 == stack2);
}

TEST(TStackArray, MoveConstructor_TransfersOwnership)
{
    Stack::TStackArray<int> stack1({ 1, 2, 3 });
    Stack::TStackArray<int> stack2(std::move(stack1));

    EXPECT_TRUE(stack1.IsEmpty());  
    EXPECT_FALSE(stack2.IsEmpty());
}

TEST(TStackArray, Destructor_ClearsMemory)
{
    {
        Stack::TStackArray<int> stack({ 1, 2, 3 });
    } 
    SUCCEED();
}

TEST(TStackArray, Put_IncreasesStackSize)
{
    Stack::TStackArray<int> stack;
    stack.Put(10);
    EXPECT_FALSE(stack.IsEmpty());
}

TEST(TStackArray, Get_ReturnsLastAddedElement)
{
    Stack::TStackArray<int> stack;
    stack.Put(5);
    stack.Put(10);
    EXPECT_EQ(10, stack.Get());
}

TEST(TStackArray, Get_DecreasesStackSize)
{
    Stack::TStackArray<int> stack;
    stack.Put(5);
    stack.Put(10);
    stack.Get();
    EXPECT_FALSE(stack.IsEmpty());
    stack.Get();
    EXPECT_TRUE(stack.IsEmpty());
}

TEST(TStackArray, IsEmpty_ReturnsTrueForNewStack)
{
    Stack::TStackArray<int> stack;
    EXPECT_TRUE(stack.IsEmpty());
}

TEST(TStackArray, IsEmpty_ReturnsFalseAfterPut)
{
    Stack::TStackArray<int> stack;
    stack.Put(5);
    EXPECT_FALSE(stack.IsEmpty());
}

TEST(TStackArray, IsFull_ReturnsTrueWhenCapacityReached)
{
    Stack::TStackArray<int> stack(2);
    stack.Put(1);
    stack.Put(2);
    EXPECT_TRUE(stack.IsFull());
}

TEST(TStackArray, IsFull_ReturnsFalseForNonFullStack)
{
    Stack::TStackArray<int> stack(3);
    stack.Put(1);
    EXPECT_FALSE(stack.IsFull());
}

TEST(TStackArray, Peek_ReturnsTopWithoutRemoving)
{
    Stack::TStackArray<int> stack({ 1, 2, 3 });
    const int& top = stack.Peek();
    EXPECT_EQ(3, top);
    EXPECT_FALSE(stack.IsEmpty());
}

TEST(TStackArray, FindMin_ReturnsCorrectMinimum)
{
    Stack::TStackArray<int> stack({ 5, 2, 8, 1, 9 });
    EXPECT_EQ(1, stack.FindMin());
}

TEST(TStackArray, FindMin_WorksWithSingleElement)
{
    Stack::TStackArray<int> stack({ 42 });
    EXPECT_EQ(42, stack.FindMin());
}

TEST(TStackArray, AssignmentOperator_CopiesContent)
{
    Stack::TStackArray<int> stack1({ 1, 2, 3 });
    Stack::TStackArray<int> stack2;
    stack2 = stack1;
    EXPECT_TRUE(stack1 == stack2);
}

TEST(TStackArray, AssignmentOperator_SelfAssignmentSafe)
{
    Stack::TStackArray<int> stack({ 1, 2, 3 });
    stack = stack;
    EXPECT_FALSE(stack.IsEmpty());
}

TEST(TStackArray, MoveAssignmentOperator_TransfersOwnership)
{
    Stack::TStackArray<int> stack1({ 1, 2, 3 });
    Stack::TStackArray<int> stack2;
    stack2 = std::move(stack1);

    EXPECT_TRUE(stack1.IsEmpty());
    EXPECT_FALSE(stack2.IsEmpty());
}

TEST(TStackArray, EqualityOperator_ReturnsTrueForEqualStacks)
{
    Stack::TStackArray<int> stack1({ 1, 2, 3 });
    Stack::TStackArray<int> stack2({ 1, 2, 3 });
    EXPECT_TRUE(stack1 == stack2);
}

TEST(TStackArray, EqualityOperator_ReturnsFalseForDifferentStacks)
{
    Stack::TStackArray<int> stack1({ 1, 2, 3 });
    Stack::TStackArray<int> stack2({ 1, 2, 4 });
    EXPECT_FALSE(stack1 == stack2);
}

TEST(TStackArray, InequalityOperator_ReturnsTrueForDifferentStacks)
{
    Stack::TStackArray<int> stack1({ 1, 2, 3 });
    Stack::TStackArray<int> stack2({ 1, 2, 4 });
    EXPECT_TRUE(stack1 != stack2);
}

TEST(TStackArray, InequalityOperator_ReturnsFalseForEqualStacks)
{
    Stack::TStackArray<int> stack1({ 1, 2, 3 });
    Stack::TStackArray<int> stack2({ 1, 2, 3 });
    EXPECT_FALSE(stack1 != stack2);
}

TEST(TStackArray, OutputOperator_FormatsCorrectly)
{
    Stack::TStackArray<int> stack({ 1, 2, 3 });
    std::ostringstream oss;
    oss << stack;
    EXPECT_EQ("Stack[1, 2, 3]", oss.str());
}

TEST(TStackArray, InputOperator_ReadsCorrectly)
{
    Stack::TStackArray<int> stack;
    std::istringstream iss("3\n1\n2\n3\n");
    iss >> stack;

    EXPECT_EQ(3, stack.Get());
    EXPECT_EQ(2, stack.Get());
    EXPECT_EQ(1, stack.Get());
}

TEST(TStackArray, Put_ThrowsWhenStackFull)
{
    Stack::TStackArray<int> stack(1);
    stack.Put(1);
    ASSERT_THROW(stack.Put(2), std::overflow_error);
}

TEST(TStackArray, Get_ThrowsWhenStackEmpty)
{
    Stack::TStackArray<int> stack;
    ASSERT_THROW(stack.Get(), std::underflow_error);
}

TEST(TStackArray, Peek_ThrowsWhenStackEmpty)
{
    Stack::TStackArray<int> stack;
    ASSERT_THROW(stack.Peek(), std::underflow_error);
}

TEST(TStackArray, FindMin_ThrowsWhenStackEmpty)
{
    Stack::TStackArray<int> stack;
    ASSERT_THROW(stack.FindMin(), std::underflow_error);
}

TEST(TStackArray, WorksWithZeroCapacity)
{
    Stack::TStackArray<int> stack(0);
    EXPECT_TRUE(stack.IsEmpty());
    EXPECT_TRUE(stack.IsFull());
    ASSERT_THROW(stack.Put(1), std::overflow_error);
}

TEST(TStackArray, MultipleOperationsMaintainLIFO)
{
    Stack::TStackArray<int> stack;
    stack.Put(1);
    stack.Put(2);
    stack.Put(3);

    EXPECT_EQ(3, stack.Get());
    stack.Put(4);
    EXPECT_EQ(4, stack.Get());
    EXPECT_EQ(2, stack.Get());
    EXPECT_EQ(1, stack.Get());
}

TEST(TStackArray, WorksWithDoubleType)
{
    Stack::TStackArray<double> stack({ 1.1, 2.2, 3.3 });
    EXPECT_DOUBLE_EQ(3.3, stack.Get());
}

TEST(TStackArray, WorksWithStringType)
{
    Stack::TStackArray<std::string> stack({ "hello", "world" });
    EXPECT_EQ("world", stack.Get());
    EXPECT_EQ("hello", stack.Get());
}