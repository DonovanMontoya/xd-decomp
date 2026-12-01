#ifndef APP_FADE_HPP
#define APP_FADE_HPP

#ifdef __cplusplus
extern "C" {
#endif

void fadeSet(unsigned short mode, float time);
long fadeSetEX(unsigned short mode, float duration, float effectTime,
               void (*effect)(void), unsigned char useSnapshot);

#ifdef __cplusplus
}
#endif

#endif
