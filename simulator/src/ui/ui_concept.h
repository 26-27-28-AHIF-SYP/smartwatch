#ifndef SMARTWATCH_UI_CONCEPT_H
#define SMARTWATCH_UI_CONCEPT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Builds the UI concept from issue 75 (watch face, menu, timer, messages, settings).
 * Precondition: lv_init and the display are initialised. */
void ui_concept_init(void);

#ifdef __cplusplus
}
#endif

#endif
