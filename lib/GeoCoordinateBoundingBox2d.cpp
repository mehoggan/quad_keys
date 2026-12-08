#include "quad_keys/GeoCoordinateBoundingBox2d.h"

namespace quad_keys {
GeoCoordinateBoundingBox2d::GeoCoordinateBoundingBox2d() :
    m_lower_left(Longitude(180.0), Latitude(90.0)),
    m_upper_right(Longitude(-180.0), Latitude(-90.0)) {}

GeoCoordinateBoundingBox2d::GeoCoordinateBoundingBox2d(
    const GeoCoordinate2d& coordinate0, const GeoCoordinate2d& coordinate1) :
    m_lower_left(Longitude(180.0), Latitude(90.0)),
    m_upper_right(Longitude(-180.0), Latitude(-90.0)) {
  growToContain(coordinate0);
  growToContain(coordinate1);
}

bool GeoCoordinateBoundingBox2d::contains(
    const GeoCoordinate2d& coordinate) const {
  bool is_in = true;

  is_in &= isValid();
  is_in &= (coordinate.getLongitude() >= lowerLeft().getLongitude());
  is_in &= (coordinate.getLatitude() >= lowerLeft().getLatitude());
  is_in &= (coordinate.getLongitude() <= upperRight().getLongitude());
  is_in &= (coordinate.getLatitude() <= upperRight().getLatitude());

  return is_in;
}

void GeoCoordinateBoundingBox2d::growToContain(
    const GeoCoordinate2d& coordinate) {
  GeoCoordinate2d lower_left(
      std::min(m_lower_left.getLongitude(), coordinate.getLongitude()),
      std::min(m_lower_left.getLatitude(), coordinate.getLatitude()));
  GeoCoordinate2d upper_right(
      std::max(m_upper_right.getLongitude(), coordinate.getLongitude()),
      std::max(m_upper_right.getLatitude(), coordinate.getLatitude()));

  m_lower_left = lower_left;
  m_upper_right = upper_right;
}

bool GeoCoordinateBoundingBox2d::isValid() const {
  bool valid = true;

  valid &= (m_lower_left.getLongitude() <= m_upper_right.getLongitude());
  valid &= (m_lower_left.getLatitude() <= m_upper_right.getLatitude());

  return valid;
}
}  // namespace quad_keys
