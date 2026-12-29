//Language definitions
#ifndef LANG_H
#define LANG_H

#include "textids.h"

#define LANG_ES 0
#define LANG_EN 1

/* loads langBuffer. Returns 1 if ok, 0 if the previous language is kept.
   Exits the program if no language could ever be loaded. */
int lang_set(int lang, char *langBuffer);
//get the lang id
int lang_get(void);
// text of line "line" (see textids.h) of the current language
char *txt(int line);

#endif
