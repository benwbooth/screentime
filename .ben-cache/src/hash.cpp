#include "ben_common.hpp"

ben::String hash__hex_digit(int64_t n) {
  BEN_TRACE_FN("hash__hex_digit", "/home/ben/src/benos/benlang/stdlib/hash.ben", 4);
  BEN_TRACE_LINE(5);
  auto digits = ben::String("0123456789abcdef");
  BEN_TRACE_LINE(6);
  auto idx = (n & static_cast<int64_t>(15LL));
  BEN_TRACE_LINE(7);
  return ben::str_from_byte(ben::str_byte_at(digits, idx));
}

ben::String hash__hex_u64(int64_t v) {
  BEN_TRACE_FN("hash__hex_u64", "/home/ben/src/benos/benlang/stdlib/hash.ben", 10);
  BEN_TRACE_LINE(11);
  auto out = ben::String("");
  BEN_TRACE_LINE(12);
  int64_t shift = static_cast<int64_t>(60LL);
  BEN_TRACE_LINE(13);
  while ((shift >= static_cast<int64_t>(0LL))) {
    auto nib = ((v >> shift) & static_cast<int64_t>(15LL));
    out += hash__hex_digit(nib);
    shift -= static_cast<int64_t>(4LL);
  }
  BEN_TRACE_LINE(17);
  return out;
}

int64_t hash__fnv1a_64(const ben::String& s) {
  BEN_TRACE_FN("hash__fnv1a_64", "/home/ben/src/benos/benlang/stdlib/hash.ben", 20);
  BEN_TRACE_LINE(21);
  int64_t h = static_cast<int64_t>(1469598103934665603LL);
  BEN_TRACE_LINE(22);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(23);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(24);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    h = (h ^ b);
    h = (h * static_cast<int64_t>(1099511628211LL));
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(29);
  return h;
}

ben::String hash__ca_hash_str(const ben::String& s) {
  BEN_TRACE_FN("hash__ca_hash_str", "/home/ben/src/benos/benlang/stdlib/hash.ben", 32);
  BEN_TRACE_LINE(33);
  return hash__hex_u64(hash__fnv1a_64(s));
}

ben::String hash__ca_hash_128(const ben::String& s) {
  BEN_TRACE_FN("hash__ca_hash_128", "/home/ben/src/benos/benlang/stdlib/hash.ben", 36);
  BEN_TRACE_LINE(37);
  auto h1 = hash__fnv1a_64(s);
  BEN_TRACE_LINE(38);
  auto h2 = hash__fnv1a_64((ben::String("benos:ca:v1:") + ben::to_str(s)));
  BEN_TRACE_LINE(39);
  return (ben::to_str(hash__hex_u64(h1)) + ben::to_str(hash__hex_u64(h2)));
}

