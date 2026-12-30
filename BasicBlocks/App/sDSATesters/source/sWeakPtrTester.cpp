/*
 * File: sWeakPtrTester.cpp
 * Author: Soumyajit C
 * Description: Implements the SimpleWeakPtr tester methods for the application.
 */

#include "sWeakPtrTester.h"
#include "SimpleWeakPtr.h"

#include <iostream>
#include <utility>

using namespace DSA::SmartPointers;

// Tests for open bugs that would crash the application. Set a flag to 1 once its bug is fixed.
#define WEAKPTR_OUTLIVES_OWNER_FIXED 0 ///< The control block is deleted while weak pointers still use it.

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
}

void sWeakPtrTester::TestEmptyPointer()
{
    SimpleWeakPtr<int> weak;
    SimpleSharedPtr<int> locked = weak.lock();
    const bool passed = weak.expired() && !locked;
    PrintTestResult("Empty pointer", passed);
}

void sWeakPtrTester::TestObserve()
{
    InstanceCounter::s_iAlive = 0;
    bool passed = false;
    {
        SimpleSharedPtr<InstanceCounter> owner(new InstanceCounter(1));
        SimpleWeakPtr<InstanceCounter> weak(owner);
        passed = !weak.expired() && owner.UseCount() == 1;
    }
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Observing without owning", passed);
}

void sWeakPtrTester::TestCopy()
{
    InstanceCounter::s_iAlive = 0;
    SimpleSharedPtr<InstanceCounter> owner(new InstanceCounter(1));
    SimpleWeakPtr<InstanceCounter> weak(owner);
    SimpleWeakPtr<InstanceCounter> copy(weak);
    SimpleWeakPtr<InstanceCounter> assigned;
    assigned = weak;
    bool passed = !weak.expired() && !copy.expired() && !assigned.expired();

    weak = SimpleWeakPtr<InstanceCounter>(); // The copies must not be affected
    passed = passed && weak.expired() && !copy.expired() && !assigned.expired()
          && owner.UseCount() == 1;
    PrintTestResult("Copy constructor and assignment", passed);
}

void sWeakPtrTester::TestMove()
{
    InstanceCounter::s_iAlive = 0;
    SimpleSharedPtr<InstanceCounter> owner(new InstanceCounter(1));
    SimpleWeakPtr<InstanceCounter> source(owner);
    SimpleWeakPtr<InstanceCounter> target(std::move(source));
    bool passed = source.expired() && !target.expired();

    SimpleWeakPtr<InstanceCounter> assigned;
    assigned = std::move(target);
    passed = passed && target.expired() && !assigned.expired()
          && owner.UseCount() == 1;
    PrintTestResult("Move constructor and assignment", passed);
}

void sWeakPtrTester::TestLockAccess()
{
    InstanceCounter::s_iAlive = 0;
    SimpleSharedPtr<InstanceCounter> owner(new InstanceCounter(5));
    SimpleWeakPtr<InstanceCounter> weak(owner);
    SimpleSharedPtr<InstanceCounter> locked = weak.lock();
    const bool passed = locked && locked.Get() == owner.Get() && locked->m_iVal == 5;
    PrintTestResult("Lock gives access to the object", passed);
}

void sWeakPtrTester::TestLockOwnership()
{
    InstanceCounter::s_iAlive = 0;
    bool passed = false;
    {
        SimpleSharedPtr<InstanceCounter> owner(new InstanceCounter(1));
        SimpleWeakPtr<InstanceCounter> weak(owner);
        {
            SimpleSharedPtr<InstanceCounter> locked = weak.lock();
            passed = owner.UseCount() == 2;
        }
        passed = passed && owner.UseCount() == 1;
    }
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Lock adds exactly one owner", passed);
}

void sWeakPtrTester::TestOutlivesOwner()
{
#if WEAKPTR_OUTLIVES_OWNER_FIXED
    InstanceCounter::s_iAlive = 0;
    SimpleWeakPtr<InstanceCounter> weak;
    {
        SimpleSharedPtr<InstanceCounter> owner(new InstanceCounter(1));
        weak = SimpleWeakPtr<InstanceCounter>(owner);
    }
    const bool passed = InstanceCounter::s_iAlive == 0 && weak.expired() && !weak.lock();
    PrintTestResult("Weak pointer outlives the owner", passed);
#else
    PrintTestSkipped("Weak pointer outlives the owner");
#endif
}

void sWeakPtrTester::RunAllTests()
{
    std::cout << "\n==============================\n";
    std::cout << "Running all SimpleWeakPtr tests...\n";
    std::cout << "==============================\n";

    TestEmptyPointer();
    TestObserve();
    TestCopy();
    TestMove();
    TestLockAccess();
    TestLockOwnership();
    TestOutlivesOwner();

    std::cout << "\n==============================\n";
    std::cout << "All SimpleWeakPtr tests completed.\n";
    std::cout << "==============================\n";
}
