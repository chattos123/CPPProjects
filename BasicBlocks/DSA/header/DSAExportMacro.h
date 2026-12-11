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

#ifndef DSA_EXPORT_MACRO_H
#define DSA_EXPORT_MACRO_H

#if defined(_WIN32) || defined(__CYGWIN__)
    #ifdef BUILDING_DSA_DLL
        #define DSA_API __declspec(dllexport)
    #else
        #define DSA_API __declspec(dllimport)
    #endif
#else
    #if defined(__GNUC__) && __GNUC__ >= 4
        #define DSA_API __attribute__((visibility("default")))
    #else
        #define DSA_API
    #endif
#endif

#endif // DSA_EXPORT_MACRO_H