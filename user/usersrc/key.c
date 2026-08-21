#include "key.h"

/* 单个按键的 GPIO 映射信息。 */
typedef struct {
	GPIO_TypeDef *port;
	uint16_t pin;
} key_gpio_t;

/* 按键编号到硬件引脚的对应关系。 */
static const key_gpio_t key_gpio_table[KEY_BUTTON_COUNT] = 
{
	{Button_0_GPIO_Port, Button_0_Pin},
	{Button_1_GPIO_Port, Button_1_Pin},
	{Button_2_GPIO_Port, Button_2_Pin},
	{Button_3_GPIO_Port, Button_3_Pin}
};

/*
 * key_stable_state: 消抖后的稳定状态。
 * key_sample_state: 最近一次采样值。
 * key_debounce_count: 当前采样值持续稳定的计数。
 */
static volatile key_state_t key_stable_state[KEY_BUTTON_COUNT];
static key_state_t key_sample_state[KEY_BUTTON_COUNT];
static uint8_t key_debounce_count[KEY_BUTTON_COUNT];
/* 边沿事件位图，按位表示各按键是否发生过对应事件。 */
static volatile uint8_t key_press_event_mask;
static volatile uint8_t key_release_event_mask;

static uint8_t key_is_valid(key_id_t key)
{
	return ((uint32_t)key < KEY_BUTTON_COUNT) ? 1U : 0U;
}

static uint8_t key_make_mask(key_id_t key)
{
	return (uint8_t)(1U << (uint32_t)key);
}

static key_state_t key_read_raw_by_index(uint32_t index)
{
	return (HAL_GPIO_ReadPin(key_gpio_table[index].port, key_gpio_table[index].pin) == GPIO_PIN_RESET)
		? KEY_PRESSED
		: KEY_RELEASED;
}

/**
 * @brief 进入事件位图临界区（关中断）。
 * @param 无。
 * @return 无。
 */
static uint32_t key_lock_events(void)
{
    /* 事件读取-清除需要原子操作，避免与扫描过程并发冲突。 */
	uint32_t primask = __get_PRIMASK();
	__disable_irq();
	return primask;
}

/**
 * @brief 退出事件位图临界区，按保存状态恢复中断。
 * @param primask 进入临界区前的 PRIMASK 值。
 * @return 无。
 */
static void key_unlock_events(uint32_t primask)
{
	if (primask == 0U) {
		__enable_irq();
	}
}

/**
 * @brief 初始化按键 GPIO 与内部状态。
 * @param 无。
 * @return 无。
 */
void key_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	uint32_t index;

	/* 按键输入使用上拉，按下时读到低电平。 */
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

	GPIO_InitStruct.Pin = Button_1_Pin;
	HAL_GPIO_Init(Button_0_GPIO_Port, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = Button_0_Pin | Button_2_Pin | Button_3_Pin;
	HAL_GPIO_Init(Button_0_GPIO_Port, &GPIO_InitStruct);

	key_press_event_mask = 0U;
	key_release_event_mask = 0U;

	/* 上电后先同步一次当前输入，避免首次扫描产生伪事件。 */
	for (index = 0U; index < KEY_BUTTON_COUNT; index++) {
		key_stable_state[index] = key_read_raw_by_index(index);
		key_sample_state[index] = key_stable_state[index];
		key_debounce_count[index] = 0U;
	}
}

/**
 * @brief 读取指定按键的原始逻辑状态（未消抖）。
 * @param key 按键编号。
 * @return KEY_PRESSED 或 KEY_RELEASED；参数无效时返回 KEY_RELEASED。
 */
key_state_t key_read(key_id_t key)
{
	if (key_is_valid(key) == 0U) {
		return KEY_RELEASED;
	}

	return key_read_raw_by_index((uint32_t)key);
}

/**
 * @brief 按键周期扫描与消抖处理函数。
 * @param 无。
 * @return 无。
 */
void key_scan_tick(void)
{
	uint32_t index;

	/* 建议固定周期调用（如 1ms），完成按键消抖与事件生成。 */
	for (index = 0U; index < KEY_BUTTON_COUNT; index++) {
		key_state_t raw_state = key_read_raw_by_index(index);

		if (raw_state != key_sample_state[index]) {
			key_sample_state[index] = raw_state;
			key_debounce_count[index] = 1U;
		} else if (key_debounce_count[index] < KEY_DEBOUNCE_TICKS) {
			key_debounce_count[index]++;
		} else {
			/* Keep count saturated after debounce has completed. */
		}

		if ((key_debounce_count[index] >= KEY_DEBOUNCE_TICKS) &&
			(key_stable_state[index] != key_sample_state[index])) {
			uint8_t key_mask = key_make_mask((key_id_t)index);

			key_stable_state[index] = key_sample_state[index];
			if (key_stable_state[index] == KEY_PRESSED) {
				key_press_event_mask |= key_mask;
			} else {
				key_release_event_mask |= key_mask;
			}
		}
	}
}

/**
 * @brief 获取指定按键的稳定状态（已消抖）。
 * @param key 按键编号。
 * @return KEY_PRESSED 或 KEY_RELEASED；参数无效时返回 KEY_RELEASED。
 */
key_state_t key_get_state(key_id_t key)
{
	if (key_is_valid(key) == 0U) {
		return KEY_RELEASED;
	}

	return key_stable_state[(uint32_t)key];
}

/**
 * @brief 判断指定按键当前是否处于按下状态。
 * @param key 按键编号。
 * @return 1 表示按下，0 表示未按下或参数无效。
 */
uint8_t key_is_pressed(key_id_t key)
{
	return (key_get_state(key) == KEY_PRESSED) ? 1U : 0U;
}

/**
 * @brief 获取所有按键稳定状态位图。
 * @param 无。
 * @return 按键状态位图，bit0~bit3 分别对应 BUTTON0~BUTTON3。
 */
uint8_t key_get_state_mask(void)
{
	uint8_t state_mask = 0U;
	uint32_t index;

	for (index = 0U; index < KEY_BUTTON_COUNT; index++) {
		if (key_stable_state[index] == KEY_PRESSED) {
			state_mask |= key_make_mask((key_id_t)index);
		}
	}

	return state_mask;
}

/**
 * @brief 获取并清除指定按键的一次按下事件。
 * @param key 按键编号。
 * @return 1 表示发生过按下事件，0 表示未发生或参数无效。
 */
uint8_t key_get_press_event(key_id_t key)
{
	uint32_t primask;
	uint8_t event_mask;
	uint8_t has_event;

	if (key_is_valid(key) == 0U) {
		return 0U;
	}

	event_mask = key_make_mask(key);
	primask = key_lock_events();	
	has_event = (key_press_event_mask & event_mask) ? 1U : 0U;
	key_press_event_mask &= (uint8_t)(~event_mask);
	key_unlock_events(primask);

	return has_event;
}

/**
 * @brief 获取并清除指定按键的一次释放事件。
 * @param key 按键编号。
 * @return 1 表示发生过释放事件，0 表示未发生或参数无效。
 */
uint8_t key_get_release_event(key_id_t key)
{
	uint32_t primask;
	uint8_t event_mask;
	uint8_t has_event;

	if (key_is_valid(key) == 0U) {
		return 0U;
	}

	event_mask = key_make_mask(key);
	primask = key_lock_events();
	has_event = (key_release_event_mask & event_mask) ? 1U : 0U;
	key_release_event_mask &= (uint8_t)(~event_mask);
	key_unlock_events(primask);

	return has_event;
}

/**
 * @brief 获取并清除全部按下事件位图。
 * @param 无。
 * @return 按下事件位图，bit0~bit3 分别对应 BUTTON0~BUTTON3。
 */
uint8_t key_get_press_event_mask(void)
{
	uint32_t primask = __get_PRIMASK();
	uint8_t event_mask;

	/* 一次性取走全部按下事件位图，并清零缓存。 */
	primask = key_lock_events();
	event_mask = key_press_event_mask;
	key_press_event_mask = 0U;
	key_unlock_events(primask);

	return event_mask;
}

/**
 * @brief 获取并清除全部释放事件位图。
 * @param 无。
 * @return 释放事件位图，bit0~bit3 分别对应 BUTTON0~BUTTON3。
 */
uint8_t key_get_release_event_mask(void)
{
	uint32_t primask;
	uint8_t event_mask;

	/* 一次性取走全部释放事件位图，并清零缓存。 */
	primask = key_lock_events();
	event_mask = key_release_event_mask;
	key_release_event_mask = 0U;
	key_unlock_events(primask);

	return event_mask;
}
