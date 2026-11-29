#include "swTimer.h"
#include <stdlib.h>


struct SwTimer_s {
	SwTimerCallback_t callback;
	SwTimer_t next;
	uint32_t startTickMs;
	uint32_t periodMs;
	SwTimerType_t type;
	bool running;
};


static SwTimerTickGetter_t tickGetter = NULL;
static SwTimer_t timerListHead = NULL;


void SwTimer_init(SwTimerTickGetter_t getter) {
	SwTimer_t timer = timerListHead;

	/* Free timers of a previous initialize so they do not leak. */
	while(timer != NULL) {
		SwTimer_t next = timer->next;
		free(timer);
		timer = next;
	}

	timerListHead = NULL;
	tickGetter = getter;
}


SwTimer_t SwTimer_create(SwTimerType_t type, uint32_t periodMs, SwTimerCallback_t callback) {
	SwTimer_t *link = &timerListHead;
	SwTimer_t timer;

	/* A timer without a callback would do nothing, so reject it. */
	if(callback == NULL)
		return NULL;

	timer = calloc(1, sizeof(*timer));
	if(timer == NULL)
		return NULL;

	timer->type = type;
	timer->periodMs = (periodMs < SWTIMER_MIN_PERIOD_MS) ? SWTIMER_MIN_PERIOD_MS : periodMs;
	timer->callback = callback;
	timer->next = NULL;

	/* Append at the tail so timers run in creation order. */
	while(*link != NULL)
		link = &(*link)->next;
	*link = timer;

	return timer;
}


void SwTimer_start(SwTimer_t timer) {
	if(timer == NULL || tickGetter == NULL)
		return;

	if(!timer->running) {
		timer->startTickMs = tickGetter();
		timer->running = true;
	}
}


void SwTimer_stop(SwTimer_t timer) {
	if(timer == NULL)
		return;

	timer->running = false;
}


void SwTimer_process(void) {
	SwTimer_t timer;

	if(tickGetter == NULL)
		return;

	for(timer = timerListHead; timer != NULL; timer = timer->next) {
		if(!timer->running)
			continue;

		if((tickGetter() - timer->startTickMs) < timer->periodMs)
			continue;

		if(timer->type == SWTIMER_PERIODIC)
			timer->startTickMs += timer->periodMs;
		else
			timer->running = false;

		timer->callback();
	}
}
