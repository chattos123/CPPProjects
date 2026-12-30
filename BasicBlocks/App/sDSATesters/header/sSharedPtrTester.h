/*
 * File: sSharedPtrTester.h
 * Author: Soumyajit C
 * Description: Declaration of the SimpleSharedPtr tester class used by the application.
 */

#pragma once

#include "ITestRunner.h"

/**
 * @class sSharedPtrTester
 * @brief Implements ITestRunner to run the SimpleSharedPtr tests.
 */
class sSharedPtrTester : public ITestRunner
{
public:
    /**
     * @brief Executes all SimpleSharedPtr tests.
     */
    void RunAllTests() override;

private:
    /**
     * @brief Tests empty pointers, including one constructed from nullptr.
     */
    void TestEmptyPointer();

    /**
     * @brief Tests that a single owner deletes the object when it goes out of scope.
     */
    void TestOwnership();

    /**
     * @brief Tests operator*, operator-> and Get().
     */
    void TestAccess();

    /**
     * @brief Tests that copies share the object and the last owner deletes it.
     */
    void TestCopyConstructor();

    /**
     * @brief Tests that copy assignment releases the old object and shares the new one.
     */
    void TestCopyAssignment();

    /**
     * @brief Tests that move assignment transfers ownership without changing the count.
     */
    void TestMoveAssignment();

    /**
     * @brief Tests that moving transfers ownership without changing the count.
     */
    void TestMoveConstructor();

    /**
     * @brief Tests head = head->m_next, by copy and by move, on a linked list.
     */
    void TestNestedAssignment();
};
