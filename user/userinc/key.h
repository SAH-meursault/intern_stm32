#ifndef KEY_H_
#define KEY_H_

#include "main.h"
#include <stdint.h>

/*
 * 独立按键模块使用说明：
 * 1. 硬件电平：低电平表示按下，高电平表示弹起。
 * 2. key_init() 需要在系统初始化阶段调用一次。
 * 3. key_scan_tick() 需要固定周期调用（建议 1ms），用于消抖和事件生成。
 * 4. 状态类接口用于判断“当前是否按下”：key_get_state()、key_is_pressed()、key_get_state_mask()。
 * 5. 事件类接口用于判断“是否刚发生一次动作”：key_get_press_event()、key_get_release_event() 及对应 mask 接口。
 * 6. key_read() 是未消抖的原始读取，优先用于调试，不建议直接用于业务按键判断。
 */

/* 按键数量与消抖阈值；若 key_scan_tick() 每 1ms 调用一次，则 20U 约等于 20ms。 */
#define KEY_BUTTON_COUNT      4U
#define KEY_DEBOUNCE_TICKS   20U

/* 按键位图掩码，bit0~bit3 分别对应 BUTTON0~BUTTON3。 */
#define KEY_BUTTON0_MASK      (1U << KEY_BUTTON0)
#define KEY_BUTTON1_MASK      (1U << KEY_BUTTON1)
#define KEY_BUTTON2_MASK      (1U << KEY_BUTTON2)
#define KEY_BUTTON3_MASK      (1U << KEY_BUTTON3)

/* 按键编号，用作各查询函数的输入参数。 */
typedef enum {
	KEY_BUTTON0 = 0,
	KEY_BUTTON1,
	KEY_BUTTON2,
	KEY_BUTTON3
} key_id_t;

/* 消抖后的逻辑状态；KEY_PRESSED 表示按键已按下。 */
typedef enum {
	KEY_RELEASED = 0U,
	KEY_PRESSED = 1U
} key_state_t;

/** @note 在 MX_GPIO_Init() 后调用一次即可。 */
void key_init(void);

/** @note 直接读取 GPIO，适合调试电平；业务逻辑优先使用 key_get_state() 或 key_is_pressed()。 */
key_state_t key_read(key_id_t key);

/** @note 建议每 1ms 调用一次；不调用该函数时，状态类和事件类接口都不会刷新。 */
void key_scan_tick(void);

/** @note 适合需要明确区分“按下/弹起”枚举状态，或后续用 switch 处理状态的场景。 */
key_state_t key_get_state(key_id_t key);

/** @note 这是 key_get_state(key) == KEY_PRESSED 的快捷接口；只关心“是否按下”时优先使用。 */
uint8_t key_is_pressed(key_id_t key);

/** @note 适合一次判断多个按键、组合键，或减少多次单键查询的场景。 */
uint8_t key_get_state_mask(void);

/** @note 事件接口为“读一次清一次”，适合按下一次触发一次动作的场景。 */
uint8_t key_get_press_event(key_id_t key);

/** @note 事件接口为“读一次清一次”，适合释放时确认、松手后触发等场景。 */
uint8_t key_get_release_event(key_id_t key);

/** @note 适合一次处理多个按下事件；返回后内部按下事件缓存会被清零。 */
uint8_t key_get_press_event_mask(void);

/** @note 适合一次处理多个释放事件；返回后内部释放事件缓存会被清零。 */
uint8_t key_get_release_event_mask(void);

#endif /* KEY_H_ */
