# Git hooks

`.githooks/pre-commit` formats staged C++ with `clang-format` (using the
repository's `.clang-format`, the same one vulkan_graphix uses) and checks
include guards:

1. Every staged `.cpp`/`.h`/`.hpp` is rewritten in place and re-staged, so
   the commit holds formatted code. A file that is only partly staged is
   not rewritten, because re-staging it would sweep in its unstaged edits:
   it is checked instead, and the failure message prints the
   `clang-format -i ... && git add ...` command to run.
2. A public header under `include/` must be guarded by its path below
   `include/`, upper-cased, with every other character as `_`, for example
   `include/quad_keys/bing_system.h` is guarded by `QUAD_KEYS_BING_SYSTEM_H`.

Needs clang-format 14 or newer. Without it the formatting step is skipped
with a warning. `.git/hooks/` is never tracked, so after cloning, wire the
hook up once:

```sh
ln -sf ../../.githooks/pre-commit .git/hooks/pre-commit
```

Skip a single commit's checks with `git commit --no-verify`.
