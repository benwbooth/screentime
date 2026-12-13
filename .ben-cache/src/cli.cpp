#include "ben_common.hpp"

ben::String cli__cli_subcommand(const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("cli__cli_subcommand", "/home/ben/src/benos/benlang/stdlib/cli.ben", 5);
  BEN_TRACE_LINE(6);
  if ((__ben_field_or_len(args) >= static_cast<int64_t>(2LL))) {
    return ben::get_idx<1>(args);
  }
  BEN_TRACE_LINE(8);
  return ben::String("");
}

bool cli__cli_has_flag(const ben::Array<ben::String>& args, const ben::String& flag) {
  BEN_TRACE_FN("cli__cli_has_flag", "/home/ben/src/benos/benlang/stdlib/cli.ben", 11);
  BEN_TRACE_LINE(12);
  { auto __ben_iter = args;
  for (const auto& a : __ben_iter) {
    if ((a == flag)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(15);
  return false;
}

ben::String cli__cli_flag_value(const ben::Array<ben::String>& args, const ben::String& flag, const ben::String& default_val) {
  BEN_TRACE_FN("cli__cli_flag_value", "/home/ben/src/benos/benlang/stdlib/cli.ben", 18);
  BEN_TRACE_LINE(19);
  auto eq_pfx = (ben::to_str(flag) + ben::String("="));
  BEN_TRACE_LINE(20);
  auto n = __ben_field_or_len(args);
  BEN_TRACE_LINE(21);
  int64_t i = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(22);
  while ((i < n)) {
    auto a = args[i];
    if (((a == flag) && ((i + static_cast<int64_t>(1LL)) < n))) {
      return args[(i + static_cast<int64_t>(1LL))];
    }
    if (ben::str_starts_with(a, eq_pfx)) {
      return string__strip_prefix(a, eq_pfx);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(29);
  return default_val;
}

ben::Array<ben::String> cli__cli_positionals(const ben::Array<ben::String>& args, int64_t start_idx) {
  BEN_TRACE_FN("cli__cli_positionals", "/home/ben/src/benos/benlang/stdlib/cli.ben", 32);
  BEN_TRACE_LINE(33);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(34);
  auto n = __ben_field_or_len(args);
  BEN_TRACE_LINE(35);
  auto i = start_idx;
  BEN_TRACE_LINE(36);
  while ((i < n)) {
    auto a = args[i];
    if ((!ben::str_starts_with(a, ben::String("-")))) {
      out.push_back(a);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(41);
  return out;
}

