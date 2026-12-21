//===--- no_fwd_decls.h - test input file for iwyu ------------------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

#include "tests/cxx/no_fwd_decls-d1.h"

class HasSameFileExportedFwd;  // IWYU pragma: export

// '-i1.h' is not needed here because the exported fwd-decl above is enough.
void TakeHasSameFileExportedFwdPtr(HasSameFileExportedFwd*);

// IWYU should not suggest '-i1.h' for the exported forward-declaration because
// the definition from '-i2.h' is necessary and sufficient.
// IWYU: HasExportedFwd needs a declaration
inline void UseHasExportedFwd(HasExportedFwd* phef) {
  // IWYU: HasExportedFwd is...*-i2.h
  (void)sizeof(*phef);
}

// IWYU should not remove this because it is the only declaration of this class.
inline namespace inl {
class SameFileDeclFromInlineNS;
}

void TakeSameFileDeclFromInlineNSPtr(SameFileDeclFromInlineNS*);

/**** IWYU_SUMMARY

tests/cxx/no_fwd_decls.h should add these lines:
#include "tests/cxx/no_fwd_decls-i2.h"

tests/cxx/no_fwd_decls.h should remove these lines:
- #include "tests/cxx/no_fwd_decls-d1.h"  // lines XX-XX

The full include-list for tests/cxx/no_fwd_decls.h:
#include "tests/cxx/no_fwd_decls-i2.h"  // for HasExportedFwd
class HasSameFileExportedFwd;  // lines XX-XX
namespace inl { class SameFileDeclFromInlineNS; }  // lines XX-XX

***** IWYU_SUMMARY */
