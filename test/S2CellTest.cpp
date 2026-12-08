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
  EXPECT_FALSE(cell.is_valid());
  EXPECT_EQ(0u, cell.get_id());
  EXPECT_EQ("X", cell.get_token());
  EXPECT_FALSE(cell.get_parent().is_valid());
  EXPECT_TRUE(cell.get_children().empty());
}

TEST(S2CELL, out_of_range_input_is_invalid) {
  EXPECT_FALSE(S2Cell(6, 0, 0, 0).is_valid());
  EXPECT_FALSE(S2Cell(0, 1, 0, 0).is_valid());
  EXPECT_FALSE(S2Cell(0, 0, 1, 0).is_valid());
  EXPECT_FALSE(S2Cell(0, 4, 0, 2).is_valid());
  EXPECT_FALSE(S2Cell(0, 0, 4, 2).is_valid());
  EXPECT_FALSE(S2Cell(0, 0, 0, 31).is_valid());
  EXPECT_TRUE(S2Cell(5, 3, 3, 2).is_valid());
  EXPECT_TRUE(S2Cell(5, (1u << 30) - 1, (1u << 30) - 1, 30).is_valid());
}

TEST(S2CELL, a_face_has_the_id_and_token_s2_gives_it) {
  EXPECT_EQ(0x1000000000000000ull, S2Cell(0, 0, 0, 0).get_id());
  EXPECT_EQ(0x3000000000000000ull, S2Cell(1, 0, 0, 0).get_id());
  EXPECT_EQ(0xB000000000000000ull, S2Cell(5, 0, 0, 0).get_id());
  EXPECT_EQ("1", S2Cell(0, 0, 0, 0).get_token());
  EXPECT_EQ("3", S2Cell(1, 0, 0, 0).get_token());
  EXPECT_EQ("b", S2Cell(5, 0, 0, 0).get_token());
  EXPECT_TRUE(S2Cell(2, 0, 0, 0).is_face());
  EXPECT_FALSE(S2Cell(2, 0, 0, 1).is_face());
}

TEST(S2CELL, a_leaf_cell_has_the_token_s2_documents) {
  // The leaf cell S2's documentation shows for this point in Bavaria.
  const S2Cell cell =
      S2Cell::from_geo_coordinate(at(11.770681595, 49.703498679), 30);
  EXPECT_EQ("47a1cbd595522b39", cell.get_token());
  EXPECT_EQ(0x47a1cbd595522b39ull, cell.get_id());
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
    ASSERT_TRUE(cell.is_valid());
    ASSERT_EQ(cell, S2Cell::from_id(cell.get_id())) << cell;
    ASSERT_EQ(cell, S2Cell::from_token(cell.get_token())) << cell;
  }
}

TEST(S2CELL, a_token_ignores_case) {
  const S2Cell cell = S2Cell::from_token("47A1CBD595522B39");
  EXPECT_TRUE(cell.is_valid());
  EXPECT_EQ(30u, cell.get_level());
  EXPECT_EQ("47a1cbd595522b39", cell.get_token());
}

TEST(S2CELL, bad_ids_and_tokens_are_invalid) {
  EXPECT_FALSE(S2Cell::from_id(0).is_valid());
  EXPECT_FALSE(S2Cell::from_id(0xC000000000000000ull).is_valid());  // face 6
  EXPECT_FALSE(S2Cell::from_id(0xE000000000000000ull).is_valid());  // face 7
  EXPECT_FALSE(
      S2Cell::from_id(0x2000000000000000ull).is_valid());  // odd marker
  EXPECT_FALSE(S2Cell::from_token("").is_valid());
  EXPECT_FALSE(S2Cell::from_token("X").is_valid());
  EXPECT_FALSE(S2Cell::from_token("47a1cbd595522b390").is_valid());
  EXPECT_FALSE(S2Cell::from_token("47a1cbg").is_valid());
}

TEST(S2CELL, a_coordinate_lands_in_the_cell_that_holds_it) {
  const GeoCoordinate2d london = at(-0.1278, 51.5074);
  for (std::uint8_t level = 0; level <= 30; ++level) {
    const S2Cell cell = S2Cell::from_geo_coordinate(london, level);
    ASSERT_TRUE(cell.is_valid());
    EXPECT_EQ(level, cell.get_level());
    if (level > 0) {
      EXPECT_EQ(
          cell.get_parent(), S2Cell::from_geo_coordinate(london, level - 1));
    }
  }
  EXPECT_FALSE(S2Cell::from_geo_coordinate(london, 31).is_valid());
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
        S2Cell::from_geo_coordinate(
            cell.get_center(), static_cast<std::uint8_t>(level)))
        << cell;
  }
}

TEST(S2CELL, a_face_has_no_parent_and_a_leaf_no_children) {
  EXPECT_FALSE(S2Cell(3, 0, 0, 0).get_parent().is_valid());
  EXPECT_TRUE(S2Cell(3, 0, 0, 30).get_children().empty());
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
    const std::vector<S2Cell> children = parent.get_children();
    ASSERT_EQ(4u, children.size());
    std::set<std::string> tokens;
    for (std::size_t index = 0; index < children.size(); ++index) {
      EXPECT_EQ(parent, children[index].get_parent());
      EXPECT_TRUE(parent.contains(children[index]));
      EXPECT_EQ(level + 1u, children[index].get_level());
      tokens.insert(children[index].get_token());
      if (index > 0) {
        EXPECT_LT(children[index - 1].get_id(), children[index].get_id());
      }
    }
    EXPECT_EQ(4u, tokens.size());
  }
}

TEST(S2CELL, an_ancestor_is_found_by_level) {
  const S2Cell cell(2, 5, 6, 3);
  EXPECT_EQ(cell, cell.get_ancestor(3));
  EXPECT_EQ(S2Cell(2, 2, 3, 2), cell.get_ancestor(2));
  EXPECT_EQ(S2Cell(2, 0, 0, 0), cell.get_ancestor(0));
  EXPECT_FALSE(cell.get_ancestor(4).is_valid());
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
  const S2Cell child = parent.get_children()[2];
  const S2Cell sibling(4, 3, 3, 2);
  EXPECT_LT(parent.get_ancestor(0), parent);
  // An id sorts between the first and last leaf of its subtree, so the
  // parent's neighbours in the id order are either side of every descendant.
  EXPECT_TRUE(
      (parent < sibling && child < sibling) ||
      (sibling < parent && sibling < child));
}

TEST(S2CELL, a_cell_converts_to_a_quad_key_of_the_same_grid_position) {
  const S2Cell cell(3, 340, 511, 10);
  const QuadKey key = cell.to_quad_key(Type::Bing);
  EXPECT_EQ(Type::Bing, key.get_type());
  EXPECT_EQ(340u, key.get_row());
  EXPECT_EQ(511u, key.get_col());
  EXPECT_EQ(10u, key.get_depth());
  EXPECT_EQ(cell, S2Cell::from_quad_key(3, key));
}

TEST(S2CELL, each_face_is_a_whole_quad_key_grid) {
  // The same QuadKey names a different cell on each face.
  const QuadKey key(Type::Bing, 5, 2, 4);
  std::set<std::uint64_t> ids;
  for (unsigned face = 0; face < 6; ++face) {
    const S2Cell cell = S2Cell::from_quad_key(face, key);
    ASSERT_TRUE(cell.is_valid());
    EXPECT_EQ(face, cell.get_face());
    EXPECT_EQ(key, cell.to_quad_key(Type::Bing));
    ids.insert(cell.get_id());
  }
  EXPECT_EQ(6u, ids.size());
}

TEST(S2CELL, a_cell_deeper_than_the_quad_key_type_allows_does_not_convert) {
  ASSERT_EQ(23u, QuadKey::max_depth(Type::Bing));
  EXPECT_EQ(
      Type::Bing, S2Cell(0, 0, 0, 23).to_quad_key(Type::Bing).get_type());
  EXPECT_EQ(
      Type::None, S2Cell(0, 0, 0, 24).to_quad_key(Type::Bing).get_type());
  EXPECT_EQ(
      Type::None, S2Cell(0, 0, 0, 30).to_quad_key(Type::Bing).get_type());
  EXPECT_EQ(
      Type::None, S2Cell(0, 0, 0, 16).to_quad_key(Type::Morton).get_type());
  EXPECT_EQ(Type::None, S2Cell().to_quad_key(Type::Bing).get_type());
}

TEST(S2CELL, a_bad_face_or_key_does_not_convert_back) {
  const QuadKey key(Type::Bing, 1, 1, 2);
  EXPECT_FALSE(S2Cell::from_quad_key(6, key).is_valid());
  EXPECT_FALSE(S2Cell::from_quad_key(0, QuadKey()).is_valid());
}
}  // namespace quad_keys
