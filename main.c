#include "sensor_data_process.h"

int main(void) 
{
    // entry point
    while (1) 
    {
        sensor_hub_main_task();
    }
    return 0;
}
