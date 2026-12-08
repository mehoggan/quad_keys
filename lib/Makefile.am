lib_LTLIBRARIES = libquad_keys.la

libquad_keys_la_CPPFLAGS = -Werror -Wall -pedantic \
	  -Wno-deprecated-declarations \
		-Wno-enum-constexpr-conversion \
		-Wno-sign-conversion \
		-Wno-shorten-64-to-32 \
		-I$(abs_top_srcdir)/include

libquad_keys_la_SOURCES = BingSystem.cpp \
		GeoCoordinate2d.cpp \
		GeoCoordinateBoundingBox2d.cpp \
		LatLonSystem.cpp \
		MortonSystem.cpp \
		NoneSystem.cpp \
		OsgeoSystem.cpp \
		QuadKey.cpp \
		QuadKeyTypes.cpp \
		S2Cell.cpp \
		S2Hilbert.cpp \
		S2Projection.cpp \
		System.cpp \
		UlpQnrSystem.cpp \
		Utils.cpp


if LINUX
libquad_keys_la_LIBADD = $(INIT_LIBS) -lm
else
libquad_keys_la_LIBADD = $(INIT_LIBS)
endif
