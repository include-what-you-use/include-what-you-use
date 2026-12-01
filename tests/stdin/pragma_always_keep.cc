//===--- pragma_always_keep.cc - test input file for iwyu -----------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

// IWYU_ARGS: -I .

// IWYU pragma: always_keep

// Tests always_keep pragmas in the input and in a header it #includes.

#include "tests/stdin/pragma_always_keep-d1.h"
