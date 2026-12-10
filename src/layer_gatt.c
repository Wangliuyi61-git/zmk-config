/*
 * Active-layer characteristic over a vendor BLE GATT service (used by
 * LayerPeek when the keyboard is connected over Bluetooth).
 *
 * Service : 7a9e0000-1b6f-4f2a-9d3e-4c5b6a7f8e9d
 * Char    : 7a9e0001-1b6f-4f2a-9d3e-4c5b6a7f8e9d   (READ, 1 byte)
 * Value   : highest active layer index, 0-based
 *
 * Why a vendor service instead of the HID report: Windows denies GATT access
 * to the HID service (0x1812) on a bonded keyboard, but a vendor service with
 * a 128-bit UUID is readable from a normal user process.
 *
 * The characteristic is read-only: the value is computed on every read, so a
 * client cannot ever see a stale layer number and the service needs no CCC /
 * notification bookkeeping.
 */

#include <zephyr/kernel.h>

#if IS_ENABLED(CONFIG_ZMK_BLE)

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/bluetooth/uuid.h>

#include <zmk/keymap.h>

#define LAYER_SVC_UUID \
    BT_UUID_128_ENCODE(0x7a9e0000, 0x1b6f, 0x4f2a, 0x9d3e, 0x4c5b6a7f8e9d)
#define LAYER_CHR_UUID \
    BT_UUID_128_ENCODE(0x7a9e0001, 0x1b6f, 0x4f2a, 0x9d3e, 0x4c5b6a7f8e9d)

/* Highest active layer wins, matching the layer the keymap resolves a
 * position through. Layer indices are uint8_t in every ZMK release, and the
 * loop keeps this working regardless of whether the API takes a layer index
 * or a layer id. */
static uint8_t current_layer(void) {
    for (int l = (int)ZMK_KEYMAP_LAYERS_LEN - 1; l > 0; l--) {
        if (zmk_keymap_layer_active((uint8_t)l)) {
            return (uint8_t)l;
        }
    }
    return 0;
}

static ssize_t read_layer(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf,
                          uint16_t len, uint16_t offset) {
    uint8_t value = current_layer();
    return bt_gatt_attr_read(conn, attr, buf, len, offset, &value, sizeof(value));
}

BT_GATT_SERVICE_DEFINE(layer_status_svc,
                       BT_GATT_PRIMARY_SERVICE(BT_UUID_DECLARE_128(LAYER_SVC_UUID)),
                       BT_GATT_CHARACTERISTIC(BT_UUID_DECLARE_128(LAYER_CHR_UUID),
                                              BT_GATT_CHRC_READ, BT_GATT_PERM_READ, read_layer,
                                              NULL, NULL), );

#endif /* IS_ENABLED(CONFIG_ZMK_BLE) */
