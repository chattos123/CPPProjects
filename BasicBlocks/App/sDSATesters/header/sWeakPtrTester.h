/*
 * File: sWeakPtrTester.h
 * Author: Soumyajit C
 * Description: Declaration of the SimpleWeakPtr tester class used by the application.
 */

#pragma once

#include "ITestRunner.h"

/**
 * @class sWeakPtrTester
 * @brief Implements ITestRunner to run the SimpleWeakPtr tests.
 */
class sWeakPtrTester : public ITestRunner
{
public:
    /**
     * @brief Executes all SimpleWeakPtr tests.
     */
    void RunAllTests() override;

private:
    /**
     * @brief Tests a weak pointer that observes nothing.
     */
    void TestEmptyPointer();

    /**
     * @brief Tests that observing does not change the number of owners.
     */
    void TestObserve();

    /**
     * @brief Tests copying weak pointers.
     */
    void TestCopy();

    /**
     * @brief Tests that moving a weak pointer empties the source.
     */
    void TestMove();

    /**
     * @brief Tests that lock() returns a pointer to the observed object.
     */
    void TestLockAccess();

    /**
     * @brief Tests that lock() adds one owner and does not leak the object.
     */
    void TestLockOwnership();

    /**
     * @brief Tests that a weak pointer expires when the last owner is gone.
     */
    void TestOutlivesOwner();
};
