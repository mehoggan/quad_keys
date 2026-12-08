SUBDIRS = lib test bindings
ACLOCAL_AMFLAGS = -I m4

# The public headers, installed as <quad_keys/...>, and the pkg-config file
# that points at them.
quad_keysdir = $(includedir)/quad_keys
quad_keys_HEADERS = \
	include/quad_keys/BingSystem.h \
	include/quad_keys/GeoCoordinate2d.h \
	include/quad_keys/GeoCoordinateBoundingBox2d.h \
	include/quad_keys/LatLonSystem.h \
	include/quad_keys/MortonSystem.h \
	include/quad_keys/NoneSystem.h \
	include/quad_keys/OsgeoSystem.h \
	include/quad_keys/QuadKey.h \
	include/quad_keys/QuadKeyTypes.h \
	include/quad_keys/QuadTreeCell.h \
	include/quad_keys/S2Cell.h \
	include/quad_keys/S2Hilbert.h \
	include/quad_keys/S2Projection.h \
	include/quad_keys/System.h \
	include/quad_keys/UlpQnrSystem.h \
	include/quad_keys/Utils.h

pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = quad_keys.pc
EXTRA_DIST = quad_keys.pc.in packaging
CLEANFILES = *.o
CLEANDIRS = deps/ .lib/
