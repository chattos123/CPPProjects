/*
 * File: sUniquePtrTester.h
 * Author: Soumyajit C
 * Description: Declaration of the SimpleUniquePtr tester class used by the application.
 */

#pragma once

#include "ITestRunner.h"

/**
 * @class sUniquePtrTester
 * @brief Implements ITestRunner to run the SimpleUniquePtr tests.
 */
class sUniquePtrTester : public ITestRunner
{
public:
    /**
     * @brief Executes all SimpleUniquePtr tests.
     */
    void RunAllTests() override;

private:
    /**
     * @brief Tests a pointer constructed without an object.
     */
    void TestEmptyPointer();

    /**
     * @brief Tests that the object is deleted once when the pointer goes out of scope.
     */
    void TestOwnership();

    /**
     * @brief Tests operator*, operator-> and Get().
     */
    void TestAccess();

    /**
     * @brief Tests that moving transfers ownership and empties the source.
     */
    void TestMoveConstructor();

    /**
     * @brief Tests that move assignment deletes the old object and takes the new one.
     */
    void TestMoveAssignment();

    /**
     * @brief Tests that Release() gives up ownership without deleting the object.
     */
    void TestRelease();

    /**
     * @brief Tests head = std::move(head->m_next) on a linked list.
     */
    void TestNestedAssignment();
};
