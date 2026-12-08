#ifndef QUAD_KEYS_QUADKEYTYPES_H
#define QUAD_KEYS_QUADKEYTYPES_H

#include <string>

namespace quad_keys {
enum class Type { Bing, LatLon, Morton, None, OsGeo, UlpQnr };

std::string typeToString(Type t);
}  // namespace quad_keys
#endif  // QUAD_KEYS_QUADKEYTYPES_H
