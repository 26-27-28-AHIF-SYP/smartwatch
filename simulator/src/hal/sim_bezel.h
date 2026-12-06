#ifndef SIM_BEZEL_H
#define SIM_BEZEL_H

#ifdef __cplusplus
extern "C" {
#endif

/* SIMULATOR ONLY. Never part of the firmware (src/hal is excluded in platformio.ini).
 *
 * Draws a tinted mask over everything outside the round 240 x 240 display and a thin ring on the
 * exact display edge. On the real watch the corners of the square simulator window do not exist,
 * so anything visible inside the tinted area is misplaced and would be cut off on the device.
 *
 * Call once after the UI has been created. Set the environment variable SIM_BEZEL=0 to hide it. */
void sim_bezel_init(void);

#ifdef __cplusplus
}
#endif

#endif
