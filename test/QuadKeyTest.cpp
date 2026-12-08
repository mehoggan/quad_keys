#include <gtest/gtest.h>

#include <iostream>

#include "quad_keys/GeoCoordinate2d.h"
#include "quad_keys/QuadKey.h"

namespace quad_keys {
class QuadKeyTest : public ::testing::Test {
protected:
  virtual void SetUp() {}
  virtual void TearDown() {}
};

// Tests that are agnostic of a specific system.
TEST(QUADKEY, default_ctor) {
  QuadKey key;
  EXPECT_EQ(0u, key.getRow());
  EXPECT_EQ(0u, key.getCol());
  EXPECT_EQ(0u, key.getDepth());
  EXPECT_EQ(Type::None, key.getType());
}

TEST(QUADKEY, ctor_only_type) {
  {
    QuadKey key(Type::Bing);
    EXPECT_EQ(0u, key.getRow());
    EXPECT_EQ(0u, key.getCol());
    EXPECT_EQ(0u, key.getDepth());
    EXPECT_EQ(Type::Bing, key.getType());
  }
  {
    QuadKey key(Type::LatLon);
    EXPECT_EQ(0u, key.getRow());
    EXPECT_EQ(0u, key.getCol());
    EXPECT_EQ(0u, key.getDepth());
    EXPECT_EQ(Type::LatLon, key.getType());
  }
  {
    QuadKey key(Type::UlpQnr);
    EXPECT_EQ(0u, key.getRow());
    EXPECT_EQ(0u, key.getCol());
    EXPECT_EQ(0u, key.getDepth());
    EXPECT_EQ(Type::UlpQnr, key.getType());
  }
  {
    QuadKey key(Type::Morton);
    EXPECT_EQ(0u, key.getRow());
    EXPECT_EQ(0u, key.getCol());
    EXPECT_EQ(0u, key.getDepth());
    EXPECT_EQ(Type::Morton, key.getType());
  }
  {
    QuadKey key(Type::None);
    EXPECT_EQ(0u, key.getRow());
    EXPECT_EQ(0u, key.getCol());
    EXPECT_EQ(0u, key.getDepth());
    EXPECT_EQ(Type::None, key.getType());
  }
  {
    QuadKey key(Type::OsGeo);
    EXPECT_EQ(0u, key.getRow());
    EXPECT_EQ(0u, key.getCol());
    EXPECT_EQ(0u, key.getDepth());
    EXPECT_EQ(Type::OsGeo, key.getType());
  }
}

TEST(QUADKEY, copy_ctor) {
  QuadKey key(Type::OsGeo);
  EXPECT_EQ(0u, key.getRow());
  EXPECT_EQ(0u, key.getCol());
  EXPECT_EQ(0u, key.getDepth());
  EXPECT_EQ(Type::OsGeo, key.getType());

  QuadKey copy(key);
  EXPECT_EQ(0u, copy.getRow());
  EXPECT_EQ(0u, copy.getCol());
  EXPECT_EQ(0u, copy.getDepth());
  EXPECT_EQ(Type::OsGeo, copy.getType());
}

TEST(QUADKEY, assignment_operator) {
  QuadKey key(Type::OsGeo);
  EXPECT_EQ(0u, key.getRow());
  EXPECT_EQ(0u, key.getCol());
  EXPECT_EQ(0u, key.getDepth());
  EXPECT_EQ(Type::OsGeo, key.getType());

  QuadKey copy;
  copy = key;
  EXPECT_EQ(0u, copy.getRow());
  EXPECT_EQ(0u, copy.getCol());
  EXPECT_EQ(0u, copy.getDepth());
  EXPECT_EQ(Type::OsGeo, copy.getType());
}

TEST(QUADKEY, is_root_key) {
  QuadKey key(Type::OsGeo);
  EXPECT_TRUE(key.isRootKey());
}

// Tests that outside of construction are agnostic of a system.
TEST(QUADKEY, system_specific_ctor) {
  auto types = {
      Type::Bing,
      Type::LatLon,
      Type::UlpQnr,
      Type::Morton,
      Type::None,
      Type::OsGeo};
  for (auto type : types) {
    for (uint8_t depth = 0; depth < 10; ++depth) {
      uint32_t max_rows = QuadKey::maxRows(type, depth);
      uint32_t max_cols = QuadKey::maxCols(type, depth);

      std::string type_str = QuadKey(type).typeAsString();

      QuadKey invalid(type, max_rows, max_cols, depth);
      EXPECT_EQ(QuadKey(), invalid)
          << (std::string("Failed invalid check on type ") + type_str);
      QuadKey valid(type, max_rows - 1, max_cols - 1, depth);
      EXPECT_EQ(QuadKey(type, max_rows - 1, max_cols - 1, depth), valid)
          << (std::string("Failed valid check on type ") + type_str);
    }
  }
}
}  // namespace quad_keys
