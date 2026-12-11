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

#ifndef MATH_EXPORT_MACRO_H
#define MATH_EXPORT_MACRO_H

#pragma once

#if defined(_WIN32) || defined(__CYGWIN__)
    #ifdef SMATHLIB_EXPORTS   // <-- keep whatever #ifdef macro is currently on line 3 of your SMathLib.h
        #define SMATHLIB_API __declspec(dllexport)
    #else
        #define SMATHLIB_API __declspec(dllimport)
    #endif
#else
    #if defined(__GNUC__) && __GNUC__ >= 4
        #define SMATHLIB_API __attribute__((visibility("default")))
    #else
        #define SMATHLIB_API
    #endif
#endif

#endif // MATH_EXPORT_MACRO_H