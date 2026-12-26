//===--- specialization_provider-i4.h - test input ------------------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

#pragma once

#include "tests/cxx/specialization_provider-i1.h"
#include "tests/cxx/specialization_provider-i5.h"

extern template struct Box<Payload>;
