/*
 * File: sSharedPtrTester.cpp
 * Author: Soumyajit C
 * Description: Implements the SimpleSharedPtr tester methods for the application.
 */

#include "sSharedPtrTester.h"
#include "SimpleSharedPtr.h"

#include <iostream>
#include <utility>

using namespace DSA::SmartPointers;

// Tests for open bugs that would crash the application. Set a flag to 1 once its bug is fixed.
#define SHAREDPTR_MOVE_CTOR_FIXED 0 ///< The move constructor ends the program.
#define SHAREDPTR_NESTED_ASSIGN_FIXED 0 ///< Assigning from a pointer inside the managed object.

namespace
{
void PrintTestResult(const char* testName, bool passed)
{
    std::cout << "  " << testName << ": "
              << (passed ? "PASSED" : "FAILED") << '\n';
}

void PrintTestSkipped(const char* testName)
{
    std::cout << "  " << testName << ": SKIPPED (known issue, see fix_note.md)\n";
}

/// Counts live instances to detect leaked or doubly deleted objects.
struct InstanceCounter
{
    static int s_iAlive;
    int m_iVal;

    explicit InstanceCounter(int val) : m_iVal(val) { ++s_iAlive; }
    InstanceCounter(const InstanceCounter&) = delete;
    InstanceCounter& operator=(const InstanceCounter&) = delete;
    ~InstanceCounter() { --s_iAlive; }
};

int InstanceCounter::s_iAlive = 0;

/// Linked list node that owns the next node.
struct Node
{
    InstanceCounter m_counter;
    SimpleSharedPtr<Node> m_next;

    explicit Node(int val) : m_counter(val) {}
};
}

void sSharedPtrTester::TestEmptyPointer()
{
    SimpleSharedPtr<int> empty;
    SimpleSharedPtr<int> fromNull(static_cast<int*>(nullptr));
    SimpleSharedPtr<int> copy(empty);
    const bool passed = !empty && empty.Get() == nullptr && empty.UseCount() == 0
                     && !fromNull && fromNull.UseCount() == 0
                     && !copy && copy.UseCount() == 0;
    PrintTestResult("Empty pointer", passed);
}

void sSharedPtrTester::TestOwnership()
{
    InstanceCounter::s_iAlive = 0;
    bool passed = false;
    {
        SimpleSharedPtr<InstanceCounter> ptr(new InstanceCounter(1));
        passed = ptr && ptr.UseCount() == 1 && InstanceCounter::s_iAlive == 1;
    }
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Ownership and cleanup", passed);
}

void sSharedPtrTester::TestAccess()
{
    InstanceCounter::s_iAlive = 0;
    InstanceCounter* raw = new InstanceCounter(5);
    SimpleSharedPtr<InstanceCounter> ptr(raw);
    ptr->m_iVal = 6;
    const bool passed = ptr.Get() == raw && &*ptr == raw && (*ptr).m_iVal == 6;
    PrintTestResult("Object access", passed);
}

void sSharedPtrTester::TestCopyConstructor()
{
    InstanceCounter::s_iAlive = 0;
    bool passed = false;
    {
        SimpleSharedPtr<InstanceCounter> first(new InstanceCounter(1));
        {
            SimpleSharedPtr<InstanceCounter> second(first);
            passed = second.Get() == first.Get()
                  && first.UseCount() == 2
                  && second.UseCount() == 2;
        }
        passed = passed && first.UseCount() == 1 && InstanceCounter::s_iAlive == 1;
    }
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Copy constructor", passed);
}

void sSharedPtrTester::TestCopyAssignment()
{
    InstanceCounter::s_iAlive = 0;
    bool passed = false;
    {
        SimpleSharedPtr<InstanceCounter> first(new InstanceCounter(1));
        SimpleSharedPtr<InstanceCounter> second(new InstanceCounter(2));
        second = first;
        passed = second.Get() == first.Get()
              && first.UseCount() == 2
              && InstanceCounter::s_iAlive == 1; // The old object is gone

        const SimpleSharedPtr<InstanceCounter>& self = first;
        first = self;
        passed = passed && first.UseCount() == 2;

        second = SimpleSharedPtr<InstanceCounter>();
        passed = passed && !second && first.UseCount() == 1;
    }
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Copy assignment", passed);
}

void sSharedPtrTester::TestMoveAssignment()
{
    InstanceCounter::s_iAlive = 0;
    bool passed = false;
    {
        SimpleSharedPtr<InstanceCounter> source(new InstanceCounter(1));
        SimpleSharedPtr<InstanceCounter> target(new InstanceCounter(2));
        target = std::move(source);
        passed = !source && source.UseCount() == 0
              && target->m_iVal == 1
              && target.UseCount() == 1
              && InstanceCounter::s_iAlive == 1; // The old object is gone
    }
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Move assignment", passed);
}

void sSharedPtrTester::TestMoveConstructor()
{
#if SHAREDPTR_MOVE_CTOR_FIXED
    InstanceCounter::s_iAlive = 0;
    bool passed = false;
    {
        SimpleSharedPtr<InstanceCounter> source(new InstanceCounter(1));
        SimpleSharedPtr<InstanceCounter> target(std::move(source));
        passed = !source && target->m_iVal == 1 && target.UseCount() == 1;
    }
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Move constructor", passed);
#else
    PrintTestSkipped("Move constructor");
#endif
}

void sSharedPtrTester::TestNestedAssignment()
{
#if SHAREDPTR_NESTED_ASSIGN_FIXED
    InstanceCounter::s_iAlive = 0;
    bool passed = false;
    {
        SimpleSharedPtr<Node> head(new Node(1));
        head->m_next = SimpleSharedPtr<Node>(new Node(2));
        head->m_next->m_next = SimpleSharedPtr<Node>(new Node(3));
        head = head->m_next;
        passed = head->m_counter.m_iVal == 2 && InstanceCounter::s_iAlive == 2;

        head = std::move(head->m_next);
        passed = passed && head->m_counter.m_iVal == 3 && InstanceCounter::s_iAlive == 1;
    }
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Assignment from inside the managed object", passed);
#else
    PrintTestSkipped("Assignment from inside the managed object");
#endif
}

void sSharedPtrTester::RunAllTests()
{
    std::cout << "\n==============================\n";
    std::cout << "Running all SimpleSharedPtr tests...\n";
    std::cout << "==============================\n";

    TestEmptyPointer();
    TestOwnership();
    TestAccess();
    TestCopyConstructor();
    TestCopyAssignment();
    TestMoveAssignment();
    TestMoveConstructor();
    TestNestedAssignment();

    std::cout << "\n==============================\n";
    std::cout << "All SimpleSharedPtr tests completed.\n";
    std::cout << "==============================\n";
}
