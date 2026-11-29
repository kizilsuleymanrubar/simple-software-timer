# SwTimer
 
A small software timer library in C for microcontrollers. It does not depend on any chip or HAL. It only needs a function that returns the time in ms. You give this function to `SwTimer_init()`.
 
## Features
 
- Oneshot timers (run once)
- Periodic timers (run again and again)
- Callbacks run in the main loop, not in an interrupt
- Timers run in the order you created them
- Works correctly when the tick counter overflows
## Usage
 
Add `swTimer.c` and `swTimer.h` to your project.
 
```c
#include "swTimer.h"
 
static void ledToggle(void)     { /* toggle your LED pin */ }
static void sendHeartbeat(void) { /* send a message */ }
 
int main(void)
{
	SwTimer_init(HAL_GetTick);	/* any function that returns time in ms */
 
	SwTimer_t ledTimer = SwTimer_create(SWTIMER_PERIODIC, 500, ledToggle);
	SwTimer_t heartbeatTimer = SwTimer_create(SWTIMER_ONESHOT, 2000, sendHeartbeat);
 
	SwTimer_start(ledTimer);
	SwTimer_start(heartbeatTimer);
 
	for(;;) {
		SwTimer_process();
		/* other work, do not block here */
	}
}
```
 
## API
 
| Function | Description |
|----------|-------------|
| `SwTimer_init(getter)` | Sets the tick function. Call it once at startup. |
| `SwTimer_create(type, periodMs, callback)` | Creates a stopped timer. Returns `NULL` on failure.. |
| `SwTimer_start(timer)` | Starts the timer. If it is already running, nothing happens. |
| `SwTimer_stop(timer)` | Stops the timer. |
| `SwTimer_process()` | Runs the timers that are finished. Call it in the main loop. |
 
## Notes
 
- Call all functions from the same place (for example the main loop). Do not call them from an interrupt.
- Timers use `calloc()`. Create them once at startup.
- The smallest period is 5 ms. A smaller value is changed to 5 ms.
- If `SwTimer_process()` is called late, missed periodic callbacks run one after another.
- A callback can stop its own timer or start a oneshot timer again.
 
