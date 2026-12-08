#include "quad_keys/S2Hilbert.h"

namespace quad_keys {
namespace s2_hilbert {
namespace {
// An orientation is two flags. With the swap flag the curve runs with its
// two axes exchanged, and with the invert flag it is rotated half a turn.
constexpr int swap_flag = 1;
constexpr int invert_flag = 2;

// A cell's four children are numbered 0 to 3 along the curve, and a child
// is addressed as ij = 2 * i + j. In the canonical orientation the curve
// visits them as (0,0), (0,1), (1,1), (1,0).
constexpr int canonical_order[4] = {0, 1, 3, 2};

// How each child's orientation differs from its parent's, by the child's
// number along the curve: the first and last child turn the curve.
constexpr int orientation_change[4] = {
    swap_flag, 0, 0, swap_flag | invert_flag};

constexpr int apply_orientation(int ij, int orientation) {
  if ((orientation & swap_flag) != 0) {
    ij = ((ij & 1) << 1) | (ij >> 1);
  }
  if ((orientation & invert_flag) != 0) {
    ij ^= 3;
  }
  return ij;
}

// The child at the given number along the curve, as ij.
constexpr int child_ij(int orientation, int number) {
  return apply_orientation(canonical_order[number], orientation);
}

// The number along the curve of the child at ij.
constexpr int child_number(int orientation, int ij) {
  for (int number = 0; number < 4; ++number) {
    if (child_ij(orientation, number) == ij) {
      return number;
    }
  }
  return 0;
}

constexpr int starting_orientation(unsigned face) {
  return static_cast<int>(face & 1u) * swap_flag;
}
}  // namespace

std::uint64_t position_from_ij(
    unsigned face, std::uint32_t i, std::uint32_t j, unsigned level) {
  int orientation = starting_orientation(face);
  std::uint64_t position = 0;
  for (unsigned bit = level; bit > 0; --bit) {
    const unsigned shift = bit - 1;
    const int ij = static_cast<int>(((i >> shift) & 1u) << 1) |
        static_cast<int>((j >> shift) & 1u);
    const int number = child_number(orientation, ij);
    position = (position << 2) | static_cast<std::uint64_t>(number);
    orientation ^= orientation_change[number];
  }
  return position;
}

void ij_from_position(
    unsigned face,
    std::uint64_t position,
    unsigned level,
    std::uint32_t& out_i,
    std::uint32_t& out_j) {
  int orientation = starting_orientation(face);
  std::uint32_t i = 0;
  std::uint32_t j = 0;
  for (unsigned bit = level; bit > 0; --bit) {
    const int number = static_cast<int>((position >> (2 * (bit - 1))) & 3u);
    const int ij = child_ij(orientation, number);
    i = (i << 1) | static_cast<std::uint32_t>(ij >> 1);
    j = (j << 1) | static_cast<std::uint32_t>(ij & 1);
    orientation ^= orientation_change[number];
  }
  out_i = i;
  out_j = j;
}
}  // namespace s2_hilbert
}  // namespace quad_keys
