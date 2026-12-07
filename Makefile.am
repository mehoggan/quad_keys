SUBDIRS = lib test bindings
ACLOCAL_AMFLAGS = -I m4

# The public headers, installed as <quad_keys/...>, and the pkg-config file
# that points at them.
quad_keysdir = $(includedir)/quad_keys
quad_keys_HEADERS = \
	include/quad_keys/bing_system.h \
	include/quad_keys/geo_coordinate2d.h \
	include/quad_keys/geo_coordinate_bounding_box2d.h \
	include/quad_keys/lat_lon_system.h \
	include/quad_keys/morton_system.h \
	include/quad_keys/none_system.h \
	include/quad_keys/osgeo_system.h \
	include/quad_keys/quad_key.h \
	include/quad_keys/quad_key_types.h \
	include/quad_keys/system.h \
	include/quad_keys/ulp_qnr_system.h \
	include/quad_keys/utils.h

pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = quad_keys.pc
EXTRA_DIST = quad_keys.pc.in packaging
CLEANFILES = *.o
CLEANDIRS = deps/ .lib/
