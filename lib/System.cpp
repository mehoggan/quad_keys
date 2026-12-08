#include "quad_keys/System.h"

#include "quad_keys/BingSystem.h"
#include "quad_keys/LatLonSystem.h"
#include "quad_keys/MortonSystem.h"
#include "quad_keys/NoneSystem.h"
#include "quad_keys/OsgeoSystem.h"
#include "quad_keys/UlpQnrSystem.h"

namespace quad_keys {
static BingSystem bing_system;
static LatLonSystem lat_lon_system;
static UlpQnrSystem mos_qnr_system;
static MortonSystem nds_system;
static NoneSystem none_system;
static OsGeoSystem osgeo_system;

System::System() {}

System& System::getSystemFromEnum(Type t) {
  switch (t) {
    case Type::Bing:
      return bing_system;
    case Type::LatLon:
      return lat_lon_system;
    case Type::UlpQnr:
      return mos_qnr_system;
    case Type::OsGeo:
      return osgeo_system;
    case Type::Morton:
      return nds_system;
    case Type::None:  // Fall through
    default:
      return none_system;
  }
}

bool System::isValid(const QuadKey& key) const {
  bool valid = true;

  valid &= (key.getDepth() <= maxDepth());
  valid &= (key.getRow() < maxRows(key.getDepth()));
  valid &= (key.getCol() < maxCols(key.getDepth()));

  return valid;
}

bool System::isRootKey(const QuadKey& self) const {
  return (
      ((self.getRow() == 0) && (self.getCol() == 0)) &&
      (self.getDepth() == 0));
}

QuadKey System::getParent(const QuadKey& self) const {
  if (self.isRootKey() || self.getType() == Type::None) {
    return QuadKey();
  }

  std::uint32_t row = self.getRow() >> 1u;
  std::uint32_t col = self.getCol() >> 1u;
  std::uint8_t depth = self.getDepth() - 1;

  return QuadKey(self.getType(), row, col, depth);
}

bool System::isMyAncestor(
    const QuadKey& quad_key, const class QuadKey& self) const {
  bool check = false;

  if (quad_key.getDepth() >= self.getDepth() ||
      quad_key.getType() != self.getType() ||
      quad_key.getType() == Type::None) {
    check = false;
  } else {
    std::uint8_t delta_depth = self.getDepth() - quad_key.getDepth();
    class QuadKey tmp = getAncestor(delta_depth, self);
    check = (tmp == quad_key);
  }

  return check;
}

QuadKey System::getAncestor(
    std::uint8_t depth_delta, const QuadKey& self) const {
  if (static_cast<std::int8_t>(self.getDepth()) -
          static_cast<std::int8_t>(depth_delta) <
      0) {
    return QuadKey();
  }

  if (self.getType() == Type::None || depth_delta == 0) {
    return QuadKey();
  }

  std::uint32_t shift = depth_delta;
  std::uint32_t row = self.getRow() >> shift;
  std::uint32_t col = self.getCol() >> shift;
  std::uint8_t depth = self.getDepth() - depth_delta;

  return QuadKey(self.getType(), row, col, depth);
}

QuadKey System::getChild(
    QuadKey::quadrant quad_id, const QuadKey& self) const {
  std::uint8_t depth = self.getDepth() + 1;
  if (depth > QuadKey::maxDepth(self.getType())) {
    return QuadKey();
  }

  if (self.getType() == Type::None) {
    return QuadKey();
  } else {
    std::uint32_t row = (self.getRow() << 1);
    std::uint32_t col = (self.getCol() << 1);

    switch (quad_id) {
      case QuadKey::quadrant::north_west:
        row += 1u;
        break;
      case QuadKey::quadrant::north_east:
        row += 1u;
        col += 1u;
        break;
      case QuadKey::quadrant::south_east:
        col += 1u;
        break;
      case QuadKey::quadrant::south_west:
        break;
    }

    return QuadKey(self.getType(), row, col, depth);
  }
}

std::vector<QuadKey> System::getChildren(const QuadKey& self) const {
  std::vector<QuadKey> out_keys;

  for (std::uint8_t quad_id = 0; quad_id < 4; ++quad_id) {
    QuadKey child = getChild(static_cast<QuadKey::quadrant>(quad_id), self);
    detail::insertVectorIfValidAndUnique(out_keys, child);
  }

  return out_keys;
}

std::vector<QuadKey> System::getDescendants(
    std::uint8_t depth_delta, const QuadKey& self) const {
  std::vector<QuadKey> out_keys;

  if (self.getType() == Type::None || depth_delta == 0) {
    return out_keys;
  }

  const std::uint8_t max = QuadKey::maxDepth(self.getType());
  if (static_cast<std::int8_t>(self.getDepth()) +
          static_cast<std::int8_t>(depth_delta) >
      max) {
    return out_keys;
  }

  std::uint32_t shift = depth_delta;
  std::uint32_t row = self.getRow() << shift;
  std::uint32_t col = self.getCol() << shift;
  std::uint8_t depth = self.getDepth() + depth_delta;

  std::uint32_t rows = QuadKey::maxRows(self.getType(), depth_delta);
  std::uint32_t cols = QuadKey::maxCols(self.getType(), depth_delta);

  for (std::uint32_t r = row; r < rows; ++r) {
    for (std::uint32_t c = col; c < cols; ++c) {
      QuadKey descendant(self.getType(), r, c, depth);
      detail::insertVectorIfValidAndUnique(out_keys, descendant);
    }
  }

  return out_keys;
}

std::vector<QuadKey> System::getSiblings(const QuadKey& self) const {
  std::vector<QuadKey> out_keys;

  if (self.isRootKey()) {
    return out_keys;
  } else {
    QuadKey parent = self.getParent();
    std::vector<QuadKey> children;
    children = parent.getChildren();
    children.erase(
        std::remove(children.begin(), children.end(), self), children.end());
    for (auto key : children) {
      detail::insertVectorIfValidAndUnique(out_keys, key);
    }
  }

  return out_keys;
}

std::vector<QuadKey> System::getNeighbors(const QuadKey& self) const {
  std::vector<QuadKey> out_keys;

  if (self.isRootKey()) {
    return out_keys;
  } else {
    QuadKey n(
        self.getType(), self.getRow() + 1, self.getCol() + 0, self.getDepth());
    QuadKey ne(
        self.getType(), self.getRow() + 1, self.getCol() + 1, self.getDepth());
    QuadKey e(
        self.getType(), self.getRow() + 0, self.getCol() + 1, self.getDepth());
    QuadKey se(
        self.getType(), self.getRow() - 1, self.getCol() + 1, self.getDepth());
    QuadKey s(
        self.getType(), self.getRow() - 1, self.getCol() + 0, self.getDepth());
    QuadKey sw(
        self.getType(), self.getRow() - 1, self.getCol() - 1, self.getDepth());
    QuadKey w(
        self.getType(), self.getRow() + 0, self.getCol() - 1, self.getDepth());
    QuadKey nw(
        self.getType(), self.getRow() + 1, self.getCol() - 1, self.getDepth());

    uint32_t max_col_index =
        QuadKey::maxCols(self.getType(), self.getDepth()) - 1;

    // These two conditionals deal with wrap around in the Longitudinal
    // direction.
    if (e.getType() == Type::None) {
      e = QuadKey(self.getType(), self.getRow(), 0, self.getDepth());

      if (n.getType() == Type::None) {
        se = QuadKey(self.getType(), self.getRow() - 1, 0, self.getDepth());
      } else {
        ne = QuadKey(self.getType(), self.getRow() + 1, 0, self.getDepth());
      }

      if (s.getType() == Type::None) {
        ne = QuadKey(self.getType(), self.getRow() + 1, 0, self.getDepth());
      } else {
        se = QuadKey(self.getType(), self.getRow() - 1, 0, self.getDepth());
      }
    }

    if (w.getType() == Type::None) {
      w = QuadKey(
          self.getType(), self.getRow(), max_col_index, self.getDepth());

      if (n.getType() == Type::None) {
        sw = QuadKey(
            self.getType(), self.getRow() - 1, max_col_index, self.getDepth());
      } else {
        nw = QuadKey(
            self.getType(), self.getRow() + 1, max_col_index, self.getDepth());
      }

      if (s.getType() == Type::None) {
        nw = QuadKey(
            self.getType(), self.getRow() + 1, max_col_index, self.getDepth());
      } else {
        sw = QuadKey(
            self.getType(), self.getRow() - 1, max_col_index, self.getDepth());
      }
    }

    detail::insertVectorIfValidAndUnique(out_keys, n);
    detail::insertVectorIfValidAndUnique(out_keys, ne);
    detail::insertVectorIfValidAndUnique(out_keys, e);
    detail::insertVectorIfValidAndUnique(out_keys, se);
    detail::insertVectorIfValidAndUnique(out_keys, s);
    detail::insertVectorIfValidAndUnique(out_keys, sw);
    detail::insertVectorIfValidAndUnique(out_keys, w);
    detail::insertVectorIfValidAndUnique(out_keys, nw);
  }

  return out_keys;
}

void System::getGeoCoordinateBounds2d(
    GeoCoordinateBoundingBox2d& out_bounds, const QuadKey& /*self*/) const {
  out_bounds = GeoCoordinateBoundingBox2d();
}

std::string System::toInternalString(const QuadKey& /*self*/) const {
  return "";
}

QuadKey System::fromInternalString(const std::string& /*in_string*/) const {
  return QuadKey();
}

QuadKey System::getKeyFromLongitudeLatitudeAtDepth(
    const GeoCoordinate2d& /*coords*/, std::uint8_t /*depth*/) const {
  return QuadKey();
}

std::vector<QuadKey> System::getKeysFromLongitudeLatitudeBoundingBox(
    const GeoCoordinateBoundingBox2d& /*bounds*/,
    std::uint8_t /*depth*/) const {
  return std::vector<QuadKey>();
}

std::uint8_t System::maxDepth() const { return 0; }

uint32_t System::maxRows(std::uint8_t /*depth*/) const { return 0; }

uint32_t System::maxCols(std::uint8_t /*depth*/) const { return 0; }
}  // namespace quad_keys
