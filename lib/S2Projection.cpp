#include "quad_keys/S2Projection.h"

#include <algorithm>
#include <cmath>

namespace quad_keys {
namespace s2_projection {
namespace {
constexpr double pi = 3.14159265358979323846;
constexpr double degrees_per_radian = 180.0 / pi;
constexpr double leaf_cells_per_face = 1073741824.0;  // 2^30

struct Point {
  double m_x;
  double m_y;
  double m_z;
};

// Which face a direction points at most directly: the axis its largest
// component lies on, and the negative face if that component is negative.
unsigned face_of(const Point& point) {
  const double abs_x = std::fabs(point.m_x);
  const double abs_y = std::fabs(point.m_y);
  const double abs_z = std::fabs(point.m_z);
  unsigned axis = 2;
  double component = point.m_z;
  if (abs_x > abs_y) {
    if (abs_x > abs_z) {
      axis = 0;
      component = point.m_x;
    }
  } else if (abs_y > abs_z) {
    axis = 1;
    component = point.m_y;
  }
  return component < 0.0 ? axis + 3 : axis;
}

// Where the direction crosses the plane of the face, as (u, v).
void uv_from_point(unsigned face, const Point& p, double& u, double& v) {
  switch (face) {
    case 0:
      u = p.m_y / p.m_x;
      v = p.m_z / p.m_x;
      break;
    case 1:
      u = -p.m_x / p.m_y;
      v = p.m_z / p.m_y;
      break;
    case 2:
      u = -p.m_x / p.m_z;
      v = -p.m_y / p.m_z;
      break;
    case 3:
      u = p.m_z / p.m_x;
      v = p.m_y / p.m_x;
      break;
    case 4:
      u = p.m_z / p.m_y;
      v = -p.m_x / p.m_y;
      break;
    default:
      u = -p.m_y / p.m_z;
      v = -p.m_x / p.m_z;
      break;
  }
}

// A direction through (u, v) on the plane of the face, not normalized.
Point point_from_uv(unsigned face, double u, double v) {
  switch (face) {
    case 0:
      return {1.0, u, v};
    case 1:
      return {-u, 1.0, v};
    case 2:
      return {-u, -v, 1.0};
    case 3:
      return {-1.0, -v, -u};
    case 4:
      return {v, -1.0, -u};
    default:
      return {v, u, -1.0};
  }
}

// The quadratic curve that evens out cell areas, and its inverse.
double st_from_uv(double u) {
  return u >= 0.0 ? 0.5 * std::sqrt(1.0 + 3.0 * u)
                  : 1.0 - 0.5 * std::sqrt(1.0 - 3.0 * u);
}

double uv_from_st(double s) {
  return s >= 0.5 ? (1.0 / 3.0) * (4.0 * s * s - 1.0)
                  : (1.0 / 3.0) * (1.0 - 4.0 * (1.0 - s) * (1.0 - s));
}
}  // namespace

FaceCoordinate face_coordinate_from_geo(const GeoCoordinate2d& coordinate) {
  const double longitude =
      coordinate.get_longitude().val() / degrees_per_radian;
  const double latitude = coordinate.get_latitude().val() / degrees_per_radian;
  const double horizontal = std::cos(latitude);
  const Point point = {
      horizontal * std::cos(longitude),
      horizontal * std::sin(longitude),
      std::sin(latitude)};

  FaceCoordinate result = {face_of(point), 0.0, 0.0};
  double u = 0.0;
  double v = 0.0;
  uv_from_point(result.m_face, point, u, v);
  result.m_s = st_from_uv(u);
  result.m_t = st_from_uv(v);
  return result;
}

GeoCoordinate2d geo_from_face_coordinate(const FaceCoordinate& coordinate) {
  const Point point = point_from_uv(
      coordinate.m_face,
      uv_from_st(coordinate.m_s),
      uv_from_st(coordinate.m_t));
  const double longitude = std::atan2(point.m_y, point.m_x);
  const double latitude =
      std::atan2(point.m_z, std::hypot(point.m_x, point.m_y));
  return GeoCoordinate2d(
      Longitude(longitude * degrees_per_radian),
      Latitude(latitude * degrees_per_radian));
}

std::uint32_t leaf_index_from_st(double st) {
  if (!(st > 0.0)) {
    return 0;
  }
  const double scaled = st * leaf_cells_per_face;
  if (scaled >= leaf_cells_per_face) {
    return static_cast<std::uint32_t>(leaf_cells_per_face - 1.0);
  }
  return static_cast<std::uint32_t>(scaled);
}
}  // namespace s2_projection
}  // namespace quad_keys
