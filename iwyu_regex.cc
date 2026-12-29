//===--- iwyu_regex.cc - iwyu regex implementation ------------------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

#include "iwyu_regex.h"

#include <cstring>
#include <iterator>     // for back_inserter
#include <type_traits>  // for decay_t
#include <utility>      // for move

#include "iwyu_port.h"
#include "llvm/ADT/StringRef.h"

namespace include_what_you_use {

using llvm::StringRef;
using std::string;

namespace {

// Add ^...$ start/end anchoring if they don't already exist.
// This is useful to transform from search-inside-string semantics to match-
// whole-string semantics for regex implementations that don't support the
// latter.
string Anchored(StringRef pattern) {
  string res;
  res.reserve(pattern.size() + 2);
  if (!pattern.starts_with('^')) {
    res.push_back('^');
  }
  res.append(pattern.begin(), pattern.end());
  if (!pattern.ends_with('$')) {
    res.push_back('$');
  }
  return res;
}

}  // anonymous namespace

bool ParseRegexDialect(const char* str, RegexDialect* dialect) {
  if (strcmp(str, "llvm") == 0) {
    *dialect = RegexDialect::LLVM;
    return true;
  } else if (strcmp(str, "ecmascript") == 0) {
    *dialect = RegexDialect::ECMAScript;
    return true;
  }
  return false;
}

/*static*/
IwyuRegex IwyuRegex::Compile(RegexDialect dialect, StringRef pattern) {
  switch (dialect) {
    case RegexDialect::LLVM: {
      return IwyuRegex(llvm::Regex(Anchored(pattern)));
    }
    case RegexDialect::ECMAScript: {
      return IwyuRegex(
          std::regex(Anchored(pattern), std::regex_constants::ECMAScript));
    }
  }
  CHECK_UNREACHABLE_("Unexpected regex dialect");
}

/*explicit*/
IwyuRegex::IwyuRegex(EngineType engine) : engine_(std::move(engine)) {
}

bool IwyuRegex::Match(StringRef str) const {
  return std::visit(
      [&](const auto& r) -> bool {
        using T = std::decay_t<decltype(r)>;
        if constexpr (std::is_same_v<T, llvm::Regex>) {
          return r.match(str);
        } else if constexpr (std::is_same_v<T, std::regex>) {
          return std::regex_match(str.begin(), str.end(), r);
        } else {
          static_assert(false, "Unexpected regex engine");
        }
      },
      engine_);
}

string IwyuRegex::Replace(StringRef str, StringRef replacement) const {
  return std::visit(
      [&](const auto& r) -> string {
        using T = std::decay_t<decltype(r)>;
        if constexpr (std::is_same_v<T, llvm::Regex>) {
          return r.sub(replacement, str);
        } else if constexpr (std::is_same_v<T, std::regex>) {
          string res;
          res.reserve(str.size() + replacement.size());
          std::regex_replace(std::back_inserter(res), str.begin(), str.end(), r,
                             replacement.str(),
                             std::regex_constants::format_first_only);
          return res;
        } else {
          static_assert(false, "Unexpected regex engine");
        }
      },
      engine_);
}

}  // namespace include_what_you_use
