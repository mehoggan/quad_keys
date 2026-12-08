#ifndef QUAD_KEYS_SYSTEM_H
#define QUAD_KEYS_SYSTEM_H

#include <algorithm>
#include <cstdint>
#include <memory>
#include <sstream>
#include <vector>

#include "quad_keys/GeoCoordinate2d.h"
#include "quad_keys/GeoCoordinateBoundingBox2d.h"
#include "quad_keys/QuadKey.h"
#include "quad_keys/QuadKeyTypes.h"
#include "quad_keys/Utils.h"

namespace quad_keys {
class System {
private:
  friend class QuadKey;

public:
  System();

protected:
  static System& getSystemFromEnum(Type system_type);

  virtual bool isValid(const QuadKey& key) const;

  virtual bool isRootKey(const QuadKey& self) const;

  virtual QuadKey getParent(const QuadKey& self) const;

  virtual bool isMyAncestor(const QuadKey& qk, const QuadKey& self) const;

  virtual QuadKey getAncestor(
      std::uint8_t depth_delta, const QuadKey& self) const;

  virtual QuadKey getChild(
      QuadKey::quadrant quad_id, const QuadKey& self) const;

  virtual std::vector<QuadKey> getChildren(const QuadKey& self) const;

  virtual std::vector<QuadKey> getDescendants(
      std::uint8_t depth_delta, const QuadKey& self) const;

  virtual std::vector<QuadKey> getSiblings(const QuadKey& self) const;

  virtual std::vector<QuadKey> getNeighbors(const QuadKey& self) const;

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
#endif  // QUAD_KEYS_SYSTEM_H
