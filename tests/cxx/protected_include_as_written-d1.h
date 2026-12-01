//===--- protected_include_as_written-d1.h - test input file for iwyu -----===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

#include "protected_include_as_written-i1.h"  // IWYU pragma: export
#include "protected_include_as_written-i2.h"
#include "protected_include_as_written-i3.h"
#include "tests/cxx/direct.h"  // Unused, to show the full include-list.

/**** IWYU_SUMMARY

tests/cxx/protected_include_as_written-d1.h should add these lines:

tests/cxx/protected_include_as_written-d1.h should remove these lines:
- #include "tests/cxx/direct.h"  // lines XX-XX

The full include-list for tests/cxx/protected_include_as_written-d1.h:
#include "protected_include_as_written-i1.h"
#include "protected_include_as_written-i2.h"
#include "protected_include_as_written-i3.h"

***** IWYU_SUMMARY */
