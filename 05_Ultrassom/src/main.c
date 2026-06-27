#include <zephyr/kernel.h>
#include <zephyr/device.h>

#include "ultrassom.h"

int main()
{
    if(config_sensor())
        return -1;

    while (1) 
    {
        printk("Distancia do objeto: %u cm\n", sensor_read_distance() / (58 * 6));

        k_msleep(1000); 
    }

    return 0;
}

