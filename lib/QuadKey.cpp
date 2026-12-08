#include "quad_keys/QuadKey.h"

#include <exception>

#include "quad_keys/System.h"

namespace quad_keys {
QuadKey::QuadKey() :
    m_type(Type::None),
    m_row(0),
    m_col(0),
    m_depth(0),
    m_impl(&System::getSystemFromEnum(Type::None)) {}

QuadKey::QuadKey(Type t) :
    m_type(t),
    m_row(0),
    m_col(0),
    m_depth(0),
    m_impl(&System::getSystemFromEnum(t)) {}

QuadKey::QuadKey(
    Type t, std::uint32_t row, std::uint32_t col, std::uint8_t depth) :
    m_type(t),
    m_row(row),
    m_col(col),
    m_depth(depth),
    m_impl(&System::getSystemFromEnum(t)) {
  if (!m_impl->isValid((*this))) {
    (*this) = QuadKey();
  }
}

QuadKey::QuadKey(const QuadKey& other) :
    QuadTreeCell<QuadKey>(other),
    m_type(other.m_type),
    m_row(other.m_row),
    m_col(other.m_col),
    m_depth(other.m_depth),
    m_impl(other.m_impl) {}

QuadKey& QuadKey::operator=(const QuadKey& other) {
  m_type = other.m_type;
  m_row = other.m_row;
  m_col = other.m_col;
  m_depth = other.m_depth;
  m_impl = other.m_impl;

  return (*this);
}

std::string QuadKey::typeAsString() const { return typeToString(m_type); }

bool QuadKey::isRootKey() const { return m_impl->isRootKey((*this)); }

QuadKey QuadKey::getParent() const { return m_impl->getParent((*this)); }

bool QuadKey::isMyAncestor(const QuadKey& quad_key) const {
  return m_impl->isMyAncestor(quad_key, (*this));
}

QuadKey QuadKey::getAncestor(std::uint8_t depth_delta) const {
  return m_impl->getAncestor(depth_delta, (*this));
}

QuadKey QuadKey::getChild(quadrant quad_id) const {
  return m_impl->getChild(quad_id, (*this));
}

std::vector<QuadKey> QuadKey::getChildren() const {
  std::vector<QuadKey> out_keys;
  out_keys = m_impl->getChildren((*this));
  return out_keys;
}

std::vector<QuadKey> QuadKey::getDescendants(std::uint8_t depth_delta) const {
  std::vector<QuadKey> out_keys;
  out_keys = m_impl->getDescendants(depth_delta, (*this));
  return out_keys;
}

std::vector<QuadKey> QuadKey::getSiblings() const {
  std::vector<QuadKey> out_keys;
  out_keys = m_impl->getSiblings((*this));
  return out_keys;
}

std::vector<QuadKey> QuadKey::getNeighbors() const {
  std::vector<QuadKey> out_keys;
  out_keys = m_impl->getNeighbors((*this));
  return out_keys;
}

void QuadKey::getGeoCoordinateBounds2d(
    GeoCoordinateBoundingBox2d& out_bounds) const {
  m_impl->getGeoCoordinateBounds2d(out_bounds, (*this));
}

std::string QuadKey::toInternalString() const {
  return m_impl->toInternalString((*this));
}

QuadKey QuadKey::fromInternalString(Type t, const std::string& in_string) {
  return QuadKey(t).m_impl->fromInternalString(in_string);
}

QuadKey QuadKey::getKeyFromLongitudeLatitudeAtDepth(
    Type t, const GeoCoordinate2d& coords, std::uint8_t depth) {
  if (depth > QuadKey::maxDepth(t)) {
    return QuadKey();
  }

  QuadKey key =
      QuadKey(t).m_impl->getKeyFromLongitudeLatitudeAtDepth(coords, depth);
  return key;
}

std::vector<QuadKey> QuadKey::getKeysFromLongitudeLatitudeBoundingBox(
    Type t, const GeoCoordinateBoundingBox2d& bounds, std::uint8_t depth) {
  std::vector<QuadKey> out_keys;

  if (depth > QuadKey::maxDepth(t) || !bounds.isValid()) {
    return out_keys;
  }

  out_keys = QuadKey(t).m_impl->getKeysFromLongitudeLatitudeBoundingBox(
      bounds, depth);

  return out_keys;
}

std::uint8_t QuadKey::maxDepth(Type t) {
  return QuadKey(t).m_impl->maxDepth();
}

std::uint32_t QuadKey::maxRows(Type t, std::uint8_t depth) {
  return QuadKey(t).m_impl->maxRows(depth);
}

std::uint32_t QuadKey::maxCols(Type t, std::uint8_t depth) {
  return QuadKey(t).m_impl->maxCols(depth);
}

std::uint64_t QuadKey::maxTiles(Type t, std::uint8_t depth) {
  return maxCols(t, depth) * maxRows(t, depth);
}
}  // namespace quad_keys
