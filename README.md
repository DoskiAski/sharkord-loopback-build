# ApplicationLoopback fork (with exclude mode)

Forked from [WerdoxDev/application-loopback](https://github.com/WerdoxDev/application-loopback) — added second CLI argument `include` (default) or `exclude` to support `PROCESS_LOOPBACK_MODE_EXCLUDE_TARGET_PROCESS_TREE`.

Usage:
```
ApplicationLoopback.exe <pid>             # capture only this process tree (default include)
ApplicationLoopback.exe <pid> include     # same as above
ApplicationLoopback.exe <pid> exclude     # capture everything EXCEPT this process tree
```

Audio is piped to stdout as raw PCM (48kHz stereo 16-bit little-endian, by default).

## Building

GitHub Actions does this automatically on push. The artifact `ApplicationLoopback-x64` contains the built `.exe`.
