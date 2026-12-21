/*
 * router_ota_slot_cleanup.c
 *
 * Clears the OTA storage slot on boot whenever a complete image is present.
 *
 * Neither Gecko Bootloader nor zigbee_ota_client clears the OTA slot after
 * installing an image. Leaving a completed image in storage causes Silabs
 * ota-client.c (queryNextImageResponseParse) to overwrite the global
 * totalImageSize with the old stored image's size during the next OTA, and
 * causes header-mangled reinstalls/downgrades to boot-loop.
 */

#include "router_ota_slot_cleanup.h"

#include <stdint.h>

#include "app/framework/include/af.h"

void router_ota_slot_cleanup_init(uint8_t init_level)
{
  (void)init_level;

  if (sl_zigbee_af_ota_storage_init_cb() != SL_ZIGBEE_AF_OTA_STORAGE_SUCCESS) {
    return;
  }

  uint32_t stored_offset = 0u;
  uint32_t stored_size = 0u;
  sl_zigbee_af_ota_image_id_t stored_id;

  // Only clear when a complete image is stored; partial downloads return
  // SL_ZIGBEE_AF_OTA_STORAGE_PARTIAL_FILE_FOUND and are left untouched.
  if (sl_zigbee_af_ota_storage_check_temp_data_cb(&stored_offset,
                                                  &stored_size,
                                                  &stored_id)
      != SL_ZIGBEE_AF_OTA_STORAGE_SUCCESS) {
    return;
  }

  sl_zigbee_af_ota_storage_status_t status =
    sl_zigbee_af_ota_storage_clear_temp_data_cb();
  sl_zigbee_app_debug_println("OTA slot cleanup started (status=0x%02X)", status);
  (void)status;
}
