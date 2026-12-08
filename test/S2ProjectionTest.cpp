#include <gtest/gtest.h>

#include <cmath>
#include <cstdint>
#include <limits>

#include "quad_keys/GeoCoordinate2d.h"
#include "quad_keys/S2Projection.h"

namespace quad_keys {
namespace {
GeoCoordinate2d at(double longitude, double latitude) {
  return GeoCoordinate2d(Longitude(longitude), Latitude(latitude));
}
}  // namespace

TEST(S2PROJECTION, the_six_face_centers_are_where_the_axes_point) {
  struct Case {
    double m_longitude;
    double m_latitude;
    unsigned m_face;
  };
  const Case cases[] = {
      {0.0, 0.0, 0},
      {90.0, 0.0, 1},
      {0.0, 90.0, 2},
      {180.0, 0.0, 3},
      {-90.0, 0.0, 4},
      {0.0, -90.0, 5},
  };
  for (const Case& test_case : cases) {
    const s2_projection::FaceCoordinate result =
        s2_projection::face_coordinate_from_geo(
            at(test_case.m_longitude, test_case.m_latitude));
    EXPECT_EQ(test_case.m_face, result.m_face)
        << test_case.m_longitude << ", " << test_case.m_latitude;
    EXPECT_NEAR(0.5, result.m_s, 1e-12);
    EXPECT_NEAR(0.5, result.m_t, 1e-12);
  }
}

TEST(S2PROJECTION, a_face_covers_45_degrees_either_side_of_its_center) {
  // On face 0 the edge of the face along the equator is 45 degrees away.
  const s2_projection::FaceCoordinate inside =
      s2_projection::face_coordinate_from_geo(at(44.9, 0.0));
  EXPECT_EQ(0u, inside.m_face);
  EXPECT_GT(inside.m_s, 0.99);
  const s2_projection::FaceCoordinate beyond =
      s2_projection::face_coordinate_from_geo(at(45.1, 0.0));
  EXPECT_EQ(1u, beyond.m_face);
  EXPECT_LT(beyond.m_s, 0.01);
}

TEST(S2PROJECTION, coordinates_stay_inside_the_face) {
  for (int longitude = -180; longitude <= 180; longitude += 7) {
    for (int latitude = -90; latitude <= 90; latitude += 5) {
      const s2_projection::FaceCoordinate result =
          s2_projection::face_coordinate_from_geo(at(longitude, latitude));
      ASSERT_LT(result.m_face, 6u);
      ASSERT_GE(result.m_s, 0.0);
      ASSERT_LE(result.m_s, 1.0);
      ASSERT_GE(result.m_t, 0.0);
      ASSERT_LE(result.m_t, 1.0);
    }
  }
}

TEST(S2PROJECTION, a_coordinate_survives_the_round_trip) {
  for (double longitude = -179.5; longitude < 180.0; longitude += 3.7) {
    // The poles have no single longitude, so stop short of them.
    for (double latitude = -89.0; latitude < 89.5; latitude += 2.3) {
      const GeoCoordinate2d original = at(longitude, latitude);
      const GeoCoordinate2d back = s2_projection::geo_from_face_coordinate(
          s2_projection::face_coordinate_from_geo(original));
      ASSERT_NEAR(longitude, back.get_longitude().val(), 1e-9);
      ASSERT_NEAR(latitude, back.get_latitude().val(), 1e-9);
    }
  }
}

TEST(S2PROJECTION, the_poles_come_back_at_the_poles) {
  const GeoCoordinate2d north = s2_projection::geo_from_face_coordinate(
      s2_projection::face_coordinate_from_geo(at(30.0, 90.0)));
  EXPECT_NEAR(90.0, north.get_latitude().val(), 1e-9);
  const GeoCoordinate2d south = s2_projection::geo_from_face_coordinate(
      s2_projection::face_coordinate_from_geo(at(30.0, -90.0)));
  EXPECT_NEAR(-90.0, south.get_latitude().val(), 1e-9);
}

TEST(S2PROJECTION, leaf_indexes_cover_2_to_the_30_cells) {
  EXPECT_EQ(0u, s2_projection::leaf_index_from_st(0.0));
  EXPECT_EQ(std::uint32_t{1} << 29, s2_projection::leaf_index_from_st(0.5));
  EXPECT_EQ(
      (std::uint32_t{1} << 30) - 1, s2_projection::leaf_index_from_st(1.0));
}

TEST(S2PROJECTION, leaf_indexes_clamp_what_is_out_of_range) {
  EXPECT_EQ(0u, s2_projection::leaf_index_from_st(-0.25));
  EXPECT_EQ(
      (std::uint32_t{1} << 30) - 1, s2_projection::leaf_index_from_st(1.75));
  EXPECT_EQ(
      0u,
      s2_projection::leaf_index_from_st(
          std::numeric_limits<double>::quiet_NaN()));
}
}  // namespace quad_keys
