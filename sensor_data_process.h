#ifndef SENSOR_DATA_PROCESS_H
#define SENSOR_DATA_PROCESS_H

#include <stdint.h>
#include "sensor_data_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void enqueue_sensor_data(uint8_t sensor_id, const uint8_t *data, uint8_t data_len);
void process_and_transmit(void);
void sensor_data_callback(uint8_t sensor_id, const uint8_t *data, uint8_t data_len);
void sensor_hub_main_task(void);

#ifdef __cplusplus
}
#endif

#endif // SENSOR_DATA_PROCESS_H
