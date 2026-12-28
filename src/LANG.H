/* runtime language system */
#ifndef LANG_H
#define LANG_H

#include "textids.h"

#define LANG_ES 0
#define LANG_EN 1

/* loads ES.TXT or EN.TXT. Returns 1 if ok, 0 if the previous language is kept.
   Exits the program if no language could ever be loaded. */
int lang_set_disk(int lang);
int lang_set(int lang, char *langBuffer);
int lang_get(void);

/* text of line "line" (see textids.h) of the current language */
char *txt(int line);

#endif
