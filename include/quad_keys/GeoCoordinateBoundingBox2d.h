#ifndef QUAD_KEYS_GEOCOORDINATEBOUNDINGBOX2D_H
#define QUAD_KEYS_GEOCOORDINATEBOUNDINGBOX2D_H

#include "quad_keys/GeoCoordinate2d.h"

namespace quad_keys {
class GeoCoordinateBoundingBox2d {
private:
  GeoCoordinate2d m_lower_left;
  GeoCoordinate2d m_upper_right;

public:
  GeoCoordinateBoundingBox2d();

  GeoCoordinateBoundingBox2d(
      const GeoCoordinate2d& coordinate0, const GeoCoordinate2d& coordinate1);

  bool contains(const GeoCoordinate2d& coordinate) const;
  void growToContain(const GeoCoordinate2d& coordinate);

  const GeoCoordinate2d& lowerLeft() const { return m_lower_left; }
  const GeoCoordinate2d& upperRight() const { return m_upper_right; }
  const GeoCoordinate2d upperLeft() const {
    return GeoCoordinate2d(
        m_lower_left.getLongitude(), m_upper_right.getLatitude());
  }
  const GeoCoordinate2d lowerRight() const {
    return GeoCoordinate2d(
        m_upper_right.getLongitude(), m_lower_left.getLatitude());
  }
  bool operator==(const GeoCoordinateBoundingBox2d& rhs) const {
    return (
        m_lower_left == rhs.m_lower_left &&
        m_upper_right == rhs.m_upper_right);
  }
  friend std::ostream& operator<<(
      std::ostream& out, const GeoCoordinateBoundingBox2d& obj) {
    return out << "[" << obj.m_lower_left << "," << obj.m_upper_right << "]";
  }

  bool isValid() const;
};
}  // namespace quad_keys
#endif  // QUAD_KEYS_GEOCOORDINATEBOUNDINGBOX2D_H
