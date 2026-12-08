#include <gtest/gtest.h>

#include <cstdint>
#include <random>

#include "quad_keys/QuadKey.h"
#include "quad_keys/QuadKeyTypes.h"
#include "quad_keys/QuadTreeCell.h"
#include "quad_keys/S2Cell.h"

namespace quad_keys {
namespace {
// The same members QuadKey has, without its base class.
struct QuadKeyLayout {
  Type m_type;
  std::uint32_t m_row;
  std::uint32_t m_col;
  std::uint8_t m_depth;
  System* m_impl;
};

const Type all_types[] = {
    Type::Bing, Type::LatLon, Type::Morton, Type::OsGeo, Type::UlpQnr};
}  // namespace

// A mapping system keeps many cells at once, so the shared base class must
// cost nothing.
static_assert(
    sizeof(QuadKey) == sizeof(QuadKeyLayout),
    "QuadTreeCell must not make QuadKey bigger");
static_assert(
    alignof(QuadKey) == alignof(QuadKeyLayout),
    "QuadTreeCell must not change QuadKey's alignment");
static_assert(sizeof(S2Cell) == sizeof(std::uint64_t), "S2Cell is its id");

TEST(QUADTREECELL, a_quad_key_is_a_quad_tree_cell_and_so_is_an_s2_cell) {
  EXPECT_TRUE((std::is_base_of<QuadTreeCell<QuadKey>, QuadKey>::value));
  EXPECT_TRUE((std::is_base_of<QuadTreeCell<S2Cell>, S2Cell>::value));
  EXPECT_TRUE(std::is_trivially_copyable<S2Cell>::value);
}

TEST(QUADTREECELL, cells_across_and_the_root_follow_the_depth) {
  const QuadKey root_key(Type::Bing, 0, 0, 0);
  EXPECT_TRUE(root_key.isRootCell());
  EXPECT_EQ(1u, root_key.getCellsAcross());
  const QuadKey key(Type::Bing, 5, 3, 3);
  EXPECT_FALSE(key.isRootCell());
  EXPECT_EQ(8u, key.getCellsAcross());

  EXPECT_TRUE(S2Cell(4, 0, 0, 0).isRootCell());
  EXPECT_EQ(1u << 30, S2Cell(4, 0, 0, 30).getCellsAcross());
}

TEST(QUADTREECELL, a_quad_keys_ancestors_agree_with_its_own_system) {
  std::mt19937_64 random(3);
  for (const Type type : all_types) {
    const unsigned max_depth = QuadKey::maxDepth(type);
    for (int count = 0; count < 500; ++count) {
      const std::uint8_t depth =
          static_cast<std::uint8_t>(1 + random() % max_depth);
      const QuadKey key(
          type,
          static_cast<std::uint32_t>(random() % QuadKey::maxRows(type, depth)),
          static_cast<std::uint32_t>(random() % QuadKey::maxCols(type, depth)),
          depth);
      if (key.getType() != type) {
        continue;
      }
      for (std::uint8_t delta = 1; delta <= depth; ++delta) {
        const QuadKey ancestor = key.getAncestor(delta);
        ASSERT_EQ(type, ancestor.getType()) << key << " delta " << +delta;
        const std::uint8_t ancestor_depth = depth - delta;
        ASSERT_EQ(ancestor.getRow(), key.getAncestorRow(ancestor_depth))
            << key << " delta " << +delta;
        ASSERT_EQ(ancestor.getCol(), key.getAncestorCol(ancestor_depth))
            << key << " delta " << +delta;
        ASSERT_TRUE(ancestor.contains(key)) << key << " delta " << +delta;
        if (delta > 0) {
          ASSERT_FALSE(key.contains(ancestor)) << key << " delta " << +delta;
        }
      }
      ASSERT_TRUE(key.contains(key));
    }
  }
}

TEST(QUADTREECELL, keys_of_different_types_never_contain_each_other) {
  const QuadKey bing(Type::Bing, 0, 0, 0);
  const QuadKey morton(Type::Morton, 0, 0, 1);
  EXPECT_FALSE(bing.contains(morton));
  EXPECT_FALSE(morton.contains(bing));
}

TEST(QUADTREECELL, a_sibling_does_not_contain_its_sibling) {
  const QuadKey left(Type::Bing, 1, 0, 2);
  const QuadKey right(Type::Bing, 1, 1, 2);
  EXPECT_FALSE(left.contains(right));
  EXPECT_FALSE(right.contains(left));
}

TEST(QUADTREECELL, an_s2_cells_fast_contains_agrees_with_the_shared_one) {
  std::mt19937_64 random(17);
  for (int count = 0; count < 20000; ++count) {
    const unsigned level_a = static_cast<unsigned>(random() % 7);
    const unsigned level_b = static_cast<unsigned>(random() % 7);
    const unsigned face_a = static_cast<unsigned>(random() % 2);
    const unsigned face_b = static_cast<unsigned>(random() % 2);
    const S2Cell a(
        face_a,
        static_cast<std::uint32_t>(random() % (1u << level_a)),
        static_cast<std::uint32_t>(random() % (1u << level_a)),
        static_cast<std::uint8_t>(level_a));
    const S2Cell b(
        face_b,
        static_cast<std::uint32_t>(random() % (1u << level_b)),
        static_cast<std::uint32_t>(random() % (1u << level_b)),
        static_cast<std::uint8_t>(level_b));
    ASSERT_EQ(a.QuadTreeCell<S2Cell>::contains(b), a.contains(b))
        << a << " / " << b;
  }
}

TEST(QUADTREECELL, an_s2_cells_depth_is_its_level) {
  const S2Cell cell(1, 3, 2, 5);
  EXPECT_EQ(5u, cell.getDepth());
  EXPECT_EQ(cell.getLevel(), cell.getDepth());
  EXPECT_FALSE(S2Cell(1, 3, 2, 5).isInSameTree(S2Cell(2, 3, 2, 5)));
  EXPECT_FALSE(S2Cell().isInSameTree(S2Cell()));
}
}  // namespace quad_keys
