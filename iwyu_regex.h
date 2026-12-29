//===--- iwyu_regex.h - iwyu regex implementation -------------------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

#ifndef INCLUDE_WHAT_YOU_USE_IWYU_REGEX_H_
#define INCLUDE_WHAT_YOU_USE_IWYU_REGEX_H_

#include <regex>
#include <string>
#include <variant>

#include "llvm/Support/Regex.h"

namespace llvm {
class StringRef;
}

namespace include_what_you_use {

enum class RegexDialect { LLVM = 0, ECMAScript = 1 };

// Parse dialect string to enum.
bool ParseRegexDialect(const char* str, RegexDialect* dialect);

// A sum type wrapper over extensible regex dialects with uniform full-match and
// replacement semantics.
class IwyuRegex {
 public:
  // Returns a compiled regular expression for dialect.
  static IwyuRegex Compile(RegexDialect dialect, llvm::StringRef pattern);

  ~IwyuRegex() = default;
  IwyuRegex(IwyuRegex&&) = default;
  IwyuRegex& operator=(IwyuRegex&&) = default;
  // No need for copy semantics yet, so disable until we have no choice.
  IwyuRegex(const IwyuRegex&) = delete;
  IwyuRegex& operator=(const IwyuRegex&) = delete;

  // Returns true if str matches regular expression pattern. Uses full-match
  // semantics.
  bool Match(llvm::StringRef str) const;

  // Returns input string with the first match of pattern replaced. Uses
  // full-match semantics.
  std::string Replace(llvm::StringRef str, llvm::StringRef replacement) const;

 private:
  using EngineType = std::variant<llvm::Regex, std::regex>;
  explicit IwyuRegex(EngineType engine);

  EngineType engine_;
};

}  // namespace include_what_you_use

#endif  // INCLUDE_WHAT_YOU_USE_IWYU_REGEX_H_
