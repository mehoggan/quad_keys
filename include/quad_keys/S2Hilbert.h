#ifndef QUAD_KEYS_S2HILBERT_H
#define QUAD_KEYS_S2HILBERT_H

#include <cstdint>

namespace quad_keys {
/// The Hilbert curve that orders the cells of each S2 cube face.
///
/// A face is a square grid of 2^level by 2^level cells. Cell (i, j) is
/// numbered along the curve, and the numbers of a cell's four children are
/// the cell's own number followed by two more bits. Which way the curve
/// runs inside a cell (its orientation) is one of four, and a face starts
/// in orientation 0 for even faces and 1 for odd faces, so that all six
/// faces are right-handed.
namespace s2_hilbert {
/// The deepest level of S2 cells.
constexpr unsigned max_level = 30;

/// The number of cube faces.
constexpr unsigned face_count = 6;

/// Returns the position along the curve, 2 * level bits wide, of the cell
/// at column i and row j (both below 2^level) on the given face.
std::uint64_t position_from_ij(
    unsigned face, std::uint32_t i, std::uint32_t j, unsigned level);

/// The inverse of position_from_ij().
void ij_from_position(
    unsigned face,
    std::uint64_t position,
    unsigned level,
    std::uint32_t& out_i,
    std::uint32_t& out_j);
}  // namespace s2_hilbert
}  // namespace quad_keys

#endif  // QUAD_KEYS_S2HILBERT_H
