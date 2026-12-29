/*
 * File: sBTreeTester.h
 * Author: Soumyajit C
 * Description: Declaration of the SBTree and SBTreeT tester class used by the application.
 */

#pragma once

#include "DSAExportMacro.h"
#include "ITestRunner.h"

/**
 * @class sBTreeTester
 * @brief Implements ITestRunner to run the SBTree and SBTreeT test suites.
 */
class sBTreeTester : public ITestRunner
{
public:
    /**
     * @brief Executes all SBTree and SBTreeT tests.
     */
    void RunAllTests() override;

private:
    // SBTree
    void TestEmptyTree();
    void TestInsertion();
    void TestSearch();
    void TestRemoval();
    void TestHeightAndBalancing();
    void TestClear();

    // SBTreeT
    void TestTemplateEmptyTree();
    void TestTemplateInsertion();
    void TestTemplateStrings();
    void TestTemplateCustomType();
    void TestTemplateRemoval();
    void TestTemplateHeightAndBalancing();
    void TestTemplateMixedOperations();
    void TestTemplateClear();
    void TestTemplateNodeCleanup();
};
