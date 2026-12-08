#ifndef QUAD_KEYS_OSGEOSYSTEM_H
#define QUAD_KEYS_OSGEOSYSTEM_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "quad_keys/GeoCoordinate2d.h"
#include "quad_keys/GeoCoordinateBoundingBox2d.h"
#include "quad_keys/QuadKey.h"
#include "quad_keys/QuadKeyTypes.h"
#include "quad_keys/System.h"

namespace quad_keys {
// consult,
// http://www.maptiler.org/google-maps-coordinates-tile-bounds-projection/
// http://wiki.osgeo.org/wiki/tile_map_service_specification
// for more information.
class OsGeoSystem : public System {
private:
  friend class QuadKey;

private:
  virtual void getGeoCoordinateBounds2d(
      GeoCoordinateBoundingBox2d& outbounds, const QuadKey& self) const;

  virtual std::string toInternalString(const QuadKey& self) const;

  virtual QuadKey fromInternalString(const std::string& in_string) const;

  virtual QuadKey getKeyFromLongitudeLatitudeAtDepth(
      const GeoCoordinate2d& coords, std::uint8_t depth) const;

  virtual std::vector<QuadKey> getKeysFromLongitudeLatitudeBoundingBox(
      const GeoCoordinateBoundingBox2d& bounds, std::uint8_t depth) const;

  virtual std::uint8_t maxDepth() const;

  virtual std::uint32_t maxRows(std::uint8_t depth) const;

  virtual std::uint32_t maxCols(std::uint8_t depth) const;
};
}  // namespace quad_keys
#endif  // QUAD_KEYS_OSGEOSYSTEM_H
