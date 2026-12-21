//===--- inline_namespace.h - test input file for iwyu --------------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

#ifndef INCLUDE_WHAT_YOU_USE_TESTS_CXX_INLINE_NAMESPACE_H_
#define INCLUDE_WHAT_YOU_USE_TESTS_CXX_INLINE_NAMESPACE_H_

#include "tests/cxx/inline_namespace-d1.h"

// A forward-declare would typically be enough here, but the presence of the
// inline namespace xyz::v1 disqualifies forward declaration, and promotes it to
// a full use.

// IWYU: xyz::Foo is...*inline_namespace-i1.h
int Function(const xyz::Foo& foo);

// IWYU should not suggest '-i2.h' for the definition of Nested here.
// IWYU: xyz::Host is...*inline_namespace-i1.h
void TakeNestedPtr(xyz::Host::Nested*);

// IWYU should suggest '-i1.h' for the exported forward-declaration, not '-i2.h'
// for the definition.
// IWYU: xyz::ClassWithExportedFwdDecl1 needs a declaration
void TakeClassWithExportedFwdDecl1Ptr(xyz::ClassWithExportedFwdDecl1*);

inline namespace inl {
class SameFileExportedFwdDecl;  // IWYU pragma: export
}

// The definition from '-i2.h' is not needed: there is a fwd-decl above.
void TakeSameFileExportedFwdDeclPtr(SameFileExportedFwdDecl*);

// No need in the forward-declaration from '-i4.h' because the definition
// from '-i3.h' is required.
// IWYU: ClassWithExportedFwdDecl2 needs a declaration
inline void UseClassWithExportedFwdDecl2(ClassWithExportedFwdDecl2* pcwefd) {
  // IWYU: ClassWithExportedFwdDecl2 is...*-i3.h
  (void)sizeof(*pcwefd);
}

#endif  // INCLUDE_WHAT_YOU_USE_TESTS_CXX_INLINE_NAMESPACE_H_

/**** IWYU_SUMMARY

tests/cxx/inline_namespace.h should add these lines:
#include "tests/cxx/inline_namespace-i1.h"
#include "tests/cxx/inline_namespace-i3.h"

tests/cxx/inline_namespace.h should remove these lines:
- #include "tests/cxx/inline_namespace-d1.h"  // lines XX-XX

The full include-list for tests/cxx/inline_namespace.h:
#include "tests/cxx/inline_namespace-i1.h"  // for ClassWithExportedFwdDecl1 (ptr only), Foo, Host
#include "tests/cxx/inline_namespace-i3.h"  // for ClassWithExportedFwdDecl2
namespace inl { class SameFileExportedFwdDecl; }  // lines XX-XX

***** IWYU_SUMMARY */
