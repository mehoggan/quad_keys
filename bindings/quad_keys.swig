#if defined(SWIGPYTHON)
%module quad_keys
#elif defined(SWIGJAVA)
%module quad_keys_java
#endif

%{
#include "quad_keys/QuadKey.h"
%}

%include "operators.i"

%include <stdint.i>
%include <std_string.i>

%include "quad_keys/GeoCoordinate2d.h"
%include "quad_keys/GeoCoordinateBoundingBox2d.h"
%include "quad_keys/QuadKeyTypes.h"

%rename(GeoCoordinate2d) QuadKeys::GeoCoordinate2d;

%include "quad_keys/QuadTreeCell.h"
%template(QuadKeyCell) quad_keys::QuadTreeCell<quad_keys::QuadKey>;

%include "quad_keys/QuadKey.h"

%include <std_vector.i>
%template(QuadKeysVector) std::vector<quad_keys::QuadKey>;

