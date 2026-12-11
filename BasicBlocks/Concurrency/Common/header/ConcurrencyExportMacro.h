/**
 * @file ExportMacro.h
 * @brief Macro definitions for cross-platform dynamic library export/import symbols.
 * @author Soumyajit C
 * @date 2026
 * 
 * @remark Handles DLL export/import linkage specifications for Windows builds 
 *         (_declspec(dllexport/dllimport)) as well as default symbol visibility 
 *         for GCC/Clang compilers on Posix environments.
 */

#ifndef CONCURRENCY_EXPORT_MACRO_H
#define CONCURRENCY_EXPORT_MACRO_H

#if defined(_WIN32) || defined(__CYGWIN__)
    #ifdef BUILDING_CONCURRENCY_DLL
        #define CONCURRENT_API __declspec(dllexport)
    #else
        #define CONCURRENT_API __declspec(dllimport)
    #endif
#else
    #if defined(__GNUC__) && __GNUC__ >= 4
        #define CONCURRENT_API __attribute__((visibility("default")))
    #else
        #define CONCURRENT_API
    #endif
#endif

#endif // CONCURRENCY_EXPORT_MACRO_H