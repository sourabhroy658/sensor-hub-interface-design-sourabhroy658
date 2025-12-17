#ifndef SENSOR_DATA_TYPES_H
#define SENSOR_DATA_TYPES_H

#include <stdint.h>

#define MAX_SENSORS 10
#define MAX_PACKET_SIZE 200
#define MAX_SENSOR_DATA_SIZE 6
#define MIN_SENSOR_DATA_SIZE 2
#define MAX_SENSOR_QUEUE 64
#define TRANSMISSION_INTERVAL_MS 10

// Sensor data structure
typedef struct {
    uint8_t sensor_id;
    uint32_t timestamp_ms;
    uint8_t data[MAX_SENSOR_DATA_SIZE];
    uint8_t data_len;
} sensor_data_entry_t;

#endif // SENSOR_DATA_TYPES_H
