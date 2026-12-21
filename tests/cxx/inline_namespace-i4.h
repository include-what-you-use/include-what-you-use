//===--- inline_namespace-i4.h - test input file for iwyu -----------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

#ifndef INCLUDE_WHAT_YOU_USE_TESTS_CXX_INLINE_NAMESPACE_I4_H_
#define INCLUDE_WHAT_YOU_USE_TESTS_CXX_INLINE_NAMESPACE_I4_H_

inline namespace inl {
class ClassWithExportedFwdDecl2;  // IWYU pragma: export
}  // namespace inl

#endif  // INCLUDE_WHAT_YOU_USE_TESTS_CXX_INLINE_NAMESPACE_I4_H_
