#include "quad_keys/MortonSystem.h"

#include <cassert>

namespace quad_keys {
namespace detail {
const double longitude_range =
    Longitude::max_longitude - Longitude::min_longitude;
const double latitude_range = Latitude::max_latitude - Latitude::min_latitude;
const std::uint32_t x_domain = 0xffffffff;
const std::uint32_t y_domain = 0x7fffffff;

std::int64_t positionToMortonCode(const Position& pos) {
  std::int64_t morton_code = 0;

  std::uint64_t x = spreadBy1Bit(pos.x);
  std::uint64_t y = spreadBy1Bit(pos.y);

  morton_code |= x;
  morton_code |= (y << 1);

  return morton_code & (~0x8000000000000000ull);
}

Position mortonCodeToPosition(std::int64_t morton_code) {
  int64_t x = compactBy1Bit(morton_code);
  int64_t y = compactBy1Bit(morton_code >> 1);

  return Position((std::int32_t)x, (std::int32_t)y);
}

GeoCoordinate2d positionToLatLong(const Position& pos) {
  std::int64_t morton_code = positionToMortonCode(pos);

  std::int32_t y = pos.y;
  // 0x(NotUsed)(East/West)(North/South)0 0000 0000 0000
  bool below_equator =
      ((morton_code & 0x2000000000000000) != 0x0000000000000000);
  if (below_equator) {
    y |= 0x80000000;
  }

  static double long_span = std::abs(longitude_range);
  double lon = (pos.x / static_cast<double>(x_domain)) * (long_span);

  static double lat_span = std::abs(latitude_range);
  double lat = (y / static_cast<double>(y_domain)) * (lat_span);

  return GeoCoordinate2d(Longitude(lon), Latitude(lat));
}

Position latLongToMortonPosition(const GeoCoordinate2d& coords) {
  std::int32_t x = 0;
  std::int32_t y = 0;

  double percent_x = coords.getLongitude().val() / (longitude_range);
  double percent_y = coords.getLatitude().val() / (latitude_range);

  double lon = std::floor(percent_x * (double)x_domain);
  double lat = std::floor(percent_y * (double)y_domain);

  x = static_cast<std::int32_t>(lon);
  y = static_cast<std::int32_t>(lat);
  y &= (~0x80000000);

  return Position(x, y);
}

std::uint32_t mortonCodeToTileId(std::int64_t morton, std::uint8_t depth) {
  morton &= (~0x8000000000000000ull);
  std::uint32_t morton_msb = (std::uint32_t)(morton >> (62ull - 2 * depth));
  std::uint32_t tile_depth = 1 << (depth + 16u);
  std::uint32_t tile_id = tile_depth | morton_msb;
  return tile_id;
}

std::uint8_t depthFromMortonTileId(std::uint32_t tile_id) {
  std::uint32_t local_tile_id = tile_id;
  std::uint8_t depth = msb32(local_tile_id);
  depth -= 16u;
  return depth;
}

std::int64_t tileIdToMortonCode(std::uint32_t tile_id) {
  std::uint32_t local_tile_id = tile_id;
  std::uint8_t depth = depthFromMortonTileId(tile_id);
  local_tile_id ^= 1 << (depth + 16u);
  std::int64_t morton_at_depth = ((std::int64_t)local_tile_id)
      << (62ull - 2 * depth);

  return morton_at_depth;
}

// As a note for the two functions below. If c' and r' are in  space,
// and both tc and tr (total columns and rows) are functions of the
// current depth.
//
// Then:
// c' = (c + (tc / 2) % tc
// r' = (r + (tr / 2) % tr
//
// We can perform the inverse using the following assumption. Knowing
// the definition of "%" to be x % y  = z iff E some "n":
//
// x = n * y + z. In our case we assume n == 1.
// Solving for both c and r respectively we get:
//
// (c + (tc / 2)) = n * tc + c' ==> c = (tc / 2) + c'
// (r + (tr / 2)) = n * tr + r' ==> r = (tr / 2) + r'
//
// In the conversion back to c' and r' we % again to keep numbers
// within range of tc and tr.
Position quadKeyToMortonPosition(const QuadKey& key) {
  std::uint8_t depth = key.getDepth();

  std::uint32_t col = key.getCol();
  std::uint32_t total_cols = QuadKey::maxCols(Type::Morton, depth);
  std::uint32_t half_cols = total_cols >> 1;
  std::uint32_t col_prime = (col + half_cols) % total_cols;

  std::uint32_t row = key.getRow();
  std::uint32_t total_rows = QuadKey::maxRows(Type::Morton, depth);
  std::uint32_t half_rows = total_rows >> 1;
  std::uint32_t row_prime = (row + half_rows) % total_rows;

  std::uint64_t x = spreadBy1Bit(col_prime);
  std::uint64_t y = spreadBy1Bit(row_prime);

  std::int64_t interleave = 0;
  interleave |= x;
  interleave |= (y << 1);

  std::uint32_t tile =
      (1 << (depth + 16u)) | static_cast<std::uint32_t>(interleave);
  std::int64_t morton = tileIdToMortonCode(tile);
  Position pos = mortonCodeToPosition(morton);
  return pos;
}

QuadKey tileIdToQuadKey(std::uint32_t tile, std::uint8_t depth) {
  tile = tile ^ (1 << (depth + 16u));

  int64_t col_prime = compactBy1Bit(static_cast<int64_t>(tile));
  std::uint32_t total_cols = QuadKey::maxCols(Type::Morton, depth);
  std::uint32_t half_cols = total_cols >> 1;

  int64_t row_prime = compactBy1Bit(static_cast<int64_t>(tile >> 1));
  std::uint32_t total_rows = QuadKey::maxRows(Type::Morton, depth);
  std::uint32_t half_rows = total_rows >> 1;

  std::uint32_t col = (half_cols + col_prime) % total_cols;
  std::uint32_t row = (half_rows + row_prime) % total_rows;

  return QuadKey(Type::Morton, row, col, depth);
}

QuadKey positionToQuadKey(const Position& pos, std::uint8_t depth) {
  std::int64_t morton = positionToMortonCode(pos);
  std::uint32_t tile = mortonCodeToTileId(morton, depth);
  return tileIdToQuadKey(tile, depth);
}

std::string tileToString(std::uint32_t tile) {
  // 2,147,483,647'\0'
  const std::uint8_t buff_size = 11u;
  char buff[buff_size];
  snprintf(buff, buff_size, "%d", tile);
  return std::string(buff);
}

std::uint32_t stringToMortonTile(
    const std::string& morton_str, bool* success) {
  char* endptr;
  std::uint32_t tile = std::strtol(morton_str.c_str(), &endptr, 0);
  if (*endptr == '\0' && tile != 0) {
    if (success) {
      *success = true;
    }
    return tile;
  }

  if (success) {
    *success = false;
  }

  return 0;
}
}  // namespace detail

void MortonSystem::getGeoCoordinateBounds2d(
    GeoCoordinateBoundingBox2d& out_bounds, const QuadKey& self) const {
  std::uint8_t depth = self.getDepth();
  if (depth == 0) {
    if (self.getCol() == 0) {
      out_bounds = GeoCoordinateBoundingBox2d(
          GeoCoordinate2d(Longitude(-180.0), Latitude(-90.0)),
          GeoCoordinate2d(Longitude(-0.1), Latitude(+90.0)));
    } else {
      out_bounds = GeoCoordinateBoundingBox2d(
          GeoCoordinate2d(Longitude(+0.0), Latitude(-90.0)),
          GeoCoordinate2d(Longitude(+180.0), Latitude(+90.0)));
    }
  } else {
    Position pos_ll = detail::quadKeyToMortonPosition(self);
    GeoCoordinate2d ll = detail::positionToLatLong(pos_ll);

    std::int32_t delta_x = detail::x_domain >> (depth + 1);
    std::int32_t delta_y = detail::y_domain >> depth;

    Position pos_ur(pos_ll.x + delta_x, pos_ll.y + delta_y);
    GeoCoordinate2d ur = detail::positionToLatLong(pos_ur);

    out_bounds = GeoCoordinateBoundingBox2d(ll, ur);
  }
}

std::string MortonSystem::toInternalString(const QuadKey& self) const {
  // Z-Order for depths 0 and 1 are reflected over Y-Axis
  std::uint8_t depth = self.getDepth();
  if (depth == 0) {
    std::size_t index = self.getCol();
    std::uint32_t tile = static_cast<std::uint32_t>(-1);
    switch (index) {
      case 0:
        tile = 65537u;
        break;
      case 1:
        tile = 65536u;
        break;
      default:
        assert(false && "This is impossible!!!");
    }
    std::string ret = detail::tileToString(tile);
    return ret;
  } else if (depth == 1) {
    std::size_t index = (self.getRow() * 4) + (self.getCol() % 4);
    std::uint32_t tile = static_cast<std::uint32_t>(-1);
    switch (index) {
      case 0:
        tile = 131078u;
        break;
      case 1:
        tile = 131079u;
        break;
      case 2:
        tile = 131074u;
        break;
      case 3:
        tile = 131075u;
        break;
      case 4:
        tile = 131076u;
        break;
      case 5:
        tile = 131077u;
        break;
      case 6:
        tile = 131072u;
        break;
      case 7:
        tile = 131073u;
        break;
      default:
        assert(false && "This is impossible!!!");
    }
    std::string ret = detail::tileToString(tile);
    return ret;
  } else {
    Position pos = detail::quadKeyToMortonPosition(self);
    std::int64_t morton = detail::positionToMortonCode(pos);
    std::uint32_t tile = detail::mortonCodeToTileId(morton, depth);
    std::string ret = detail::tileToString(tile);
    return ret;
  }
}

QuadKey MortonSystem::fromInternalString(const std::string& in_string) const {
  bool success = false;
  std::uint32_t tile = detail::stringToMortonTile(in_string, &success);
  if (!success) {
    return QuadKey();
  }

  // Z-Order for depths 0 and 1 are reflected over Y-Axis
  std::uint8_t depth = detail::depthFromMortonTileId(tile);
  if (depth == 0) {
    return (tile == 65537) ? QuadKey(Type::Morton, 0, 0, depth)
                           : QuadKey(Type::Morton, 0, 1, depth);
  } else if (depth == 1) {
    int32_t index = 131079 - tile;
    switch (index) {
      case 0:
        return QuadKey(Type::Morton, 0, 1, 1);
      case 1:
        return QuadKey(Type::Morton, 0, 0, 1);
      case 2:
        return QuadKey(Type::Morton, 1, 1, 1);
      case 3:
        return QuadKey(Type::Morton, 1, 0, 1);
      case 4:
        return QuadKey(Type::Morton, 0, 3, 1);
      case 5:
        return QuadKey(Type::Morton, 0, 2, 1);
      case 6:
        return QuadKey(Type::Morton, 1, 3, 1);
      case 7:
        return QuadKey(Type::Morton, 1, 2, 1);
      default:
        assert(index > 0 && "This is immpossible!!!");
    }
  } else {
    QuadKey ret = detail::tileIdToQuadKey(tile, depth);
    return ret;
  }

  return QuadKey();
}

QuadKey MortonSystem::getKeyFromLongitudeLatitudeAtDepth(
    const GeoCoordinate2d& coords, std::uint8_t depth) const {
  Position pos = detail::latLongToMortonPosition(coords);
  QuadKey ret = detail::positionToQuadKey(pos, depth);
  return ret;
}

std::vector<QuadKey> MortonSystem::getKeysFromLongitudeLatitudeBoundingBox(
    const GeoCoordinateBoundingBox2d& bou, std::uint8_t depth) const {
  std::vector<QuadKey> QuadKeys;
  Position ll = detail::latLongToMortonPosition(bou.lowerLeft());
  Position ur = detail::latLongToMortonPosition(bou.upperRight());

  QuadKey ll_qk = detail::positionToQuadKey(ll, depth);
  QuadKey ur_qk = detail::positionToQuadKey(ur, depth);

  for (auto col = ll_qk.getCol(); col <= ur_qk.getCol(); ++col) {
    for (auto row = ll_qk.getRow(); row <= ur_qk.getRow(); ++row) {
      QuadKey qk(Type::Morton, row, col, depth);
      detail::insertVectorIfValidAndUnique(QuadKeys, qk);
    }
  }

  return QuadKeys;
}

std::uint8_t MortonSystem::maxDepth() const { return 15u; }

std::uint32_t MortonSystem::maxRows(std::uint8_t depth) const {
  if (depth > maxDepth()) {
    return 0;
  }
  if (depth == 0) {
    return 1;
  }
  return 1 << depth;
}

std::uint32_t MortonSystem::maxCols(std::uint8_t depth) const {
  if (depth > maxDepth()) {
    return 0;
  }
  return 1 << (depth + 1);
}
}  // namespace quad_keys
