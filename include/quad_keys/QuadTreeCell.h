#ifndef QUAD_KEYS_QUADTREECELL_H
#define QUAD_KEYS_QUADTREECELL_H

#include <cstdint>

namespace quad_keys {
/// What QuadKey and S2Cell share: a cell of a quadtree, addressed by a row
/// and a column in a grid that is 2^depth cells across, so each cell holds
/// four cells of the next depth.
///
/// This is a base class for static polymorphism (the curiously recurring
/// template pattern), not a virtual one. It has no data and no virtual
/// functions, so deriving from it adds nothing to the size of a cell, which
/// matters when a map holds many of them. Because it is not virtual it is
/// not meant to be used through a pointer or reference to the base.
///
/// The derived class must provide
///
///   std::uint32_t getRow() const;
///   std::uint32_t getCol() const;
///   std::uint8_t getDepth() const;
///   bool isInSameTree(const Derived& other) const;
///
/// The last says whether two cells belong to the same quadtree: the same
/// type for a QuadKey, the same face for an S2Cell. Cells of different
/// trees never contain one another.
template <typename Derived>
class QuadTreeCell {
protected:
  QuadTreeCell() = default;
  QuadTreeCell(const QuadTreeCell&) = default;
  QuadTreeCell& operator=(const QuadTreeCell&) = default;
  ~QuadTreeCell() = default;

private:
  const Derived& derived() const { return static_cast<const Derived&>(*this); }

public:
  /// How many cells wide and high the grid at this cell's depth is.
  std::uint64_t getCellsAcross() const {
    return std::uint64_t{1} << derived().getDepth();
  }

  /// Whether this is the one cell at depth 0 that holds all the others.
  bool isRootCell() const { return derived().getDepth() == 0; }

  /// The row of the ancestor at the given depth, which must not be deeper
  /// than this cell. The ancestor at this cell's own depth is this cell.
  std::uint32_t getAncestorRow(std::uint8_t depth) const {
    return derived().getRow() >> (derived().getDepth() - depth);
  }

  /// The column of the ancestor at the given depth, under the same rule as
  /// getAncestorRow().
  std::uint32_t getAncestorCol(std::uint8_t depth) const {
    return derived().getCol() >> (derived().getDepth() - depth);
  }

  /// Whether other is this cell or lies inside it.
  bool contains(const Derived& other) const {
    return derived().isInSameTree(other) &&
        other.getDepth() >= derived().getDepth() &&
        other.getAncestorRow(derived().getDepth()) == derived().getRow() &&
        other.getAncestorCol(derived().getDepth()) == derived().getCol();
  }
};
}  // namespace quad_keys

#endif  // QUAD_KEYS_QUADTREECELL_H
