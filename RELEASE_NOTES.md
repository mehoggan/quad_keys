# Release notes

## v0.1.0

Package versions follow the tag (`0.1.0`), and development builds after it
are `0.1.0+N.g<commit>`.

### Functions and methods are camelBack

From this tag on, every function and member function in quad_keys is
`camelBack`, matching vulkan_graphix. The repository name stays
`quad_keys`, and so do namespaces, variables, parameters and enumerators.

**This breaks existing code.** The rule is mechanical: drop the underscores
and capitalise each following word. The Java and Python bindings are
generated from the same names, so they change too.

| Before | From v0.1.0 |
|---|---|
| `QuadKey::get_row()` / `get_col()` / `get_depth()` / `get_type()` | `getRow()` / `getCol()` / `getDepth()` / `getType()` |
| `QuadKey::get_parent()` / `get_children()` / `get_siblings()` / `get_neighbors()` | `getParent()` / `getChildren()` / `getSiblings()` / `getNeighbors()` |
| `QuadKey::is_my_ancestor()` / `is_root_key()` | `isMyAncestor()` / `isRootKey()` |
| `QuadKey::get_key_from_longitude_latitude_at_depth()` | `QuadKey::getKeyFromLongitudeLatitudeAtDepth()` |
| `QuadKey::to_internal_string()` / `from_internal_string()` | `toInternalString()` / `fromInternalString()` |
| `QuadKey::max_depth()` / `max_rows()` / `max_cols()` / `max_tiles()` | `maxDepth()` / `maxRows()` / `maxCols()` / `maxTiles()` |
| `GeoCoordinate2d::get_latitude()` / `get_longitude()` | `getLatitude()` / `getLongitude()` |
| `GeoCoordinateBoundingBox2d::lower_left()` / `upper_right()` / `is_valid()` | `lowerLeft()` / `upperRight()` / `isValid()` |
| `S2Cell::from_geo_coordinate()` / `get_id()` / `get_token()` | `fromGeoCoordinate()` / `getId()` / `getToken()` |

### New

- `QuadTreeCell<Derived>`, a base class that `QuadKey` and `S2Cell` share
  for the grid logic they have in common (`getCellsAcross()`,
  `isRootCell()`, `getAncestorRow()`, `getAncestorCol()`, `contains()`).
  It has no data and no virtual functions, so `sizeof(QuadKey)` is
  unchanged; a test fails the build if that ever stops being true.
- `S2Cell::getDepth()`, the same value as `getLevel()`, so both classes
  answer the questions the base class asks.
- `QuadKey::contains()`, inherited from the base class.

## v0.0.1

First tagged release. Package versions follow the tag (`0.0.1`), and
development builds after it are `0.0.1+N.g<commit>`.

### File names are CamelCase

From this tag on, every C++ source file in quad_keys is named in
CamelCase, matching vulkan_graphix, and every public header's include guard
is its path below `include/`, upper-cased.

**This breaks existing `#include` lines.** Update them like this:

| Before | From v0.0.1 |
|---|---|
| `quad_keys/bing_system.h` | `quad_keys/BingSystem.h` |
| `quad_keys/geo_coordinate2d.h` | `quad_keys/GeoCoordinate2d.h` |
| `quad_keys/geo_coordinate_bounding_box2d.h` | `quad_keys/GeoCoordinateBoundingBox2d.h` |
| `quad_keys/lat_lon_system.h` | `quad_keys/LatLonSystem.h` |
| `quad_keys/morton_system.h` | `quad_keys/MortonSystem.h` |
| `quad_keys/none_system.h` | `quad_keys/NoneSystem.h` |
| `quad_keys/osgeo_system.h` | `quad_keys/OsgeoSystem.h` |
| `quad_keys/quad_key.h` | `quad_keys/QuadKey.h` |
| `quad_keys/quad_key_types.h` | `quad_keys/QuadKeyTypes.h` |
| `quad_keys/system.h` | `quad_keys/System.h` |
| `quad_keys/ulp_qnr_system.h` | `quad_keys/UlpQnrSystem.h` |
| `quad_keys/utils.h` | `quad_keys/Utils.h` |

Namespaces, class names, the library name (`libquad_keys`) and the
pkg-config name (`quad_keys`) are unchanged, so only the include lines
need editing. Test files are now named `<Subject>Test.cpp`.

New headers added after this point follow the same rule.

### Other changes

- The sources are formatted with clang-format using the same rules as
  vulkan_graphix, and a pre-commit hook (`.githooks/pre-commit`) formats
  staged files. CI fails on unformatted code.
- Installs its headers and a `quad_keys.pc` pkg-config file.
- Versioned `.deb` (Ubuntu 24.04) and `.rpm` (Rocky Linux 9) packages are
  built by CI: `libquad-keys`, and `libquad-keys-dev` (`-devel` on rpm).
