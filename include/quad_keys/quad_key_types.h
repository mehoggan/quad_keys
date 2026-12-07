#ifndef QUAD_KEYS_QUAD_KEY_TYPES_H
#define QUAD_KEYS_QUAD_KEY_TYPES_H

#include <string>

namespace quad_keys {
enum class Type { Bing, LatLon, Morton, None, OsGeo, UlpQnr };

std::string type_to_string(Type t);
}  // namespace quad_keys
#endif  // QUAD_KEYS_QUAD_KEY_TYPES_H
