#include "quad_keys/OsgeoSystem.h"

#include <cstring>

#define to_double(d) static_cast<double>((d))
#define to_uint32(u) static_cast<std::uint32_t>((u))
#define to_int32(i) static_cast<std::int32_t>((i))

namespace quad_keys {
namespace detail {
// Converts WGS84 Datum to XY in Spherical Mercator. Note are length is
// defined as S = (theta) * r. Where theta is exrpessed in radians.
MetersXY latLonToMeters(const GeoCoordinate2d& coords) {
  const double r = earth_radius;

  GeoCoordinate2d loc = coords;
  loc.setLatitude(mercatorLatitudeClamp(coords.getLatitude()));
  double mx = degreesToRadians(loc.getLongitude().val()) * r;
  double my = mercatorTangentHalfAngleFormula(loc.getLatitude()) * r;
  return MetersXY(mx, my);
}

GeoCoordinate2d metersToLatLon(const MetersXY& mxy) {
  const double r = earth_radius;

  auto lon = radiansToDegrees(mxy.x / r);
  auto lat = inverseMercatorTangentHalfAngleFormula(mxy.y / r).val();
  return GeoCoordinate2d(Longitude(lon), Latitude(lat));
}

FPixel metersToPixels(const MetersXY& mxy, std::uint8_t depth) {
  // 2 * pi * r / pixels. Initial resoultion 256, but because we start
  // with 2^0 we only need to shift by an initial 7 not 8.
  double res = (pi * earth_radius) / to_double(1 << (7 + depth));
  double px = to_double((mxy.x + pi * earth_radius) / res);
  double py = to_double((mxy.y + pi * earth_radius) / res);
  return FPixel(px, py);
}

MetersXY pixelsToMeters(const FPixel& pixel, std::uint8_t depth) {
  // 2 * pi * r / pixels. Initial resoultion 256, but because we start
  // with 2^0 we only need to shift by an initial 7 not 8.
  double res = (pi * earth_radius) / to_double(1 << (7 + depth));
  double mx = (pixel.x * res) - pi * earth_radius;
  double my = (pixel.y * res) - pi * earth_radius;

  return MetersXY(mx, my);
}

Tile pixelsToTile(const FPixel& pixel) {
  std::int32_t tx = to_uint32(ceil(pixel.x / 256.0) - 1);
  std::int32_t ty = to_uint32(ceil(pixel.y / 256.0) - 1);

  // This does not conform to the doc, but is used
  tx = std::max(tx, 0);
  ty = std::max(ty, 0);

  return Tile(tx, ty);
}

MetersXY tileToMeters(const Tile& tile, std::uint8_t depth) {
  FPixel pixel(tile.x * 256.0, tile.y * 256.0);
  MetersXY mxy = pixelsToMeters(pixel, depth);
  return mxy;
}
}  // namespace detail

void OsGeoSystem::getGeoCoordinateBounds2d(
    GeoCoordinateBoundingBox2d& out_bounds, const QuadKey& self) const {
  std::uint8_t depth = self.getDepth();

  Tile tilell(to_int32(self.getCol()), to_int32(self.getRow()));
  MetersXY llm = detail::tileToMeters(tilell, depth);
  GeoCoordinate2d ll = detail::metersToLatLon(llm);

  Tile tileur(to_int32(self.getCol() + 1), to_int32(self.getRow() + 1));
  MetersXY urm = detail::tileToMeters(tileur, depth);
  GeoCoordinate2d ur = detail::metersToLatLon(urm);

  out_bounds = GeoCoordinateBoundingBox2d(ll, ur);
}

std::string OsGeoSystem::toInternalString(const QuadKey& self) const {
  std::uint8_t depth = self.getDepth();
  std::uint32_t row = self.getRow();
  std::uint32_t col = self.getCol();
  // 4294967295 UINT_MAX/UINT_MAX/BYTE_MAX'\0'
  const std::uint8_t size = 10 + 1 + 10 + 1 + 3 + 1;
  char buf[size];
  snprintf(buf, size, "%u/%u/%u", depth, col, row);
  return std::string(buf);
}

QuadKey OsGeoSystem::fromInternalString(const std::string& in_string) const {
  std::int32_t row = std::numeric_limits<std::int32_t>::min();
  std::int32_t col = std::numeric_limits<std::int32_t>::min();
  std::uint8_t depth = std::numeric_limits<std::uint8_t>::max();
  char* dup = strdup(in_string.c_str());
  char* token = strtok(dup, "/");
  std::size_t token_count = 0;
  while (token) {
    // 2,147,483,647'\0'
    switch (token_count) {
      case 2: {
        char* endptr;
        row = std::strtol(token, &endptr, 0);
        if (*endptr != '\0') {
          return QuadKey();
        }
      } break;
      case 1: {
        char* endptr;
        col = std::strtol(token, &endptr, 0);
        if (*endptr != '\0') {
          return QuadKey();
        }
      } break;
      case 0: {
        char* endptr;
        depth = static_cast<std::uint8_t>(std::strtol(token, &endptr, 0));
        if (*endptr != '\0') {
          return QuadKey();
        }
      } break;
      default: {
        return QuadKey();
      }
    }
    token = strtok(nullptr, "/");
    ++token_count;
  }
  free(dup);

  std::int32_t max_rows =
      to_int32(QuadKey::maxCols(Type::OsGeo, QuadKey::maxDepth(Type::OsGeo)));
  std::int32_t max_cols =
      to_int32(QuadKey::maxRows(Type::OsGeo, QuadKey::maxDepth(Type::OsGeo)));

  if (row >= max_rows || row < -1) {
    return QuadKey();
  }
  if (col >= max_cols || col < -1) {
    return QuadKey();
  }
  if (depth > QuadKey::maxDepth(Type::OsGeo)) {
    return QuadKey();
  }

  if (row == -1) {
    row = 0;
  }
  if (col == -1) {
    col = 0;
  }

  return QuadKey(Type::OsGeo, to_uint32(row), to_uint32(col), depth);
}

QuadKey OsGeoSystem::getKeyFromLongitudeLatitudeAtDepth(
    const GeoCoordinate2d& coords, std::uint8_t depth) const {
  Type t = Type::OsGeo;
  MetersXY xy = detail::latLonToMeters(coords);
  FPixel pxy = detail::metersToPixels(xy, depth);
  Tile txy = detail::pixelsToTile(pxy);
  std::int32_t max_rows_index = to_int32(QuadKey::maxRows(t, depth) - 1);
  txy.y = std::min(txy.y, max_rows_index);
  std::int32_t max_cols_index = to_int32(QuadKey::maxCols(t, depth) - 1);
  txy.x = std::min(txy.x, max_cols_index);
  return QuadKey(Type::OsGeo, to_uint32(txy.y), to_uint32(txy.x), depth);
}

std::vector<QuadKey> OsGeoSystem::getKeysFromLongitudeLatitudeBoundingBox(
    const GeoCoordinateBoundingBox2d& bounds, std::uint8_t depth) const {
  std::vector<QuadKey> quad_keys;
  MetersXY xyll = detail::latLonToMeters(bounds.lowerLeft());
  FPixel pxyll = detail::metersToPixels(xyll, depth);
  Tile txyll = detail::pixelsToTile(pxyll);

  MetersXY xyur = detail::latLonToMeters(bounds.upperRight());
  FPixel pxyur = detail::metersToPixels(xyur, depth);
  Tile txyur = detail::pixelsToTile(pxyur);

  for (std::int32_t row = txyll.y; row <= txyur.y; ++row) {
    for (std::int32_t col = txyll.x; col <= txyur.x; ++col) {
      detail::insertVectorIfValidAndUnique(
          quad_keys,
          QuadKey(Type::OsGeo, to_uint32(row), to_uint32(col), depth));
    }
  }

  return quad_keys;
}

std::uint8_t OsGeoSystem::maxDepth() const { return 22u; }

uint32_t OsGeoSystem::maxRows(std::uint8_t depth) const {
  if (depth > maxDepth()) {
    return 0;
  }
  return 1 << depth;
}

std::uint32_t OsGeoSystem::maxCols(std::uint8_t depth) const {
  if (depth > maxDepth()) {
    return 0;
  }
  return 1 << depth;
}
}  // namespace quad_keys
