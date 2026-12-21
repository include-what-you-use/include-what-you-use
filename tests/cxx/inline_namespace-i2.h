//===--- inline_namespace-i2.h - test input file for iwyu -----------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

#ifndef INCLUDE_WHAT_YOU_USE_TESTS_CXX_INLINE_NAMESPACE_I2_H_
#define INCLUDE_WHAT_YOU_USE_TESTS_CXX_INLINE_NAMESPACE_I2_H_

#include "tests/cxx/inline_namespace-i1.h"

struct xyz::v1::Host::Nested {};

class xyz::v1::ClassWithExportedFwdDecl1 {};

inline namespace inl {
class SameFileExportedFwdDecl {};
}  // namespace inl

#endif  // INCLUDE_WHAT_YOU_USE_TESTS_CXX_INLINE_NAMESPACE_I2_H_
