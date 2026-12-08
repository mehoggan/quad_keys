#include <gtest/gtest.h>

#include <iostream>

#include "quad_keys/GeoCoordinate2d.h"
#include "quad_keys/GeoCoordinateBoundingBox2d.h"

namespace quad_keys {
class TestGeoCoordinateBoundingBox2d : public ::testing::Test {
protected:
  virtual void SetUp() {}
  virtual void TearDown() {}
};

TEST(GEOCOORDINATEBOUNDINGBOX2D, default_ctor) {
  GeoCoordinateBoundingBox2d empty;
  ASSERT_FALSE(empty.isValid());
  ASSERT_FALSE(empty.contains(GeoCoordinate2d(Longitude(0.0), Latitude(0.0))));
}

TEST(GEOCOORDINATEBOUNDINGBOX2D, ctor_standard_construction) {
  {  // Lower Left / Upper Right Construction
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(0.0), Latitude(0.0)),
        GeoCoordinate2d(Longitude(180.0), Latitude(90.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(0.0), Latitude(0.0)), geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(180.0), Latitude(90.0)),
        geo_box.upperRight());
    EXPECT_TRUE(geo_box.isValid());
  }

  {  // Upper Left / Lower Right Construction
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(0.0), Latitude(90.0)),
        GeoCoordinate2d(Longitude(180.0), Latitude(0.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(0.0), Latitude(0.0)), geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(180.0), Latitude(90.0)),
        geo_box.upperRight());
    EXPECT_TRUE(geo_box.isValid());
  }

  {  // Upper Right / Lower Left Construction
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(180.0), Latitude(0.0)),
        GeoCoordinate2d(Longitude(0.0), Latitude(90.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(0.0), Latitude(0.0)), geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(180.0), Latitude(90.0)),
        geo_box.upperRight());
    EXPECT_TRUE(geo_box.isValid());
  }

  {  // Lower Right / Upper Left Construction
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(180.0), Latitude(0.0)),
        GeoCoordinate2d(Longitude(0.0), Latitude(90.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(0.0), Latitude(0.0)), geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(180.0), Latitude(90.0)),
        geo_box.upperRight());
    EXPECT_TRUE(geo_box.isValid());
  }
}

TEST(GEOCOORDINATEBOUNDINGBOX2D, ctor_linear_box_and_point) {
  {  // Horizontal
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(0.0), Latitude(0.0)),
        GeoCoordinate2d(Longitude(0.0), Latitude(90.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(0.0), Latitude(0.0)), geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(0.0), Latitude(90.0)), geo_box.upperRight());
    EXPECT_TRUE(geo_box.isValid());
  }

  {  // Vertical
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(0.0), Latitude(0.0)),
        GeoCoordinate2d(Longitude(180.0), Latitude(0.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(0.0), Latitude(0.0)), geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(180.0), Latitude(0.0)),
        geo_box.upperRight());
    EXPECT_TRUE(geo_box.isValid());
  }

  {  // Point
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(0.0), Latitude(0.0)),
        GeoCoordinate2d(Longitude(0.0), Latitude(0.0)));

    EXPECT_TRUE(geo_box.isValid());
  }
}

TEST(GEOCOORDINATEBOUNDINGBOX2D, contains_or_not) {
  {
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)),
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)));

    EXPECT_TRUE(geo_box.isValid());

    EXPECT_TRUE(
        geo_box.contains(GeoCoordinate2d(Longitude(0.0), Latitude(0.0))));

    EXPECT_TRUE(
        geo_box.contains(GeoCoordinate2d(Longitude(90.0), Latitude(45.0))));
    EXPECT_TRUE(
        geo_box.contains(GeoCoordinate2d(Longitude(90.0), Latitude(-45.0))));
    EXPECT_TRUE(
        geo_box.contains(GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0))));
    EXPECT_TRUE(
        geo_box.contains(GeoCoordinate2d(Longitude(-90.0), Latitude(45.0))));

    EXPECT_FALSE(
        geo_box.contains(GeoCoordinate2d(Longitude(90.01), Latitude(45.01))));
    EXPECT_FALSE(
        geo_box.contains(GeoCoordinate2d(Longitude(90.01), Latitude(-45.01))));
    EXPECT_FALSE(geo_box.contains(
        GeoCoordinate2d(Longitude(-90.01), Latitude(-45.01))));
    EXPECT_FALSE(
        geo_box.contains(GeoCoordinate2d(Longitude(-90.01), Latitude(45.01))));
  }

  {
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)),
        GeoCoordinate2d(Longitude(0.1), Latitude(0.1)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(0.1), Latitude(0.1)), geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)),
        geo_box.upperRight());

    EXPECT_TRUE(geo_box.isValid());

    EXPECT_TRUE(
        geo_box.contains(GeoCoordinate2d(Longitude(90.0), Latitude(45.0))));
    EXPECT_TRUE(
        geo_box.contains(GeoCoordinate2d(Longitude(90.0), Latitude(0.1))));
    EXPECT_TRUE(
        geo_box.contains(GeoCoordinate2d(Longitude(0.1), Latitude(0.1))));
    EXPECT_TRUE(
        geo_box.contains(GeoCoordinate2d(Longitude(0.1), Latitude(45.0))));

    EXPECT_FALSE(
        geo_box.contains(GeoCoordinate2d(Longitude(90.01), Latitude(45.01))));
    EXPECT_FALSE(
        geo_box.contains(GeoCoordinate2d(Longitude(90.01), Latitude(0.0))));
    EXPECT_FALSE(
        geo_box.contains(GeoCoordinate2d(Longitude(0.0), Latitude(0.0))));
    EXPECT_FALSE(
        geo_box.contains(GeoCoordinate2d(Longitude(0.0), Latitude(45.01))));
  }
}

TEST(GEOCOORDINATEBOUNDINGBOX2D, grow_to_contain) {
  {
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)),
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)),
        geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)),
        geo_box.upperRight());

    geo_box.growToContain(GeoCoordinate2d(Longitude(180.0), Latitude(90.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)),
        geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(180.0), Latitude(90.0)),
        geo_box.upperRight());
  }

  {
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)),
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)),
        geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)),
        geo_box.upperRight());

    geo_box.growToContain(GeoCoordinate2d(Longitude(-180.0), Latitude(-90.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(-180.0), Latitude(-90.0)),
        geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)),
        geo_box.upperRight());
  }

  {
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)),
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)),
        geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)),
        geo_box.upperRight());

    geo_box.growToContain(GeoCoordinate2d(Longitude(-180.0), Latitude(90.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(-180.0), Latitude(-45.0)),
        geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(90.0), Latitude(90.0)),
        geo_box.upperRight());
  }

  {
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)),
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)),
        geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)),
        geo_box.upperRight());

    geo_box.growToContain(GeoCoordinate2d(Longitude(180.0), Latitude(-90.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-90.0)),
        geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(180.0), Latitude(45.0)),
        geo_box.upperRight());
  }

  {
    GeoCoordinateBoundingBox2d geo_box(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)),
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)),
        geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)),
        geo_box.upperRight());

    geo_box.growToContain(GeoCoordinate2d(Longitude(0.0), Latitude(0.0)));

    EXPECT_EQ(
        GeoCoordinate2d(Longitude(-90.0), Latitude(-45.0)),
        geo_box.lowerLeft());
    EXPECT_EQ(
        GeoCoordinate2d(Longitude(90.0), Latitude(45.0)),
        geo_box.upperRight());
  }
}
}  // namespace quad_keys
