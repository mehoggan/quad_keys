#include "quad_keys/LatLonSystem.h"

namespace quad_keys {
static const double total_lon = 360.0;
static const double total_lat = 180.0;
static const std::uint32_t ulp_lon = 0xffffffff;
static const std::uint32_t ulp_lat = 0x7fffffff;

namespace detail {
UTile latLongToUlp(const GeoCoordinate2d& coords) {
  double longitude = coords.getLongitude().val();
  std::uint32_t x =
      (std::uint32_t)(((longitude + 180.0) / total_lon) * ulp_lon);
  double latitude = coords.getLatitude().val();
  std::uint32_t y = (std::uint32_t)(((latitude + 90.0) / total_lat) * ulp_lat);
  return UTile(x, y);
}

GeoCoordinate2d ulpToLatLong(const UTile& tile) {
  Longitude longit(((total_lon * tile.x) / (double)(ulp_lon)) - 180.0);
  Latitude latit(((total_lat * tile.y) / (double)(ulp_lat)) - 90.0);
  return GeoCoordinate2d(longit, latit);
}

UTile quadKeyToUlp(const QuadKey& self) {
  std::uint32_t step_x = ulp_lon >> self.getDepth();
  std::uint32_t step_y = ulp_lat >> self.getDepth();

  std::uint32_t ulp_x = self.getCol() * step_x;
  std::uint32_t ulp_y = self.getRow() * step_y;

  return UTile(ulp_x, ulp_y);
}

QuadKey ulpToQuadKey(const UTile& tile, std::uint8_t depth) {
  std::uint32_t step_x = ulp_lon >> depth;
  std::uint32_t step_y = ulp_lat >> depth;

  std::uint32_t col = tile.x / step_x;
  std::uint32_t row = tile.y / step_y;

  // Deal with 180.0 lon and 90.0 lat respectively.
  col = std::min(col, QuadKey::maxCols(Type::LatLon, depth) - 1);
  row = std::min(row, QuadKey::maxRows(Type::LatLon, depth) - 1);

  return QuadKey(Type::LatLon, row, col, depth);
}
}  // namespace detail

void LatLonSystem::getGeoCoordinateBounds2d(
    GeoCoordinateBoundingBox2d& out_bounds, const QuadKey& self) const {
  std::uint8_t depth = self.getDepth();
  std::uint32_t step_x = ulp_lon >> depth;
  std::uint32_t step_y = ulp_lat >> depth;

  UTile ulp_ll = detail::quadKeyToUlp(self);
  GeoCoordinate2d ll = detail::ulpToLatLong(ulp_ll);
  UTile ulp_ur(ulp_ll.x + step_x, ulp_ll.y + step_y);
  GeoCoordinate2d ur = detail::ulpToLatLong(ulp_ur);

  out_bounds = GeoCoordinateBoundingBox2d(ll, ur);
}

std::string LatLonSystem::toInternalString(const QuadKey& self) const {
  std::string str;
  if (self.isRootKey()) {
    return str;
  }
  str.resize(self.getDepth());

  QuadKey tmp = self;
  std::size_t index = str.length() - 1u;

  const char table[4] = {'2', '3', '0', '1'};

  do {
    QuadKey parent = tmp.getParent();
    for (auto quadrant :
         {QuadKey::quadrant::south_west,
          QuadKey::quadrant::south_east,
          QuadKey::quadrant::north_west,
          QuadKey::quadrant::north_east}) {
      if (parent.getChild(quadrant) == tmp) {
        str[index--] = table[static_cast<std::uint8_t>(quadrant)];
        break;
      }
    }
    tmp = parent;
  } while (!tmp.isRootKey());

  return str;
}

QuadKey LatLonSystem::fromInternalString(const std::string& in_string) const {
  std::uint8_t depth = static_cast<std::uint8_t>(in_string.length());

  if (depth > maxDepth()) {
    return QuadKey();
  }

  auto valid_chars = {'0', '1', '2', '3'};
  for (auto c : in_string) {
    if (std::find(valid_chars.begin(), valid_chars.end(), c) ==
        valid_chars.end()) {
      return QuadKey();
    }
  }

  QuadKey ret(Type::LatLon);
  for (auto c : in_string) {
    switch (c) {
      case '2':
        ret = ret.getChild(QuadKey::quadrant::south_west);
        break;
      case '3':
        ret = ret.getChild(QuadKey::quadrant::south_east);
        break;
      case '0':
        ret = ret.getChild(QuadKey::quadrant::north_west);
        break;
      case '1':
        ret = ret.getChild(QuadKey::quadrant::north_east);
        break;
    }
  }
  return ret;
}

QuadKey LatLonSystem::getKeyFromLongitudeLatitudeAtDepth(
    const GeoCoordinate2d& coords, std::uint8_t depth) const {
  UTile ulp = detail::latLongToUlp(coords);
  QuadKey ret = detail::ulpToQuadKey(ulp, depth);
  return ret;
}

std::vector<QuadKey> LatLonSystem::getKeysFromLongitudeLatitudeBoundingBox(
    const GeoCoordinateBoundingBox2d& bounds, std::uint8_t depth) const {
  std::vector<QuadKey> out_keys;

  UTile ulp_ll = detail::latLongToUlp(bounds.lowerLeft());
  QuadKey ll = detail::ulpToQuadKey(ulp_ll, depth);

  // This only works because inclusion is lower left
  UTile ulp_ur = detail::latLongToUlp(bounds.upperRight());
  QuadKey ur = detail::ulpToQuadKey(ulp_ur, depth);

  for (std::uint32_t r = ll.getRow(); r <= ur.getRow(); ++r) {
    for (std::uint32_t c = ll.getCol(); c <= ur.getCol(); ++c) {
      QuadKey key(Type::LatLon, r, c, depth);
      detail::insertVectorIfValidAndUnique(out_keys, key);
    }
  }

  return out_keys;
}

std::uint8_t LatLonSystem::maxDepth() const { return 23u; }

std::uint32_t LatLonSystem::maxRows(std::uint8_t depth) const {
  if (depth > maxDepth()) {
    return 0;
  }
  return 1 << depth;
}

std::uint32_t LatLonSystem::maxCols(std::uint8_t depth) const {
  if (depth > maxDepth()) {
    return 0;
  }
  return 1 << depth;
}
}  // namespace quad_keys
