# User Notes

# S2 cells

`quad_keys/S2Cell.h` is a cell of Google's S2 hierarchy: one of six cube
faces, each divided into a quadtree, levels 0 to 30. A face is a
row, column and level grid like a `QuadKey`, but a `QuadKey` has no face,
so `S2Cell` is its own class. It is eight bytes, the S2 id (`get_id()`),
and `get_token()` is S2's own token, so ids and tokens match what Google's
S2 library writes. `to_quad_key(type)` and `from_quad_key(face, key)`
convert a cell to and from the `QuadKey` on its face; only the grid carries
over, and a type allows fewer levels than S2 (23 for Bing, 15 for Morton).

The projection and the Hilbert curve are implemented here; quad_keys does
not depend on Google's library. If `libs2-dev` is installed, `configure`
finds it and the tests also compare every id, parent, child and center with
it (`--without-s2` skips that).

# Developer Notes

## Build Dependencies

If you wish to clone all dependencies at once at the time of clone run:

```sh
> git clone git@github.com:mehoggan/quad_keys.git
```

## OSX System Setup

```sh
> brew install autoconf automake libtool autoconf-archive googletest gradle \
    python3 swig gradle
```

## Fedora DNF System Setup

```sh
> sudo dfn install -y ...
```

## Debian Apt System Setup

```sh
> sudo apt install -y git-all autoconf automake libtool autoconf-archive \
    libgtest-dev gradle python3
```

## Build file generation and compiling library and executable Unix Systems

```sh
> autoreconf -vis
> rm -rf ./build && mkdir -p ./build
> cd build/ && ../configure
> cd ../
> make -C build
```

## Running Tests

```sh
> make check

// If a test fails you can find that specific test in the build logs and then
// run:
> ./test/gtest_libquad_keys --gtest_filter=<name of test>
// example of gtest_filter is:
//   "BINGSYSTEM.is_root_key"
// If you cannot find the logs then you can simply just run:
> ./test/gtest_libquad_keys
```

## To build and run the java tests

```sh
> pushd ./bindings/java/quad_keys
> gradle build
> popd
```

## To build and run the python tests

```sh
> pushd ./bindings/python
> python setup.py build_ext --inplace
> cp _quad_keys*.so ./quad_keys/
> DYLD_LIBRARY_PATH=${PWD}/../../build/lib/.libs/ pytest
> popd
```

## To rebuild the swig bindings for Python3 and Java (for now)

```sh
# From the root of this project.
> find ./bindings/ -name "*.cpp" -exec rm {} \;
```
We do this because I could not get automake's `CLEANFILES` work correctly.
