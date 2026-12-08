// Checks the cells against Google's S2 library, the reference. This file is
// only built when configure finds that library; quad_keys itself never
// depends on it.
#include <gtest/gtest.h>

#include <s2/s2cell_id.h>
#include <s2/s2latlng.h>

#include <cmath>
#include <cstdint>
#include <random>
#include <vector>

#include "quad_keys/GeoCoordinate2d.h"
#include "quad_keys/S2Cell.h"

namespace quad_keys {
namespace {
// Uniform over the sphere's surface, so the faces' corners and the poles'
// neighbourhoods get their share.
GeoCoordinate2d random_coordinate(std::mt19937_64& random) {
  std::uniform_real_distribution<double> unit(-1.0, 1.0);
  std::uniform_real_distribution<double> longitude(-180.0, 180.0);
  return GeoCoordinate2d(
      Longitude(longitude(random)),
      Latitude(std::asin(unit(random)) * 180.0 / 3.14159265358979323846));
}
}  // namespace

TEST(S2REFERENCE, a_coordinate_gets_the_same_cell_id_at_every_level) {
  std::mt19937_64 random(2026);
  for (int count = 0; count < 20000; ++count) {
    const GeoCoordinate2d coordinate = random_coordinate(random);
    const int level = static_cast<int>(random() % 31);
    const S2CellId theirs = S2CellId(S2LatLng::FromDegrees(
                                         coordinate.get_latitude().val(),
                                         coordinate.get_longitude().val()))
                                .parent(level);
    const S2Cell ours = S2Cell::from_geo_coordinate(
        coordinate, static_cast<std::uint8_t>(level));
    ASSERT_TRUE(ours.is_valid());
    ASSERT_EQ(theirs.id(), ours.get_id())
        << coordinate << " level " << level << "\nours " << ours.get_token()
        << " theirs " << theirs.ToToken();
    ASSERT_EQ(theirs.ToToken(), ours.get_token());
  }
}

TEST(S2REFERENCE, an_id_decodes_to_the_same_face_row_column_and_level) {
  std::mt19937_64 random(99);
  for (int count = 0; count < 20000; ++count) {
    const int level = static_cast<int>(random() % 31);
    const S2CellId theirs =
        S2CellId(
            S2LatLng::FromDegrees(
                std::asin(
                    std::uniform_real_distribution<double>(-1, 1)(random)) *
                    180.0 / 3.14159265358979323846,
                std::uniform_real_distribution<double>(-180, 180)(random)))
            .parent(level);
    const S2Cell ours = S2Cell::from_id(theirs.id());
    ASSERT_TRUE(ours.is_valid());
    ASSERT_EQ(theirs.face(), static_cast<int>(ours.get_face()));
    ASSERT_EQ(level, static_cast<int>(ours.get_level()));
    int i = 0;
    int j = 0;
    theirs.ToFaceIJOrientation(&i, &j, nullptr);
    const int shift = 30 - level;
    ASSERT_EQ(i >> shift, static_cast<int>(ours.get_col()));
    ASSERT_EQ(j >> shift, static_cast<int>(ours.get_row()));
  }
}

TEST(S2REFERENCE, children_are_the_same_cells_in_the_same_order) {
  std::mt19937_64 random(5);
  for (int count = 0; count < 2000; ++count) {
    const GeoCoordinate2d coordinate = random_coordinate(random);
    const int level = static_cast<int>(random() % 30);
    const S2CellId theirs = S2CellId(S2LatLng::FromDegrees(
                                         coordinate.get_latitude().val(),
                                         coordinate.get_longitude().val()))
                                .parent(level);
    const S2Cell ours = S2Cell::from_id(theirs.id());
    const std::vector<S2Cell> children = ours.get_children();
    ASSERT_EQ(4u, children.size());
    for (int index = 0; index < 4; ++index) {
      ASSERT_EQ(theirs.child(index).id(), children[index].get_id());
    }
    if (level > 0) {
      ASSERT_EQ(theirs.parent().id(), ours.get_parent().get_id());
    }
  }
}

TEST(S2REFERENCE, a_cells_center_is_where_s2_puts_it) {
  std::mt19937_64 random(31);
  for (int count = 0; count < 5000; ++count) {
    const GeoCoordinate2d coordinate = random_coordinate(random);
    const int level = static_cast<int>(random() % 31);
    const S2CellId theirs = S2CellId(S2LatLng::FromDegrees(
                                         coordinate.get_latitude().val(),
                                         coordinate.get_longitude().val()))
                                .parent(level);
    const S2LatLng center(theirs.ToPoint());
    const GeoCoordinate2d ours = S2Cell::from_id(theirs.id()).get_center();
    ASSERT_NEAR(center.lat().degrees(), ours.get_latitude().val(), 1e-7);
    // Longitude is meaningless at a pole and wraps at the antimeridian.
    if (std::fabs(center.lat().degrees()) < 89.999) {
      double delta =
          std::fabs(center.lng().degrees() - ours.get_longitude().val());
      if (delta > 180.0) {
        delta = 360.0 - delta;
      }
      ASSERT_NEAR(0.0, delta, 1e-7);
    }
  }
}
}  // namespace quad_keys
