#ifndef QUAD_KEYS_QUADKEY_H
#define QUAD_KEYS_QUADKEY_H

#include <algorithm>
#include <cstdint>
#include <ostream>
#include <string>
#include <vector>

#include "quad_keys/GeoCoordinate2d.h"
#include "quad_keys/GeoCoordinateBoundingBox2d.h"
#include "quad_keys/QuadKeyTypes.h"
#include "quad_keys/QuadTreeCell.h"

//                        0
//      0                                        1
//  0       1                                2       3
// 0 1     2 3                              4 5     6 7
// Row or column math equates to
// descendant = 2^depth * ancestor + offset
// ancestor = (descendant - offset) / 2^depth
namespace quad_keys {
class System;

class QuadKey : public QuadTreeCell<QuadKey> {
private:
  Type m_type;
  std::uint32_t m_row;
  std::uint32_t m_col;
  std::uint8_t m_depth;
  System* m_impl;

public:
  enum class quadrant {
    south_west = 0,
    south_east = 1,
    north_west = 2,
    north_east = 3,
  };

  QuadKey();

  explicit QuadKey(Type t);

  QuadKey(Type t, std::uint32_t row, std::uint32_t col, std::uint8_t depth);

  QuadKey(const QuadKey& other);

  QuadKey& operator=(const QuadKey& other);

  // Function that can be implemented in row column space
  Type getType() const { return m_type; }

  std::string typeAsString() const;

  std::uint32_t getRow() const { return m_row; }

  std::uint32_t getCol() const { return m_col; }

  std::uint8_t getDepth() const { return m_depth; }

  // Functions that cannot be implemented in row column space generically
  bool isRootKey() const;

  /// Whether the other key is of the same type, so that one can contain the
  /// other (what QuadTreeCell::contains() asks).
  bool isInSameTree(const QuadKey& other) const {
    return m_type == other.m_type;
  }

  QuadKey getParent() const;

  bool isMyAncestor(const QuadKey& quad_key) const;

  QuadKey getAncestor(std::uint8_t depth_delta) const;

  QuadKey getChild(quadrant quad_id) const;

  std::vector<QuadKey> getChildren() const;

  std::vector<QuadKey> getDescendants(std::uint8_t depth_delta) const;

  std::vector<QuadKey> getSiblings() const;

  std::vector<QuadKey> getNeighbors() const;

  // Functions that are unique to a given System's implementation.
  void getGeoCoordinateBounds2d(GeoCoordinateBoundingBox2d& out_bounds) const;

  std::string toInternalString() const;

  // Static functions that cannot be implemented in row column space at
  // all
  static QuadKey fromInternalString(Type t, const std::string& in_string);

  static QuadKey getKeyFromLongitudeLatitudeAtDepth(
      Type t, const GeoCoordinate2d& coords, std::uint8_t depth);

  static std::vector<QuadKey> getKeysFromLongitudeLatitudeBoundingBox(
      Type t, const GeoCoordinateBoundingBox2d& bounds, std::uint8_t depth);

  static std::uint8_t maxDepth(Type t);

  static std::uint32_t maxRows(Type t, std::uint8_t depth);

  static std::uint32_t maxCols(Type t, std::uint8_t depth);

  static std::uint64_t maxTiles(Type t, std::uint8_t depth);

  bool operator<(const QuadKey& rhs) const {
    return m_row < rhs.m_row || (!(m_row < rhs.m_row) && m_col < rhs.m_col) ||
        ((!(m_row < rhs.m_row) && !(m_col < rhs.m_col)) &&
         m_depth < rhs.m_depth);
  }

  bool operator==(const QuadKey& rhs) const {
    return m_row == rhs.m_row && m_col == rhs.m_col && m_type == rhs.m_type &&
        m_depth == rhs.m_depth;
  }

  bool operator!=(const QuadKey& rhs) const { return !((*this) == rhs); }

  friend std::ostream& operator<<(std::ostream& out, const QuadKey& obj) {
    return out << obj.typeAsString() << ", " << obj.getRow() << ", "
               << obj.getCol() << ", "
               << static_cast<std::uint32_t>(obj.getDepth());
  }
};
}  // namespace quad_keys

#endif  // QUAD_KEYS_QUADKEY_H
