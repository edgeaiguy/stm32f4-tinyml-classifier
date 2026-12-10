#ifndef LABEL_H
#define LABEL_H

#include <stdint.h>

#define LABEL_NONE 0

/* Class names, index 0 is "none" (unlabelled). */
uint8_t     label_count(void);
const char *label_name(uint8_t idx);

/* Index of the name in word[0..len), or -1. */
int label_find(const char *word, uint32_t len);

uint8_t label_get(void);
void    label_set(uint8_t idx);

/* Configures PA0 (user button), PD14 (red) and PD15 (blue) and creates the
 * label task: a press cycles the class, the LEDs show it. */
void task_label_start(void);

#endif // LABEL_H
