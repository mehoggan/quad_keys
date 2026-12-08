"""Docstring."""
from quad_keys.quad_keys import QuadKey
from quad_keys.quad_keys import GeoCoordinateBoundingBox2d


def main():
    """Docstring."""
    qk = QuadKey()
    print(qk.typeAsString())
    geo_bounds = GeoCoordinateBoundingBox2d()
    print(qk.getGeoCoordinateBounds2d(geo_bounds))


if __name__ == "__main__":
    main()
