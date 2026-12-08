#include <gtest/gtest.h>

#include <cstdint>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "quad_keys/GeoCoordinate2d.h"
#include "quad_keys/QuadKey.h"
#include "quad_keys/QuadKeyTypes.h"
#include "quad_keys/S2Cell.h"

namespace quad_keys {
namespace {
GeoCoordinate2d at(double longitude, double latitude) {
  return GeoCoordinate2d(Longitude(longitude), Latitude(latitude));
}
}  // namespace

TEST(S2CELL, a_default_cell_is_invalid) {
  const S2Cell cell;
  EXPECT_FALSE(cell.isValid());
  EXPECT_EQ(0u, cell.getId());
  EXPECT_EQ("X", cell.getToken());
  EXPECT_FALSE(cell.getParent().isValid());
  EXPECT_TRUE(cell.getChildren().empty());
}

TEST(S2CELL, out_of_range_input_is_invalid) {
  EXPECT_FALSE(S2Cell(6, 0, 0, 0).isValid());
  EXPECT_FALSE(S2Cell(0, 1, 0, 0).isValid());
  EXPECT_FALSE(S2Cell(0, 0, 1, 0).isValid());
  EXPECT_FALSE(S2Cell(0, 4, 0, 2).isValid());
  EXPECT_FALSE(S2Cell(0, 0, 4, 2).isValid());
  EXPECT_FALSE(S2Cell(0, 0, 0, 31).isValid());
  EXPECT_TRUE(S2Cell(5, 3, 3, 2).isValid());
  EXPECT_TRUE(S2Cell(5, (1u << 30) - 1, (1u << 30) - 1, 30).isValid());
}

TEST(S2CELL, a_face_has_the_id_and_token_s2_gives_it) {
  EXPECT_EQ(0x1000000000000000ull, S2Cell(0, 0, 0, 0).getId());
  EXPECT_EQ(0x3000000000000000ull, S2Cell(1, 0, 0, 0).getId());
  EXPECT_EQ(0xB000000000000000ull, S2Cell(5, 0, 0, 0).getId());
  EXPECT_EQ("1", S2Cell(0, 0, 0, 0).getToken());
  EXPECT_EQ("3", S2Cell(1, 0, 0, 0).getToken());
  EXPECT_EQ("b", S2Cell(5, 0, 0, 0).getToken());
  EXPECT_TRUE(S2Cell(2, 0, 0, 0).isFace());
  EXPECT_FALSE(S2Cell(2, 0, 0, 1).isFace());
}

TEST(S2CELL, a_leaf_cell_has_the_token_s2_documents) {
  // The leaf cell S2's documentation shows for this point in Bavaria.
  const S2Cell cell =
      S2Cell::fromGeoCoordinate(at(11.770681595, 49.703498679), 30);
  EXPECT_EQ("47a1cbd595522b39", cell.getToken());
  EXPECT_EQ(0x47a1cbd595522b39ull, cell.getId());
}

TEST(S2CELL, ids_and_tokens_round_trip) {
  std::mt19937_64 random(7);
  for (int count = 0; count < 5000; ++count) {
    const unsigned level = static_cast<unsigned>(random() % 31);
    const std::uint64_t across = std::uint64_t{1} << level;
    const S2Cell cell(
        static_cast<unsigned>(random() % 6),
        static_cast<std::uint32_t>(random() % across),
        static_cast<std::uint32_t>(random() % across),
        static_cast<std::uint8_t>(level));
    ASSERT_TRUE(cell.isValid());
    ASSERT_EQ(cell, S2Cell::fromId(cell.getId())) << cell;
    ASSERT_EQ(cell, S2Cell::fromToken(cell.getToken())) << cell;
  }
}

TEST(S2CELL, a_token_ignores_case) {
  const S2Cell cell = S2Cell::fromToken("47A1CBD595522B39");
  EXPECT_TRUE(cell.isValid());
  EXPECT_EQ(30u, cell.getLevel());
  EXPECT_EQ("47a1cbd595522b39", cell.getToken());
}

TEST(S2CELL, bad_ids_and_tokens_are_invalid) {
  EXPECT_FALSE(S2Cell::fromId(0).isValid());
  EXPECT_FALSE(S2Cell::fromId(0xC000000000000000ull).isValid());  // face 6
  EXPECT_FALSE(S2Cell::fromId(0xE000000000000000ull).isValid());  // face 7
  EXPECT_FALSE(S2Cell::fromId(0x2000000000000000ull).isValid());  // odd marker
  EXPECT_FALSE(S2Cell::fromToken("").isValid());
  EXPECT_FALSE(S2Cell::fromToken("X").isValid());
  EXPECT_FALSE(S2Cell::fromToken("47a1cbd595522b390").isValid());
  EXPECT_FALSE(S2Cell::fromToken("47a1cbg").isValid());
}

TEST(S2CELL, a_coordinate_lands_in_the_cell_that_holds_it) {
  const GeoCoordinate2d london = at(-0.1278, 51.5074);
  for (std::uint8_t level = 0; level <= 30; ++level) {
    const S2Cell cell = S2Cell::fromGeoCoordinate(london, level);
    ASSERT_TRUE(cell.isValid());
    EXPECT_EQ(level, cell.getLevel());
    if (level > 0) {
      EXPECT_EQ(
          cell.getParent(), S2Cell::fromGeoCoordinate(london, level - 1));
    }
  }
  EXPECT_FALSE(S2Cell::fromGeoCoordinate(london, 31).isValid());
}

TEST(S2CELL, a_cells_center_lies_inside_the_cell) {
  std::mt19937_64 random(11);
  for (int count = 0; count < 2000; ++count) {
    const unsigned level = static_cast<unsigned>(random() % 31);
    const std::uint64_t across = std::uint64_t{1} << level;
    const S2Cell cell(
        static_cast<unsigned>(random() % 6),
        static_cast<std::uint32_t>(random() % across),
        static_cast<std::uint32_t>(random() % across),
        static_cast<std::uint8_t>(level));
    ASSERT_EQ(
        cell,
        S2Cell::fromGeoCoordinate(
            cell.getCenter(), static_cast<std::uint8_t>(level)))
        << cell;
  }
}

TEST(S2CELL, a_face_has_no_parent_and_a_leaf_no_children) {
  EXPECT_FALSE(S2Cell(3, 0, 0, 0).getParent().isValid());
  EXPECT_TRUE(S2Cell(3, 0, 0, 30).getChildren().empty());
}

TEST(S2CELL, children_come_in_curve_order_and_know_their_parent) {
  std::mt19937_64 random(13);
  for (int count = 0; count < 500; ++count) {
    const unsigned level = static_cast<unsigned>(random() % 30);
    const std::uint64_t across = std::uint64_t{1} << level;
    const S2Cell parent(
        static_cast<unsigned>(random() % 6),
        static_cast<std::uint32_t>(random() % across),
        static_cast<std::uint32_t>(random() % across),
        static_cast<std::uint8_t>(level));
    const std::vector<S2Cell> children = parent.getChildren();
    ASSERT_EQ(4u, children.size());
    std::set<std::string> tokens;
    for (std::size_t index = 0; index < children.size(); ++index) {
      EXPECT_EQ(parent, children[index].getParent());
      EXPECT_TRUE(parent.contains(children[index]));
      EXPECT_EQ(level + 1u, children[index].getLevel());
      tokens.insert(children[index].getToken());
      if (index > 0) {
        EXPECT_LT(children[index - 1].getId(), children[index].getId());
      }
    }
    EXPECT_EQ(4u, tokens.size());
  }
}

TEST(S2CELL, an_ancestor_is_found_by_level) {
  const S2Cell cell(2, 5, 6, 3);
  EXPECT_EQ(cell, cell.getAncestor(3));
  EXPECT_EQ(S2Cell(2, 2, 3, 2), cell.getAncestor(2));
  EXPECT_EQ(S2Cell(2, 0, 0, 0), cell.getAncestor(0));
  EXPECT_FALSE(cell.getAncestor(4).isValid());
}

TEST(S2CELL, containment_follows_the_hierarchy) {
  const S2Cell outer(1, 1, 1, 1);
  EXPECT_TRUE(outer.contains(outer));
  EXPECT_TRUE(outer.contains(S2Cell(1, 2, 3, 2)));
  EXPECT_FALSE(outer.contains(S2Cell(1, 0, 0, 2)));
  EXPECT_FALSE(outer.contains(S2Cell(2, 2, 3, 2)));
  EXPECT_FALSE(S2Cell(1, 2, 3, 2).contains(outer));
  EXPECT_FALSE(S2Cell().contains(outer));
}

TEST(S2CELL, a_cell_sorts_next_to_its_descendants) {
  const S2Cell parent(4, 3, 2, 2);
  const S2Cell child = parent.getChildren()[2];
  const S2Cell sibling(4, 3, 3, 2);
  EXPECT_LT(parent.getAncestor(0), parent);
  // An id sorts between the first and last leaf of its subtree, so the
  // parent's neighbours in the id order are either side of every descendant.
  EXPECT_TRUE(
      (parent < sibling && child < sibling) ||
      (sibling < parent && sibling < child));
}

TEST(S2CELL, a_cell_converts_to_a_quad_key_of_the_same_grid_position) {
  const S2Cell cell(3, 340, 511, 10);
  const QuadKey key = cell.toQuadKey(Type::Bing);
  EXPECT_EQ(Type::Bing, key.getType());
  EXPECT_EQ(340u, key.getRow());
  EXPECT_EQ(511u, key.getCol());
  EXPECT_EQ(10u, key.getDepth());
  EXPECT_EQ(cell, S2Cell::fromQuadKey(3, key));
}

TEST(S2CELL, each_face_is_a_whole_quad_key_grid) {
  // The same QuadKey names a different cell on each face.
  const QuadKey key(Type::Bing, 5, 2, 4);
  std::set<std::uint64_t> ids;
  for (unsigned face = 0; face < 6; ++face) {
    const S2Cell cell = S2Cell::fromQuadKey(face, key);
    ASSERT_TRUE(cell.isValid());
    EXPECT_EQ(face, cell.getFace());
    EXPECT_EQ(key, cell.toQuadKey(Type::Bing));
    ids.insert(cell.getId());
  }
  EXPECT_EQ(6u, ids.size());
}

TEST(S2CELL, a_cell_deeper_than_the_quad_key_type_allows_does_not_convert) {
  ASSERT_EQ(23u, QuadKey::maxDepth(Type::Bing));
  EXPECT_EQ(Type::Bing, S2Cell(0, 0, 0, 23).toQuadKey(Type::Bing).getType());
  EXPECT_EQ(Type::None, S2Cell(0, 0, 0, 24).toQuadKey(Type::Bing).getType());
  EXPECT_EQ(Type::None, S2Cell(0, 0, 0, 30).toQuadKey(Type::Bing).getType());
  EXPECT_EQ(Type::None, S2Cell(0, 0, 0, 16).toQuadKey(Type::Morton).getType());
  EXPECT_EQ(Type::None, S2Cell().toQuadKey(Type::Bing).getType());
}

TEST(S2CELL, a_bad_face_or_key_does_not_convert_back) {
  const QuadKey key(Type::Bing, 1, 1, 2);
  EXPECT_FALSE(S2Cell::fromQuadKey(6, key).isValid());
  EXPECT_FALSE(S2Cell::fromQuadKey(0, QuadKey()).isValid());
}
}  // namespace quad_keys
