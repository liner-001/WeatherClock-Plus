#include "sensor_buffer.h"

#include <stdio.h>

static sensor_sample_t s_buffer[SENSOR_BUFFER_SIZE];

static uint8_t s_write_index = 0;

static uint8_t s_count = 0;

void sensor_buffer_init(void)
{
	s_write_index = 0;
	s_count = 0;
}

void sensor_buffer_push(float temperature,float humidity,uint32_t timestamp){
	s_buffer[s_write_index].temperature = temperature;
	s_buffer[s_write_index].humidity = humidity;
	s_buffer[s_write_index].timestamp = timestamp;
	
	s_write_index = (s_write_index + 1)%SENSOR_BUFFER_SIZE;
	
	if(s_count < SENSOR_BUFFER_SIZE){
		s_count++;
	}
}

uint8_t sensor_buffer_get(uint8_t index,sensor_sample_t *out_sample)
{
	uint8_t oldest;
	
	if( out_sample == 0){
		return 0;
	}
	
	if(index >= s_count){
		return 0;
	}
	
	if(s_count < SENSOR_BUFFER_SIZE){
		oldest = 0;
	}else{
		oldest = s_write_index;
	}
	
	*out_sample = s_buffer[(oldest + index) % SENSOR_BUFFER_SIZE];
	return 1;
}

uint8_t sensor_buffer_count(void)
{
	return s_count;
}		

//void sensor_buffer_debug_print(void)
//{
//    uint8_t i;
//    sensor_sample_t s;
//    
//    // 打印当前的 count 和 写入位置
//    printf("\r\n[BUF] Count: %d, Write_Idx: %d\r\n", s_count, s_write_index);
//    
//    // 按 最旧 -> 最新 的顺序把数据打印出来
//    for (i = 0; i < s_count; i++) {
//        if (sensor_buffer_get(i, &s)) {
//            printf("  [%d] Temp: %.1f, Humi: %.1f\r\n", i, s.temperature, s.humidity);
//        }
//    }
//}

uint8_t sensor_buffer_average(float *avg_temperature,float *avg_humidity){
	uint8_t i;
	sensor_sample_t sample;
	float temperature_sum = 0.0f;
	float humidity_sum = 0.0f;
	
	if(avg_humidity == 0 || avg_temperature == 0)
	{
		return 0;
	}
	
	if(s_count == 0)
	{
		return 0;
	}
	
	for(i = 0;i < s_count;i++)
	{
		if(!sensor_buffer_get(i,&sample))
		{
			return 0;
		}
		
		temperature_sum+= sample.temperature;
		humidity_sum+= sample.humidity;
	}
		// 计算平均值
    *avg_temperature = temperature_sum / s_count;
    *avg_humidity = humidity_sum / s_count;

    return 1;
}