#pragma once
#include <cstdint>
typedef enum{PCNT_UNIT_0,PCNT_UNIT_1,PCNT_UNIT_2,PCNT_UNIT_3}pcnt_unit_t; typedef enum{PCNT_CHANNEL_0}pcnt_channel_t;
typedef enum{PCNT_COUNT_DIS,PCNT_COUNT_INC,PCNT_COUNT_DEC}pcnt_count_mode_t; typedef enum{PCNT_MODE_KEEP,PCNT_MODE_REVERSE}pcnt_ctrl_mode_t;
typedef struct{int pulse_gpio_num,ctrl_gpio_num;pcnt_ctrl_mode_t lctrl_mode,hctrl_mode;pcnt_count_mode_t pos_mode,neg_mode;int16_t counter_h_lim,counter_l_lim;pcnt_unit_t unit;pcnt_channel_t channel;}pcnt_config_t;
int pcnt_unit_config(const pcnt_config_t*); int pcnt_set_filter_value(pcnt_unit_t,uint16_t); int pcnt_filter_enable(pcnt_unit_t); int pcnt_counter_clear(pcnt_unit_t); int pcnt_counter_resume(pcnt_unit_t); int pcnt_get_counter_value(pcnt_unit_t,int16_t*);
