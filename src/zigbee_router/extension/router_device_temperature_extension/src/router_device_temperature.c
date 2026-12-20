/*
 * router_device_temperature.c
 *
 * Periodically samples the EFR32 EMU internal die temperature sensor and
 * updates the ZCL Device Temperature Configuration (0x0002) server cluster's
 * CurrentTemperature (0x0000) attribute.
 */

#include "router_device_temperature.h"
#include "router_device_temperature_config.h"

#include <limits.h>
#include <stdbool.h>
#include <stdint.h>

#include "app/framework/include/af.h"
#include "em_device.h"

#define INITIAL_POLL_DELAY_MS  1000u

static sl_zigbee_af_event_t temperature_poll_event;
static bool has_written_temp = false;
static int16_t last_written_temp = 0;

static bool read_emu_temperature(int16_t *out_temp)
{
#if defined(_EMU_TEMP_TEMPLSB_MASK)
#if defined(EMU_STATUS_FIRSTTEMPDONE)
  if ((EMU->STATUS & EMU_STATUS_FIRSTTEMPDONE) == 0u) {
    return false;
  }
#endif

  // EMU->TEMP holds temperature in 0.25 K steps (TEMP[10:2] integer K, TEMPLSB[1:0] fractional 0.25 K).
  // 0 C = 273.15 K -> centi-degrees C = raw_qkelvin * 25 - 27315.
  uint32_t raw_qkelvin =
    (EMU->TEMP & (_EMU_TEMP_TEMP_MASK | _EMU_TEMP_TEMPLSB_MASK))
    >> _EMU_TEMP_TEMPLSB_SHIFT;
  int32_t centi_c = (int32_t)raw_qkelvin * 25 - 27315;

  int32_t scaled;
#if (ROUTER_DEVICE_TEMP_SCALE == 100)
  scaled = centi_c;
#elif (ROUTER_DEVICE_TEMP_SCALE == 1)
  scaled = (centi_c >= 0) ? ((centi_c + 50) / 100) : ((centi_c - 50) / 100);
#else
  scaled = (centi_c * ROUTER_DEVICE_TEMP_SCALE) / 100;
#endif

  if (scaled < INT16_MIN) {
    scaled = INT16_MIN;
  } else if (scaled > INT16_MAX) {
    scaled = INT16_MAX;
  }

  *out_temp = (int16_t)scaled;
  return true;
#else
  (void)out_temp;
  return false;
#endif
}

static void temperature_poll_event_handler(sl_zigbee_af_event_t *event)
{
  (void)event;

  int16_t temp = 0;
  if (read_emu_temperature(&temp)) {
    if (!has_written_temp || temp != last_written_temp) {
      sl_zigbee_af_status_t status = sl_zigbee_af_write_server_attribute(
        ROUTER_DEVICE_TEMP_ENDPOINT,
        ZCL_DEVICE_TEMP_CLUSTER_ID,
        ZCL_CURRENT_TEMPERATURE_ATTRIBUTE_ID,
        (uint8_t *)&temp,
        ZCL_INT16S_ATTRIBUTE_TYPE);
      if (status == SL_ZIGBEE_ZCL_STATUS_SUCCESS) {
        has_written_temp = true;
        last_written_temp = temp;
      }
    }
  }

  sl_zigbee_af_event_set_delay_ms(&temperature_poll_event,
                                  ROUTER_DEVICE_TEMP_POLL_INTERVAL_MS);
}

void router_device_temperature_init(uint8_t init_level)
{
  (void)init_level;

  sl_zigbee_af_event_init(&temperature_poll_event,
                          temperature_poll_event_handler);
  sl_zigbee_af_event_set_delay_ms(&temperature_poll_event,
                                  INITIAL_POLL_DELAY_MS);
}
