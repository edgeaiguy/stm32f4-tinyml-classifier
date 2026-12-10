#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "stm32f407xx.h"
#include "console.h"
#include "label.h"

#define LABEL_STACK_WORDS 160
#define POLL_MS           10
#define DEBOUNCE_POLLS    3
#define PULSE_POLLS       12
#define PAUSE_POLLS       80

static const char *const names[] = { "none", "still", "held", "shake", "tap", "other" };
#define N_LABELS (sizeof names / sizeof names[0])

/* Written by the button task and the CLI task; a byte store is atomic, and the
 * accel task only samples it. */
static volatile uint8_t current;

static StackType_t  label_stack[LABEL_STACK_WORDS];
static StaticTask_t label_tcb;

uint8_t label_count(void) { return N_LABELS; }

const char *label_name(uint8_t idx) { return idx < N_LABELS ? names[idx] : names[0]; }

int label_find(const char *word, uint32_t len) {
    for (uint32_t i = 0; i < N_LABELS; i++) {
        uint32_t j = 0;
        while (names[i][j] && j < len && names[i][j] == word[j]) j++;
        if (names[i][j] == '\0' && j == len) return (int)i;
    }
    return -1;
}

uint8_t label_get(void) { return current; }

void label_set(uint8_t idx) { current = idx < N_LABELS ? idx : LABEL_NONE; }

/* Red is steady while a class is active; blue pulses once per class index, then
 * pauses, so the class can be read without a console. */
static void show(uint8_t k, uint32_t t) {
    if (k == LABEL_NONE) {
        GPIOD_BSRR = (1U << (14 + 16)) | (1U << (15 + 16));
        return;
    }
    uint32_t phase = t % (k * 2U * PULSE_POLLS + PAUSE_POLLS);
    int blue = phase < k * 2U * PULSE_POLLS && (phase % (2U * PULSE_POLLS)) < PULSE_POLLS;
    GPIOD_BSRR = (1U << 14) | (1U << (15 + (blue ? 0 : 16)));
}

static void label_task(void *arg) {
    (void)arg;
    uint8_t shown = current;
    uint32_t t = 0;
    uint32_t stable = 0;
    int pressed = 0;

    for (;;) {
        int down = (GPIOA_IDR & 1U) != 0;
        if (down == pressed) {
            stable = 0;
        } else if (++stable >= DEBOUNCE_POLLS) {
            pressed = down;
            stable = 0;
            if (pressed) {
                label_set((uint8_t)((current + 1U) % N_LABELS));
                console_printf("label: %s\r\n", names[current]);
            }
        }
        if (current != shown) {
            shown = current;
            t = 0;
        }
        show(shown, t++);
        vTaskDelay(pdMS_TO_TICKS(POLL_MS));
    }
}

void task_label_start(void) {
    RCC_AHB1ENR |= RCC_AHB1ENR_GPIODEN | (1U << 0);
    (void)RCC_AHB1ENR;
    GPIOD_MODER = (GPIOD_MODER & ~(0xFU << 28)) | (0x5U << 28);   /* PD14, PD15 output */
    GPIOA_MODER &= ~(3U << 0);                                    /* PA0 input */
    xTaskCreateStatic(label_task, "label", LABEL_STACK_WORDS, NULL, 1, label_stack, &label_tcb);
}
