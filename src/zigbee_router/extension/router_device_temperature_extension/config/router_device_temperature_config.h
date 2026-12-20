#ifndef ROUTER_DEVICE_TEMPERATURE_CONFIG_H
#define ROUTER_DEVICE_TEMPERATURE_CONFIG_H

// <<< Use Configuration Wizard in Context Menu >>>

// <h>Router Device Temperature Configuration

// <o ROUTER_DEVICE_TEMP_ENDPOINT> Endpoint hosting the Device Temperature cluster
// <i> Default: 1
#ifndef ROUTER_DEVICE_TEMP_ENDPOINT
#define ROUTER_DEVICE_TEMP_ENDPOINT             1
#endif

// <o ROUTER_DEVICE_TEMP_POLL_INTERVAL_MS> EMU temperature polling interval (ms)
// <i> Default: 30000
#ifndef ROUTER_DEVICE_TEMP_POLL_INTERVAL_MS
#define ROUTER_DEVICE_TEMP_POLL_INTERVAL_MS     30000
#endif

// <o ROUTER_DEVICE_TEMP_SCALE> Scale factor applied to degrees Celsius (1 = ZCL whole degrees, 100 = centidegrees for ZHA /100 divisor)
// <i> Default: 100
#ifndef ROUTER_DEVICE_TEMP_SCALE
#define ROUTER_DEVICE_TEMP_SCALE                100
#endif

// </h>

// <<< end of configuration section >>>

#endif // ROUTER_DEVICE_TEMPERATURE_CONFIG_H
