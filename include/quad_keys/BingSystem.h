#ifndef QUAD_KEYS_BINGSYSTEM_H
#define QUAD_KEYS_BINGSYSTEM_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "quad_keys/GeoCoordinate2d.h"
#include "quad_keys/GeoCoordinateBoundingBox2d.h"
#include "quad_keys/QuadKeyTypes.h"
#include "quad_keys/System.h"

namespace quad_keys {
// Consult,
// https://msdn.microsoft.com/en-us/library/bb259689.aspx
// for more information.
class BingSystem : public System {
private:
  friend class QuadKey;

private:
  virtual void getGeoCoordinateBounds2d(
      GeoCoordinateBoundingBox2d& out_bounds, const QuadKey& self) const;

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
#endif  // QUAD_KEYS_BINGSYSTEM_H
