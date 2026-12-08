#ifndef QUAD_KEYS_S2CELL_H
#define QUAD_KEYS_S2CELL_H

#include <cstdint>
#include <ostream>
#include <string>
#include <vector>

#include "quad_keys/GeoCoordinate2d.h"
#include "quad_keys/QuadKey.h"
#include "quad_keys/QuadKeyTypes.h"

namespace quad_keys {
/// A cell of the S2 cell hierarchy: one of the six faces of a cube around
/// the globe, divided into 2^level by 2^level cells, level 0 to 30.
///
/// Inside a face a cell is a column, a row and a level, exactly what a
/// QuadKey holds, so a face is a quadtree like any other. What a QuadKey
/// lacks is the face, which is why this is a separate class that converts
/// to and from one QuadKey per face. The 64-bit id and the token are S2's
/// own (the face, the cell's position along the face's Hilbert curve, and
/// a trailing marker bit), so they match what Google's S2 library writes.
///
/// A cell is eight bytes, its S2 id, so it copies, compares, sorts and hashes
/// as cheaply as an integer. A default-constructed cell, and anything built
/// from out-of-range input, is not valid; every other function on it
/// returns another invalid cell or a zero.
class S2Cell {
private:
  // The whole cell is its S2 id: the face, the level and the position along
  // the curve. Zero is no cell, and every other value held here is valid.
  std::uint64_t m_id;

  struct IdTag {};
  S2Cell(std::uint64_t id, IdTag) :
      m_id(id) {}

public:
  /// The deepest level.
  static constexpr unsigned max_level = 30;

  /// The number of faces.
  static constexpr unsigned face_count = 6;

  /// An invalid cell.
  S2Cell();

  /// The cell at the given face (0 to 5), row and column (both below
  /// 2^level) and level (0 to 30), or an invalid cell if any is out of
  /// range. The column runs along S2's i axis and the row along its j axis.
  S2Cell(
      unsigned face, std::uint32_t row, std::uint32_t col, std::uint8_t level);

  /// The cell at the level that holds the coordinate.
  static S2Cell from_geo_coordinate(
      const GeoCoordinate2d& coordinate, std::uint8_t level);

  /// The cell with the given S2 id, or an invalid cell.
  static S2Cell from_id(std::uint64_t id);

  /// The cell with the given S2 token (the id in lower-case hexadecimal
  /// without trailing zeros), or an invalid cell.
  static S2Cell from_token(const std::string& token);

  /// The cell on the given face whose grid position is the key's. The
  /// key's depth is the level.
  static S2Cell from_quad_key(unsigned face, const QuadKey& key);

  bool is_valid() const { return m_id != 0; }

  /// The face, 0 to 5 (0 for an invalid cell). Read straight from the id.
  unsigned get_face() const;

  /// The level, 0 to 30 (0 for an invalid cell). Read straight from the id.
  std::uint8_t get_level() const;

  /// The row and column on the face. These walk the Hilbert curve down
  /// from the id, so they cost a step per level; keep the result if it is
  /// needed more than once.
  std::uint32_t get_row() const;
  std::uint32_t get_col() const;

  /// The S2 cell id, or 0 for an invalid cell.
  std::uint64_t get_id() const { return m_id; }

  /// The S2 token, or "X" for an invalid cell.
  std::string get_token() const;

  bool is_face() const { return is_valid() && get_level() == 0; }

  /// The cell one level up, or an invalid cell for a face.
  S2Cell get_parent() const;

  /// The ancestor at the given level, or an invalid cell if that is below
  /// this cell's own level.
  S2Cell get_ancestor(std::uint8_t level) const;

  /// The four cells one level down, in the order the curve visits them, or
  /// none for an invalid cell or one at level 30.
  std::vector<S2Cell> get_children() const;

  /// Whether other is this cell or lies inside it.
  bool contains(const S2Cell& other) const;

  /// The center of the cell.
  GeoCoordinate2d get_center() const;

  /// The same grid position as a QuadKey of the given type. Only the grid
  /// is carried over, not the geometry: a QuadKey's bounds follow its own
  /// type's projection, not the cube's. A type allows fewer levels than S2
  /// (23 for Bing, 15 for Morton), so for a cell deeper than that the
  /// result is the default QuadKey, whose type is Type::None.
  QuadKey to_quad_key(Type type) const;

  bool operator==(const S2Cell& rhs) const { return m_id == rhs.m_id; }

  bool operator!=(const S2Cell& rhs) const { return !((*this) == rhs); }

  /// Cells order by id, so a cell sorts next to its descendants.
  bool operator<(const S2Cell& rhs) const { return m_id < rhs.m_id; }

  friend std::ostream& operator<<(std::ostream& out, const S2Cell& obj) {
    return out << "face " << obj.get_face() << ", row " << obj.get_row()
               << ", col " << obj.get_col() << ", level "
               << static_cast<std::uint32_t>(obj.get_level());
  }
};
}  // namespace quad_keys

#endif  // QUAD_KEYS_S2CELL_H
