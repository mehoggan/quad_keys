#include "quad_keys/S2Cell.h"

#include <cstddef>

#include "quad_keys/S2Hilbert.h"
#include "quad_keys/S2Projection.h"

namespace quad_keys {
namespace {
// An S2 id is the face in its top 3 bits, then the position along the face's
// curve in pairs of bits, level by level, then a single 1 marking where the
// pairs end, then zeros down to the lowest bit.
constexpr unsigned face_shift = 61;
constexpr std::uint64_t below_face_mask = (std::uint64_t{1} << face_shift) - 1;
constexpr std::size_t token_digits = 16;

// The place of the marker bit, 0 to 60, or 61 when there is none.
unsigned markerPlace(std::uint64_t id) {
  const std::uint64_t below_face = id & below_face_mask;
  if (below_face == 0) {
    return face_shift;
  }
  unsigned place = 0;
  while (((below_face >> place) & 1u) == 0) {
    ++place;
  }
  return place;
}

// The id of the cell at the level, from its face and position.
std::uint64_t encode(unsigned face, std::uint64_t position, unsigned level) {
  const unsigned below = 2 * (S2Cell::max_level - level);
  return (static_cast<std::uint64_t>(face) << face_shift) |
      (((position << 1) | 1u) << below);
}

// The row and column of a valid id.
void decode(std::uint64_t id, std::uint32_t& out_row, std::uint32_t& out_col) {
  const unsigned face = static_cast<unsigned>(id >> face_shift);
  const unsigned marker = markerPlace(id);
  const unsigned level = S2Cell::max_level - marker / 2;
  const std::uint64_t position = ((id & below_face_mask) >> (marker + 1)) &
      ((std::uint64_t{1} << (2 * level)) - 1);
  s2_hilbert::ijFromPosition(face, position, level, out_col, out_row);
}
}  // namespace

S2Cell::S2Cell() :
    m_id(0) {}

S2Cell::S2Cell(
    unsigned face, std::uint32_t row, std::uint32_t col, std::uint8_t level) :
    m_id(0) {
  if (face >= face_count || level > max_level) {
    return;
  }
  const std::uint64_t cells_across = std::uint64_t{1} << level;
  if (row >= cells_across || col >= cells_across) {
    return;
  }
  m_id =
      encode(face, s2_hilbert::positionFromIj(face, col, row, level), level);
}

S2Cell S2Cell::fromGeoCoordinate(
    const GeoCoordinate2d& coordinate, std::uint8_t level) {
  if (level > max_level) {
    return S2Cell();
  }
  const s2_projection::FaceCoordinate face_coordinate =
      s2_projection::faceCoordinateFromGeo(coordinate);
  const unsigned drop = max_level - level;
  const std::uint32_t col =
      s2_projection::leafIndexFromSt(face_coordinate.m_s) >> drop;
  const std::uint32_t row =
      s2_projection::leafIndexFromSt(face_coordinate.m_t) >> drop;
  return S2Cell(face_coordinate.m_face, row, col, level);
}

S2Cell S2Cell::fromId(std::uint64_t id) {
  if ((id >> face_shift) >= face_count) {
    return S2Cell();
  }
  // The marker bit must exist and sit at an even place.
  const unsigned marker = markerPlace(id);
  if (marker >= face_shift || (marker & 1u) != 0) {
    return S2Cell();
  }
  return S2Cell(id, IdTag());
}

S2Cell S2Cell::fromToken(const std::string& token) {
  if (token.empty() || token.size() > token_digits) {
    return S2Cell();
  }
  std::uint64_t id = 0;
  for (std::size_t index = 0; index < token_digits; ++index) {
    std::uint64_t digit = 0;
    if (index < token.size()) {
      const char letter = token[index];
      if (letter >= '0' && letter <= '9') {
        digit = static_cast<std::uint64_t>(letter - '0');
      } else if (letter >= 'a' && letter <= 'f') {
        digit = static_cast<std::uint64_t>(letter - 'a' + 10);
      } else if (letter >= 'A' && letter <= 'F') {
        digit = static_cast<std::uint64_t>(letter - 'A' + 10);
      } else {
        return S2Cell();
      }
    }
    id = (id << 4) | digit;
  }
  return fromId(id);
}

S2Cell S2Cell::fromQuadKey(unsigned face, const QuadKey& key) {
  if (key.getType() == Type::None) {
    return S2Cell();
  }
  return S2Cell(face, key.getRow(), key.getCol(), key.getDepth());
}

unsigned S2Cell::getFace() const {
  return static_cast<unsigned>(m_id >> face_shift);
}

std::uint8_t S2Cell::getLevel() const {
  if (!isValid()) {
    return 0;
  }
  return static_cast<std::uint8_t>(max_level - markerPlace(m_id) / 2);
}

std::uint32_t S2Cell::getRow() const {
  std::uint32_t row = 0;
  std::uint32_t col = 0;
  if (isValid()) {
    decode(m_id, row, col);
  }
  return row;
}

std::uint32_t S2Cell::getCol() const {
  std::uint32_t row = 0;
  std::uint32_t col = 0;
  if (isValid()) {
    decode(m_id, row, col);
  }
  return col;
}

std::string S2Cell::getToken() const {
  if (!isValid()) {
    return "X";
  }
  static const char digits[] = "0123456789abcdef";
  std::uint64_t id = m_id;
  std::string token(token_digits, '0');
  for (std::size_t index = token_digits; index > 0; --index) {
    token[index - 1] = digits[id & 15u];
    id >>= 4;
  }
  token.erase(token.find_last_not_of('0') + 1);
  return token;
}

S2Cell S2Cell::getParent() const {
  if (!isValid() || getLevel() == 0) {
    return S2Cell();
  }
  return getAncestor(static_cast<std::uint8_t>(getLevel() - 1));
}

S2Cell S2Cell::getAncestor(std::uint8_t level) const {
  if (!isValid() || level > getLevel()) {
    return S2Cell();
  }
  // Keep the bits above the ancestor's marker, set the marker, clear the rest.
  const std::uint64_t marker = std::uint64_t{1} << (2 * (max_level - level));
  return S2Cell((m_id & (~marker + 1)) | marker, IdTag());
}

std::vector<S2Cell> S2Cell::getChildren() const {
  std::vector<S2Cell> children;
  if (!isValid() || getLevel() >= max_level) {
    return children;
  }
  // The children's markers are two bits lower than this cell's; the four of
  // them sit at odd multiples of that marker, in the order the curve visits.
  const std::uint64_t marker = m_id & (~m_id + 1);
  const std::uint64_t child_marker = marker >> 2;
  for (std::uint64_t number = 0; number < 4; ++number) {
    children.push_back(
        S2Cell(m_id - marker + (2 * number + 1) * child_marker, IdTag()));
  }
  return children;
}

bool S2Cell::contains(const S2Cell& other) const {
  return isValid() && other.isValid() && other.getLevel() >= getLevel() &&
      other.getAncestor(getLevel()) == *this;
}

GeoCoordinate2d S2Cell::getCenter() const {
  if (!isValid()) {
    return GeoCoordinate2d();
  }
  std::uint32_t row = 0;
  std::uint32_t col = 0;
  decode(m_id, row, col);
  const double cells_across =
      static_cast<double>(std::uint64_t{1} << getLevel());
  s2_projection::FaceCoordinate face_coordinate = {
      getFace(),
      (static_cast<double>(col) + 0.5) / cells_across,
      (static_cast<double>(row) + 0.5) / cells_across};
  return s2_projection::geoFromFaceCoordinate(face_coordinate);
}

QuadKey S2Cell::toQuadKey(Type type) const {
  if (!isValid()) {
    return QuadKey();
  }
  std::uint32_t row = 0;
  std::uint32_t col = 0;
  decode(m_id, row, col);
  const QuadKey key(type, row, col, getLevel());
  return key.getType() == type ? key : QuadKey();
}
}  // namespace quad_keys
