/*
 * File: sBTreeTester.cpp
 * Author: Soumyajit C
 * Description: Implements the SBTree and SBTreeT tester methods for the application.
 */

#include "sBTreeTester.h"
#include "SBTree.h"
#include "SBTreeT.h"

#include <iostream>
#include <random>
#include <set>
#include <string>

using namespace DSA::Tree;

namespace
{
void PrintTestResult(const char* testName, bool passed)
{
    std::cout << "  " << testName << ": "
              << (passed ? "PASSED" : "FAILED") << '\n';
}

/// Has no operator==, default constructor or assignment, so it checks SBTreeT's type requirements.
struct Employee
{
    const int m_iId;
    const std::string m_name;

    Employee(int id, const std::string& name) : m_iId(id), m_name(name) {}
    bool operator<(const Employee& other) const { return m_iId < other.m_iId; }
};

/// Counts live instances to detect leaked or doubly deleted nodes.
struct InstanceCounter
{
    static int s_iAlive;
    int m_iVal;

    explicit InstanceCounter(int val) : m_iVal(val) { ++s_iAlive; }
    InstanceCounter(const InstanceCounter& other) : m_iVal(other.m_iVal) { ++s_iAlive; }
    InstanceCounter& operator=(const InstanceCounter&) = delete;
    ~InstanceCounter() { --s_iAlive; }
    bool operator<(const InstanceCounter& other) const { return m_iVal < other.m_iVal; }
};

int InstanceCounter::s_iAlive = 0;
}

void sBTreeTester::TestEmptyTree()
{
    SBTree tree;
    const bool passed = tree.isEmpty()
                     && !tree.search(10)
                     && tree.height() == 0;
    PrintTestResult("Empty tree", passed);
}

void sBTreeTester::TestInsertion()
{
    SBTree tree;
    tree.insert(50);
    tree.insert(25);
    tree.insert(75);
    tree.insert(25); // Duplicate

    const bool passed = !tree.isEmpty()
                     && tree.search(25)
                     && tree.search(50)
                     && tree.search(75)
                     && !tree.search(100)
                     && tree.height() == 2;
    PrintTestResult("Insertion and duplicate handling", passed);
}

void sBTreeTester::TestSearch()
{
    SBTree tree;
    for (int i = 1; i <= 20; ++i)
    {
        tree.insert(i);
    }

    const bool passed = tree.search(1)
                     && tree.search(10)
                     && tree.search(20)
                     && !tree.search(0)
                     && !tree.search(21);
    PrintTestResult("Search", passed);
}

void sBTreeTester::TestRemoval()
{
    SBTree tree;
    for (int i = 1; i <= 7; ++i)
    {
        tree.insert(i);
    }

    tree.remove(1);  // Leaf
    tree.remove(4);  // Node with two children
    tree.remove(99); // Missing value
    tree.remove(7);  // Leaf

    const bool passed = !tree.search(1)
                     && !tree.search(4)
                     && !tree.search(7)
                     && tree.search(2)
                     && tree.search(3)
                     && tree.search(5)
                     && tree.search(6);
    PrintTestResult("Removal", passed);
}

void sBTreeTester::TestHeightAndBalancing()
{
    SBTree ascendingTree;
    SBTree descendingTree;

    for (int i = 1; i <= 100; ++i)
    {
        ascendingTree.insert(i);
        descendingTree.insert(101 - i);
    }

    const bool passed = ascendingTree.height() <= 10
                     && descendingTree.height() <= 10
                     && ascendingTree.search(50)
                     && descendingTree.search(50);
    PrintTestResult("Height and AVL balancing", passed);
}

void sBTreeTester::TestClear()
{
    SBTree tree;
    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.clear();

    const bool initiallyEmpty = tree.isEmpty()
                             && tree.height() == 0
                             && !tree.search(10);

    tree.insert(40);
    tree.insert(50);
    const bool reusable = !tree.isEmpty()
                       && tree.search(40)
                       && tree.search(50);

    PrintTestResult("Clear and reuse", initiallyEmpty && reusable);
}

void sBTreeTester::TestTemplateEmptyTree()
{
    SBTreeT<int> tree;
    tree.remove(10); // Must be harmless on an empty tree

    const bool passed = tree.isEmpty()
                     && !tree.search(10)
                     && tree.height() == 0;
    PrintTestResult("Empty tree", passed);
}

void sBTreeTester::TestTemplateInsertion()
{
    SBTreeT<double> tree;
    tree.insert(5.5);
    tree.insert(2.25);
    tree.insert(7.75);
    tree.insert(2.25); // Duplicate

    bool passed = !tree.isEmpty()
               && tree.search(2.25)
               && tree.search(5.5)
               && tree.search(7.75)
               && !tree.search(2.5)
               && tree.height() == 2;

    tree.remove(2.25); // Would still be found if the duplicate had been stored
    passed = passed && !tree.search(2.25);
    PrintTestResult("Insertion and duplicate handling (double)", passed);
}

void sBTreeTester::TestTemplateStrings()
{
    SBTreeT<std::string> tree;
    for (const char* name : {"Apple", "Banana", "Cherry", "Mango", "Orange"})
    {
        tree.insert(name);
    }
    tree.remove("Banana");

    const bool passed = tree.search("Apple")
                     && !tree.search("Banana")
                     && tree.search("Cherry")
                     && tree.search("Mango")
                     && tree.search("Orange")
                     && !tree.search("apple")
                     && tree.height() == 3;
    PrintTestResult("String values", passed);
}

void sBTreeTester::TestTemplateCustomType()
{
    SBTreeT<Employee> tree;
    for (int id = 1; id <= 7; ++id)
    {
        tree.insert(Employee(id, "Employee"));
    }
    tree.remove(Employee(4, "")); // Root with two children, matched by id only

    const bool passed = !tree.search(Employee(4, "Employee"))
                     && tree.search(Employee(1, ""))
                     && tree.search(Employee(5, ""))
                     && tree.search(Employee(7, ""))
                     && tree.height() == 3;
    PrintTestResult("Custom type with only operator<", passed);
}

void sBTreeTester::TestTemplateRemoval()
{
    SBTreeT<int> tree;
    for (int i = 1; i <= 7; ++i)
    {
        tree.insert(i);
    }

    tree.remove(1);  // Leaf
    tree.remove(2);  // Node with one child
    tree.remove(4);  // Node with two children
    tree.remove(99); // Missing value

    const bool passed = !tree.search(1)
                     && !tree.search(2)
                     && !tree.search(4)
                     && tree.search(3)
                     && tree.search(5)
                     && tree.search(6)
                     && tree.search(7)
                     && tree.height() == 3;
    PrintTestResult("Removal", passed);
}

void sBTreeTester::TestTemplateHeightAndBalancing()
{
    // Each order triggers one of the four rotation cases
    const int orders[4][3] = {
        {3, 2, 1}, // Left-left
        {3, 1, 2}, // Left-right
        {1, 2, 3}, // Right-right
        {1, 3, 2}  // Right-left
    };

    bool passed = true;
    for (const auto& order : orders)
    {
        SBTreeT<int> tree;
        for (int val : order)
        {
            tree.insert(val);
        }
        passed = passed
              && tree.height() == 2
              && tree.search(1)
              && tree.search(2)
              && tree.search(3);
    }

    SBTreeT<int> ascendingTree;
    SBTreeT<int> descendingTree;
    for (int i = 1; i <= 1000; ++i)
    {
        ascendingTree.insert(i);
        descendingTree.insert(1001 - i);
    }

    // An AVL tree of 1000 nodes is at most 14 high
    passed = passed
          && ascendingTree.height() <= 14
          && descendingTree.height() <= 14;
    PrintTestResult("Height and AVL balancing", passed);
}

void sBTreeTester::TestTemplateMixedOperations()
{
    const int kRange = 200;
    SBTreeT<int> tree;
    std::set<int> expected;
    std::mt19937 generator(12345); // Fixed seed keeps failures reproducible

    bool passed = true;
    for (int step = 0; step < 2000 && passed; ++step)
    {
        const int val = static_cast<int>(generator() % kRange);
        if (generator() % 2 == 0)
        {
            tree.insert(val);
            expected.insert(val);
        }
        else
        {
            tree.remove(val);
            expected.erase(val);
        }

        for (int i = 0; i < kRange && passed; ++i)
        {
            passed = tree.search(i) == (expected.count(i) != 0);
        }

        // An AVL tree of up to 200 nodes is at most 10 high
        passed = passed
              && tree.isEmpty() == expected.empty()
              && tree.height() <= 10;
    }
    PrintTestResult("Mixed operations match std::set", passed);
}

void sBTreeTester::TestTemplateClear()
{
    SBTreeT<int> tree;
    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.clear();

    const bool cleared = tree.isEmpty()
                      && tree.height() == 0
                      && !tree.search(10);

    tree.insert(40);
    tree.insert(50);
    const bool reusable = !tree.isEmpty()
                       && tree.search(40)
                       && tree.search(50)
                       && !tree.search(10);

    PrintTestResult("Clear and reuse", cleared && reusable);
}

void sBTreeTester::TestTemplateNodeCleanup()
{
    InstanceCounter::s_iAlive = 0;
    bool passed = true;
    {
        SBTreeT<InstanceCounter> tree;
        for (int i = 1; i <= 50; ++i)
        {
            tree.insert(InstanceCounter(i));
        }
        tree.insert(InstanceCounter(25)); // Duplicate
        passed = InstanceCounter::s_iAlive == 50;

        for (int i = 1; i <= 20; ++i)
        {
            tree.remove(InstanceCounter(i));
        }
        passed = passed && InstanceCounter::s_iAlive == 30;
    }

    // The destructor must free the remaining nodes
    passed = passed && InstanceCounter::s_iAlive == 0;
    PrintTestResult("Node cleanup", passed);
}

void sBTreeTester::RunAllTests()
{
    std::cout << "\n==============================\n";
    std::cout << "Running all SBTree tests...\n";
    std::cout << "==============================\n";

    TestEmptyTree();
    TestInsertion();
    TestSearch();
    TestRemoval();
    TestHeightAndBalancing();
    TestClear();

    std::cout << "\n==============================\n";
    std::cout << "All SBTree tests completed.\n";
    std::cout << "==============================\n";

    std::cout << "\n==============================\n";
    std::cout << "Running all SBTreeT tests...\n";
    std::cout << "==============================\n";

    TestTemplateEmptyTree();
    TestTemplateInsertion();
    TestTemplateStrings();
    TestTemplateCustomType();
    TestTemplateRemoval();
    TestTemplateHeightAndBalancing();
    TestTemplateMixedOperations();
    TestTemplateClear();
    TestTemplateNodeCleanup();

    std::cout << "\n==============================\n";
    std::cout << "All SBTreeT tests completed.\n";
    std::cout << "==============================\n";
}
