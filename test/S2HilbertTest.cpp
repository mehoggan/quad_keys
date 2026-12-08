#include <gtest/gtest.h>

#include <cstdint>
#include <cstdlib>
#include <set>

#include "quad_keys/S2Hilbert.h"

namespace quad_keys {
namespace {
std::uint64_t cells_across(unsigned level) {
  return std::uint64_t{1} << level;
}
}  // namespace

TEST(S2HILBERT, level_zero_has_one_cell_at_position_zero) {
  for (unsigned face = 0; face < s2_hilbert::face_count; ++face) {
    EXPECT_EQ(0u, s2_hilbert::position_from_ij(face, 0, 0, 0));
  }
}

TEST(S2HILBERT, level_one_visits_an_even_face_as_a_u_shape) {
  // Face 0 runs (0,0), (0,1), (1,1), (1,0).
  EXPECT_EQ(0u, s2_hilbert::position_from_ij(0, 0, 0, 1));
  EXPECT_EQ(1u, s2_hilbert::position_from_ij(0, 0, 1, 1));
  EXPECT_EQ(2u, s2_hilbert::position_from_ij(0, 1, 1, 1));
  EXPECT_EQ(3u, s2_hilbert::position_from_ij(0, 1, 0, 1));
}

TEST(S2HILBERT, level_one_visits_an_odd_face_with_its_axes_swapped) {
  // Face 1 runs (0,0), (1,0), (1,1), (0,1).
  EXPECT_EQ(0u, s2_hilbert::position_from_ij(1, 0, 0, 1));
  EXPECT_EQ(1u, s2_hilbert::position_from_ij(1, 1, 0, 1));
  EXPECT_EQ(2u, s2_hilbert::position_from_ij(1, 1, 1, 1));
  EXPECT_EQ(3u, s2_hilbert::position_from_ij(1, 0, 1, 1));
}

TEST(S2HILBERT, every_cell_has_its_own_position_and_it_round_trips) {
  for (unsigned face = 0; face < s2_hilbert::face_count; ++face) {
    for (unsigned level = 0; level <= 6; ++level) {
      std::set<std::uint64_t> seen;
      for (std::uint32_t i = 0; i < cells_across(level); ++i) {
        for (std::uint32_t j = 0; j < cells_across(level); ++j) {
          const std::uint64_t position =
              s2_hilbert::position_from_ij(face, i, j, level);
          ASSERT_LT(position, cells_across(level) * cells_across(level));
          ASSERT_TRUE(seen.insert(position).second);

          std::uint32_t back_i = 0;
          std::uint32_t back_j = 0;
          s2_hilbert::ij_from_position(face, position, level, back_i, back_j);
          ASSERT_EQ(i, back_i);
          ASSERT_EQ(j, back_j);
        }
      }
      EXPECT_EQ(cells_across(level) * cells_across(level), seen.size());
    }
  }
}

TEST(S2HILBERT, neighbors_along_the_curve_touch) {
  // The point of a Hilbert curve: cells numbered one apart share an edge.
  for (unsigned face = 0; face < s2_hilbert::face_count; ++face) {
    const unsigned level = 5;
    std::uint32_t last_i = 0;
    std::uint32_t last_j = 0;
    s2_hilbert::ij_from_position(face, 0, level, last_i, last_j);
    for (std::uint64_t position = 1;
         position < cells_across(level) * cells_across(level);
         ++position) {
      std::uint32_t i = 0;
      std::uint32_t j = 0;
      s2_hilbert::ij_from_position(face, position, level, i, j);
      const int distance =
          std::abs(static_cast<int>(i) - static_cast<int>(last_i)) +
          std::abs(static_cast<int>(j) - static_cast<int>(last_j));
      ASSERT_EQ(1, distance) << "face " << face << " position " << position;
      last_i = i;
      last_j = j;
    }
  }
}

TEST(S2HILBERT, a_cells_children_extend_its_position_by_two_bits) {
  for (unsigned face = 0; face < s2_hilbert::face_count; ++face) {
    const unsigned level = 4;
    for (std::uint32_t i = 0; i < cells_across(level); ++i) {
      for (std::uint32_t j = 0; j < cells_across(level); ++j) {
        const std::uint64_t parent =
            s2_hilbert::position_from_ij(face, i, j, level);
        for (std::uint32_t di = 0; di < 2; ++di) {
          for (std::uint32_t dj = 0; dj < 2; ++dj) {
            const std::uint64_t child = s2_hilbert::position_from_ij(
                face, 2 * i + di, 2 * j + dj, level + 1);
            ASSERT_EQ(parent, child >> 2);
          }
        }
      }
    }
  }
}

TEST(S2HILBERT, the_deepest_level_round_trips) {
  const std::uint32_t i = 0x2468ACE1u & 0x3FFFFFFFu;
  const std::uint32_t j = 0x13579BDFu & 0x3FFFFFFFu;
  for (unsigned face = 0; face < s2_hilbert::face_count; ++face) {
    const std::uint64_t position =
        s2_hilbert::position_from_ij(face, i, j, s2_hilbert::max_level);
    std::uint32_t back_i = 0;
    std::uint32_t back_j = 0;
    s2_hilbert::ij_from_position(
        face, position, s2_hilbert::max_level, back_i, back_j);
    EXPECT_EQ(i, back_i);
    EXPECT_EQ(j, back_j);
  }
}
}  // namespace quad_keys
