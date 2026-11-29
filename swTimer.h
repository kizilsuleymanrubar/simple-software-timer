#ifndef SWTIMER_H_
#define SWTIMER_H_


#include <stdbool.h>
#include <stdint.h>


/* Shortest allowed period. Smaller requests are clamped to this value. */
#define SWTIMER_MIN_PERIOD_MS	5

typedef enum {
	SWTIMER_ONESHOT = 0,	/* fires once, then stops itself */
	SWTIMER_PERIODIC		/* fires every period until stopped */
} SwTimerType_t;


/* Opaque handle returned by SwTimer_create(). */
struct SwTimer_s;
typedef struct SwTimer_s* SwTimer_t;


typedef void (*SwTimerCallback_t)(void);
typedef uint32_t (*SwTimerTickGetter_t)(void);


void SwTimer_init(SwTimerTickGetter_t tickGetter);
SwTimer_t SwTimer_create(SwTimerType_t type, uint32_t periodMs, SwTimerCallback_t callback);
void SwTimer_process(void);
void SwTimer_start(SwTimer_t timer);
void SwTimer_stop(SwTimer_t timer);


#endif /* SWTIMER_H_ */
