TESTS = gtest_libquad_keys
check_PROGRAMS = gtest_libquad_keys

gtest_libquad_keys_CPPFLAGS = -Werror -Wall -pedantic \
		-Wno-deprecated-declarations \
		-Wno-enum-constexpr-conversion \
	  -I$(abs_top_srcdir)/include \
	  -I$(abs_top_srcdir)/test/include

gtest_libquad_keys_SOURCES = main.cpp \
		BingSystemTest.cpp \
		GeoCoordinate2dTest.cpp \
		GeoCoordinateBoundingBox2dTest.cpp \
		LatLongSystemTest.cpp \
		MortonSystemTest.cpp \
		OsgeoSystemTest.cpp \
		QuadKeyTest.cpp \
		QuadTreeCellTest.cpp \
		S2CellTest.cpp \
		S2HilbertTest.cpp \
		S2ProjectionTest.cpp \
		UlpQnrSystemTest.cpp

gtest_libquad_keys_LDADD = \
		$(abs_top_builddir)/lib/libquad_keys.la

gtest_libquad_keys_LDADD += -lgtest -lgmock

# Google's S2 library is the reference the cells are checked against. It is
# optional and only for these tests: quad_keys never links it.
if HAVE_S2
gtest_libquad_keys_SOURCES += S2ReferenceTest.cpp
gtest_libquad_keys_CPPFLAGS += -DQUAD_KEYS_HAVE_S2=1
gtest_libquad_keys_LDADD += -ls2
endif

gtest_libquad_keys_LDADD += -lm
gtest_libquad_keys_LDFLAGS = -pthread

CLEANFILES = *.o
CLEANDIRS = deps/ .lib/
