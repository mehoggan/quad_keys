lib_LTLIBRARIES = libquad_keys_java.la
lib_LTLIBRARIES += libquad_keys_python.la

BINDINGS_DIR = $(abs_top_srcdir)/bindings

.PHONY: clean_bindings
clean_bindings: ./java/quad_keys/src/main/jni/QuadKeysJava.cpp ./python/native/QuadKeysPython.cpp
	rm -rf ./python/native/QuadKeysPython.cpp ./java/quad_keys/src/main/jni/QuadKeysJava.cpp

./java/quad_keys/src/main/jni/QuadKeysJava.cpp: Makefile $(BINDINGS_DIR)/quad_keys.swig
	swig \
  	-c++ \
  	-java \
  	-package com.quad_keys \
  	-I$(abs_top_srcdir)/include \
  	-o $(BINDINGS_DIR)/java/quad_keys/src/main/jni/QuadKeysJava.cpp \
  	-outdir $(BINDINGS_DIR)/java/quad_keys/src/main/java/com/quad_keys \
  	$(BINDINGS_DIR)/quad_keys.swig

libquad_keys_java_la_SOURCES = \
	./java/quad_keys/src/main/jni/QuadKeysJava.cpp

libquad_keys_java_la_CPPFLAGS = -Werror -Wall -pedantic \
	-Wno-strict-aliasing \
	-I$(abs_top_srcdir)/include \
	-I$(jni_home) \
	-I$(jni_md_home)

libquad_keys_java_la_LIBADD = \
		$(abs_top_builddir)/lib/libquad_keys.la

./python/native/QuadKeysPython.cpp: Makefile $(BINDINGS_DIR)/quad_keys.swig
	swig \
  	-c++ \
  	-python \
  	-I$(abs_top_srcdir)/include \
  	-o $(BINDINGS_DIR)/python/native/QuadKeysPython.cpp \
  	-outdir $(BINDINGS_DIR)/python/quad_keys \
  	$(BINDINGS_DIR)/quad_keys.swig

libquad_keys_python_la_CPPFLAGS = -Werror -Wall -pedantic \
	-Wno-deprecated-declarations \
	-I$(abs_top_srcdir)/include \
	-I$(python_includes)

libquad_keys_python_la_SOURCES = \
	./python/native/QuadKeysPython.cpp

libquad_keys_python_la_LIBADD = \
		$(abs_top_builddir)/lib/libquad_keys.la

CLEANFILES = *.cpp
