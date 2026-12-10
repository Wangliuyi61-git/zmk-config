# Expose ZMK's public headers (zmk/hid.h, zmk/keymap.h, ...) to every module
# compiled in this build. Third-party modules such as zmk-feature-appcompanion
# include <zmk/...> but do not add ${APPLICATION_SOURCE_DIR}/include to their
# own CMakeLists, which fails with:
#   fatal error: zmk/hid.h: No such file or directory
zephyr_library()
zephyr_include_directories(${APPLICATION_SOURCE_DIR}/include)

# Vendor BLE GATT service that exposes the active layer to LayerPeek.
# Compiled unconditionally; the source itself is empty unless CONFIG_ZMK_BLE.
zephyr_library_sources(src/layer_gatt.c)
