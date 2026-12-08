#include "quad_keys/BingSystem.h"

namespace quad_keys {
namespace detail {
const std::uint32_t pixels_per_tile = 256u;

double mercatorFormulaSinusoidal(const Latitude& latitude) {
  double radians = latitude.val() * pi / 180.0;
  double meters = std::sin(radians);
  return std::log((1.0 + meters) / (1.0 - meters)) / (4.0 * pi);
}

Latitude inverseMercatorFormulaSinusoidal(double radians) {
  double latit = 90.0 - 360.0 * std::atan(std::exp(-radians * 2.0 * pi)) / pi;
  return Latitude(latit);
}

UPixel latLongToPixel(const GeoCoordinate2d& coords, std::uint8_t depth) {
  const double map_size = static_cast<double>(pixels_per_tile << depth);

  double longit = coords.getLongitude().val();
  double latit = mercatorLatitudeClamp(coords.getLatitude()).val();
  double x = (longit + 180.0) / 360.0;
  double y = 0.5 - mercatorFormulaSinusoidal(Latitude(latit));

  const double max = map_size - 1.0;
  const double h = 0.5;
  return UPixel(
      (std::uint32_t)(std::min(std::max(x * map_size + h, 0.0), max)),
      (std::uint32_t)(std::min(std::max(y * map_size + h, 0.0), max)));
}

GeoCoordinate2d pixelToLatLong(const UPixel& pixel, std::uint8_t depth) {
  const double map_size = static_cast<double>(pixels_per_tile << depth);

  double max = map_size - 1.0;
  double px = static_cast<double>(pixel.x);
  double py = static_cast<double>(pixel.y);
  double x = std::min(std::max(px, 0.0), max) / map_size - 0.5;
  double y = 0.5 - std::min(std::max(py, 0.0), max) / map_size;

  Longitude lon(360.0 * x);
  Latitude lat(inverseMercatorFormulaSinusoidal(y));

  return GeoCoordinate2d(lon, lat);
}

UTile pixelToTile(const UPixel& pixel) {
  return UTile(pixel.x / pixels_per_tile, pixel.y / pixels_per_tile);
}

UPixel tileToPixel(const UTile& tile) {
  return UPixel(tile.x * pixels_per_tile, tile.y * pixels_per_tile);
}

std::string tileToBase4(const UTile& tile, std::uint8_t depth) {
  std::string curr = "";

  for (std::uint8_t d = depth; d > 0; --d) {
    std::uint8_t quad = 0;
    std::uint32_t mask = 1 << (d - 1);

    if ((tile.x & mask) != 0u) {
      ++quad;
    }

    if ((tile.y & mask) != 0u) {
      quad += 2;
    }

    switch (quad) {
      case 0:
        curr += '0';
        break;
      case 1:
        curr += '1';
        break;
      case 2:
        curr += '2';
        break;
      case 3:
        curr += '3';
        break;
    }
  }

  return curr;
}

UTile base4ToTile(const std::string& base4) {
  UTile tile;

  std::uint8_t depth = static_cast<std::uint8_t>(base4.length());
  for (std::uint8_t d = depth; d > 0; --d) {
    std::uint32_t mask = 1 << (d - 1);
    std::uint8_t next_depth = depth - d + 1;
    std::string parent = base4.substr(0, next_depth);

    switch (parent[parent.length() - 1]) {
      case '0':
        break;
      case '1':
        tile.x |= mask;
        break;
      case '2':
        tile.y |= mask;
        break;
      case '3':
        tile.x |= mask;
        tile.y |= mask;
        break;
    }
  }

  return tile;
}

QuadKey bingTileToQuadKey(const UTile& tile, std::uint8_t depth) {
  std::uint32_t max_index = QuadKey::maxRows(Type::Bing, depth) - 1u;
  std::uint32_t row = max_index - tile.y;
  std::uint32_t col = tile.x;

  return QuadKey(Type::Bing, row, col, depth);
}

UTile quadKeyToBingTile(const QuadKey& key) {
  std::uint32_t max_index = QuadKey::maxRows(Type::Bing, key.getDepth()) - 1u;
  std::uint32_t y = max_index - key.getRow();
  std::uint32_t x = key.getCol();

  return UTile(x, y);
}
}  // namespace detail

void BingSystem::getGeoCoordinateBounds2d(
    GeoCoordinateBoundingBox2d& out_bounds, const QuadKey& self) const {
  std::uint8_t depth = self.getDepth();

  UTile tm = detail::quadKeyToBingTile(self);
  UPixel top_left_pixel = detail::tileToPixel(tm);
  GeoCoordinate2d tl_coords = detail::pixelToLatLong(top_left_pixel, depth);

  UTile tmbr(tm.x + 1, tm.y + 1);
  UPixel bottom_right_pixel = detail::tileToPixel(tmbr);
  GeoCoordinate2d br_coords =
      detail::pixelToLatLong(bottom_right_pixel, depth);

  out_bounds = GeoCoordinateBoundingBox2d(
      GeoCoordinate2d(tl_coords.getLongitude(), br_coords.getLatitude()),
      GeoCoordinate2d(br_coords.getLongitude(), tl_coords.getLatitude()));
}

std::string BingSystem::toInternalString(const QuadKey& self) const {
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

QuadKey BingSystem::fromInternalString(const std::string& in_string) const {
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

  QuadKey ret(Type::Bing);
  for (auto c : in_string) {
    switch (c) {
      case '2': {
        ret = ret.getChild(QuadKey::quadrant::south_west);
      } break;
      case '3': {
        ret = ret.getChild(QuadKey::quadrant::south_east);
      } break;
      case '0': {
        ret = ret.getChild(QuadKey::quadrant::north_west);
      } break;
      case '1': {
        ret = ret.getChild(QuadKey::quadrant::north_east);
      } break;
    }
  }
  return ret;
}

QuadKey BingSystem::getKeyFromLongitudeLatitudeAtDepth(
    const GeoCoordinate2d& coords, std::uint8_t depth) const {
  // Inclusion here consists of upper left
  // ul x------x------x
  //    |      |      |
  //    |      |      |
  //    x------x------x
  //    |      |      |
  //    |      |      |
  //    x------x------x
  UPixel ll_pixel = detail::latLongToPixel(coords, depth);
  UTile tile = detail::pixelToTile(ll_pixel);

  return detail::bingTileToQuadKey(tile, depth);
}

std::vector<QuadKey> BingSystem::getKeysFromLongitudeLatitudeBoundingBox(
    const GeoCoordinateBoundingBox2d& bounds, std::uint8_t depth) const {
  std::vector<QuadKey> out_keys;

  GeoCoordinate2d top_left(
      bounds.lowerLeft().getLongitude(), bounds.upperRight().getLatitude());
  GeoCoordinate2d bottom_right(
      bounds.upperRight().getLongitude(), bounds.lowerLeft().getLatitude());

  UPixel ul_pixel = detail::latLongToPixel(top_left, depth);
  UTile ul_tile = detail::pixelToTile(ul_pixel);

  UPixel lr_pixel = detail::latLongToPixel(bottom_right, depth);
  UTile lr_tile = detail::pixelToTile(lr_pixel);

  for (std::uint32_t x = ul_tile.x; x <= lr_tile.x; ++x) {
    for (std::uint32_t y = ul_tile.y; y <= lr_tile.y; ++y) {
      QuadKey key = detail::bingTileToQuadKey(UTile(x, y), depth);
      detail::insertVectorIfValidAndUnique(out_keys, key);
    }
  }

  return out_keys;
}

std::uint8_t BingSystem::maxDepth() const { return 23u; }

std::uint32_t BingSystem::maxRows(std::uint8_t depth) const {
  if (depth > maxDepth()) {
    return 0;
  }
  return 1 << depth;
}

std::uint32_t BingSystem::maxCols(std::uint8_t depth) const {
  if (depth > maxDepth()) {
    return 0;
  }
  return 1 << depth;
}
}  // namespace quad_keys
