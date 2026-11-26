#ifndef SENSOR_BUFFER_H
#define SENSOR_BUFFER_H

#include <stdint.h>

#define SENSOR_BUFFER_SIZE 5

//单条温湿度样本
typedef struct{
	float temperature;
	float humidity;
	uint32_t timestamp;
}sensor_sample_t;

//void sensor_buffer_debug_print(void);

void sensor_buffer_init(void);

void sensor_buffer_push(float temperature,float humdity,uint32_t timestamp);

uint8_t sensor_buffer_average(float *avg_temperature,float *avg_humidity);

uint8_t sensor_buffer_get(uint8_t index,sensor_sample_t *out_sample);

uint8_t sensor_buffer_count(void);

#endif