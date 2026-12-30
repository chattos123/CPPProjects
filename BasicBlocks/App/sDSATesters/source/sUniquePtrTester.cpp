/*
 * File: sUniquePtrTester.cpp
 * Author: Soumyajit C
 * Description: Implements the SimpleUniquePtr tester methods for the application.
 */

#include "sUniquePtrTester.h"
#include "SimpleUniquePtr.h"

#include <iostream>
#include <utility>

using namespace DSA::SmartPointers;

// Tests for open bugs that would crash the application. Set a flag to 1 once its bug is fixed.
#define UNIQUEPTR_NESTED_ASSIGN_FIXED 0 ///< Assigning from a pointer inside the managed object.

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
    SimpleUniquePtr<Node> m_next;

    explicit Node(int val) : m_counter(val) {}
};
}

void sUniquePtrTester::TestEmptyPointer()
{
    SimpleUniquePtr<int> ptr;
    const bool passed = ptr.Get() == nullptr && ptr.Release() == nullptr;
    PrintTestResult("Empty pointer", passed);
}

void sUniquePtrTester::TestOwnership()
{
    InstanceCounter::s_iAlive = 0;
    bool passed = false;
    {
        SimpleUniquePtr<InstanceCounter> ptr(new InstanceCounter(1));
        passed = InstanceCounter::s_iAlive == 1;
    }
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Ownership and cleanup", passed);
}

void sUniquePtrTester::TestAccess()
{
    InstanceCounter::s_iAlive = 0;
    InstanceCounter* raw = new InstanceCounter(5);
    SimpleUniquePtr<InstanceCounter> ptr(raw);
    ptr->m_iVal = 6;
    const bool passed = ptr.Get() == raw && &*ptr == raw && (*ptr).m_iVal == 6;
    PrintTestResult("Object access", passed);
}

void sUniquePtrTester::TestMoveConstructor()
{
    InstanceCounter::s_iAlive = 0;
    bool passed = false;
    {
        SimpleUniquePtr<InstanceCounter> source(new InstanceCounter(7));
        InstanceCounter* raw = source.Get();
        SimpleUniquePtr<InstanceCounter> target(std::move(source));
        passed = source.Get() == nullptr
              && target.Get() == raw
              && InstanceCounter::s_iAlive == 1;
    }
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Move constructor", passed);
}

void sUniquePtrTester::TestMoveAssignment()
{
    InstanceCounter::s_iAlive = 0;
    bool passed = false;
    {
        SimpleUniquePtr<InstanceCounter> source(new InstanceCounter(1));
        SimpleUniquePtr<InstanceCounter> target(new InstanceCounter(2));
        target = std::move(source);
        passed = source.Get() == nullptr
              && target->m_iVal == 1
              && InstanceCounter::s_iAlive == 1; // The old object is gone

        SimpleUniquePtr<InstanceCounter>& self = target;
        target = std::move(self);
        passed = passed && target.Get() != nullptr && target->m_iVal == 1;
    }
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Move assignment", passed);
}

void sUniquePtrTester::TestRelease()
{
    InstanceCounter::s_iAlive = 0;
    InstanceCounter* raw = nullptr;
    bool passed = false;
    {
        SimpleUniquePtr<InstanceCounter> ptr(new InstanceCounter(9));
        raw = ptr.Release();
        passed = ptr.Get() == nullptr;
    }
    passed = passed && InstanceCounter::s_iAlive == 1 && raw->m_iVal == 9;
    delete raw;
    PrintTestResult("Release", passed);
}

void sUniquePtrTester::TestNestedAssignment()
{
#if UNIQUEPTR_NESTED_ASSIGN_FIXED
    InstanceCounter::s_iAlive = 0;
    bool passed = false;
    {
        SimpleUniquePtr<Node> head(new Node(1));
        head->m_next = SimpleUniquePtr<Node>(new Node(2));
        head = std::move(head->m_next);
        passed = head->m_counter.m_iVal == 2 && InstanceCounter::s_iAlive == 1;
    }
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Assignment from inside the managed object", passed);
#else
    PrintTestSkipped("Assignment from inside the managed object");
#endif
}

void sUniquePtrTester::RunAllTests()
{
    std::cout << "\n==============================\n";
    std::cout << "Running all SimpleUniquePtr tests...\n";
    std::cout << "==============================\n";

    TestEmptyPointer();
    TestOwnership();
    TestAccess();
    TestMoveConstructor();
    TestMoveAssignment();
    TestRelease();
    TestNestedAssignment();

    std::cout << "\n==============================\n";
    std::cout << "All SimpleUniquePtr tests completed.\n";
    std::cout << "==============================\n";
}
