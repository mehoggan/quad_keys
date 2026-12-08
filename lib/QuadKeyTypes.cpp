#include "quad_keys/QuadKeyTypes.h"

namespace quad_keys {
std::string typeToString(Type t) {
  switch (t) {
    case Type::Bing:
      return "bing";
    case Type::LatLon:
      return "lat_long";
    case Type::Morton:
      return "morton";
    case Type::None:
      return "none";
    case Type::OsGeo:
      return "os_geo";
    case Type::UlpQnr:
      return "ulp_qnr";
    default:
      return "";
  }
}
}  // namespace quad_keys
