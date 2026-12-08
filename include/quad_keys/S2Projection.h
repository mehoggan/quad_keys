#ifndef QUAD_KEYS_S2PROJECTION_H
#define QUAD_KEYS_S2PROJECTION_H

#include <cstdint>

#include "quad_keys/GeoCoordinate2d.h"

namespace quad_keys {
/// How S2 maps the globe onto the six faces of a cube.
///
/// A point on the sphere belongs to the face its direction points at most
/// directly (0, 1, 2 are +x, +y, +z and 3, 4, 5 are -x, -y, -z). Inside the
/// face it has plane coordinates (u, v) in [-1, 1], which a quadratic curve
/// turns into (s, t) in [0, 1] so that cells have nearly equal areas. The
/// cell grid divides (s, t) evenly.
namespace s2_projection {
struct FaceCoordinate {
  unsigned m_face;
  double m_s;
  double m_t;
};

/// Longitude and latitude in degrees to a face and its (s, t).
FaceCoordinate face_coordinate_from_geo(const GeoCoordinate2d& coordinate);

/// The inverse of face_coordinate_from_geo().
GeoCoordinate2d geo_from_face_coordinate(const FaceCoordinate& coordinate);

/// The column (or row) of the leaf-level grid, 2^30 across, that holds s
/// (or t). Values outside [0, 1] are clamped to the edge.
std::uint32_t leaf_index_from_st(double st);
}  // namespace s2_projection
}  // namespace quad_keys

#endif  // QUAD_KEYS_S2PROJECTION_H
