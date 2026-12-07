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
		UlpQnrSystemTest.cpp

gtest_libquad_keys_LDADD = \
		$(abs_top_builddir)/lib/libquad_keys.la

gtest_libquad_keys_LDADD += -lgtest -lgmock

gtest_libquad_keys_LDADD += -lm
gtest_libquad_keys_LDFLAGS = -pthread

CLEANFILES = *.o
CLEANDIRS = deps/ .lib/
