#include "sensor_interface.h"
#include "sensor_data_process.h"
#include "communication_interface.h"
#include <string.h>


static sensor_data_entry_t sensor_data_queue[MAX_SENSOR_QUEUE];
static volatile uint16_t queue_head = 0;
static volatile uint16_t queue_tail = 0;
extern uint32_t get_system_time_ms(void);

/**
 * @brief Callback function to receive sensor data from sensors.
 *
 * This function is called by the sensor interface whenever new sensor data is available(may be interrpt based i think )
 * It enqueues the received data for later processing and transmission.
 *
 * @param sensor_id   Unique identifier for the sensor.
 * @param data        Pointer to the sensor data buffer.
 * @param data_len    Length of the sensor data in bytes.
 */
void sensor_data_callback(uint8_t sensor_id, const uint8_t *data, uint8_t data_len)
{
    enqueue_sensor_data(sensor_id, data, data_len);
}

// Main loop or timer interrupt (call every >=10ms)

void sensor_hub_main_task(void)
{
/**
 * @brief Main periodic task for the sensor hub.
 *
 * This function should be called at least every 10 ms in main loop).
 * It checks if it is time to transmit data and, if so, processes and transmits queued sensor data.
 */
    static uint32_t last_tx_time = 0;
    uint32_t now = get_system_time_ms();
    if (now - last_tx_time >= TRANSMISSION_INTERVAL_MS) 
    {
        process_and_transmit();
        last_tx_time = now;
    }
}



void enqueue_sensor_data(uint8_t sensor_id, const uint8_t *data, uint8_t data_len)
 {
/**
 * @brief Enqueue sensor data into the circular buffer for later transmission.
 *
 * This function is called by the sensor data callback to store incoming sensor data.
 * If the buffer is full, the data is dropped.
 *
 * @param sensor_id   Unique identifier for the sensor.
 * @param data        Pointer to the sensor data buffer.
 * @param data_len    Length of the sensor data in bytes.
 */
    if (data_len < MIN_SENSOR_DATA_SIZE || data_len > MAX_SENSOR_DATA_SIZE)  // check for valid data size else dropped
    return;
    uint16_t next_head = (queue_head + 1) % MAX_SENSOR_QUEUE;
    if (next_head == queue_tail) 
    {
        // Queue full, drop data
        return;
    }
    sensor_data_entry_t *entry = &sensor_data_queue[queue_head];
    entry->sensor_id = sensor_id;
    entry->timestamp_ms = get_system_time_ms();
    entry->data_len = data_len;
    memcpy(entry->data, data, data_len);
    queue_head = next_head;
}

void process_and_transmit(void)
{
/**
 * @brief Process queued sensor data and transmit to MCU 2.
 *
 * This function packs as many sensor data records as possible into a single packet,
 * respecting the maximum packet size. It then transmits the packet using send_data_to_mcu2.
 * If the transmission fails, error handling can be added as needed.
 */
    static uint8_t tx_buffer[MAX_PACKET_SIZE];
    uint16_t tx_offset = 0;
    while (queue_tail != queue_head)
     {
        sensor_data_entry_t *entry = &sensor_data_queue[queue_tail];
        uint8_t record_size = 1 + 4 + 1 + entry->data_len;
        if (tx_offset + record_size > MAX_PACKET_SIZE)
         {
            break;
        }
        tx_buffer[tx_offset++] = entry->sensor_id;
        uint32_t ts = entry->timestamp_ms;
        memcpy(&tx_buffer[tx_offset], &ts, 4);
        tx_offset += 4;
        tx_buffer[tx_offset++] = entry->data_len;
        memcpy(&tx_buffer[tx_offset], entry->data, entry->data_len);
        tx_offset += entry->data_len;
        queue_tail = (queue_tail + 1) % MAX_SENSOR_QUEUE;
    }
    if (tx_offset > 0) 
    {
        CommStatus status = send_data_to_mcu2(tx_buffer, tx_offset);
        if (status != COMM_STATUS_SUCCESS) 
        {
             printf("Transmission error: %d\n", status); // error hangling
        }
    }
}
