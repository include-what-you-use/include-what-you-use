//===--- associated_pragma_order.cc - test input file for iwyu ------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

// IWYU_ARGS: -I .

// Tests that a header's own associated header is analyzed before the header:
// the .h marks -d1.h as associated, so it inherits the #includes that IWYU
// wants in -d1.h.

#include "tests/cxx/associated_pragma_order.h"

/**** IWYU_SUMMARY

(tests/cxx/associated_pragma_order.cc has correct #includes/fwd-decls)

***** IWYU_SUMMARY */
