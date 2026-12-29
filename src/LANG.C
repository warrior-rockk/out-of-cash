#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lang.h"
#include "allegro.h"

static char *textTable[TEXT_COUNT];    /* start of each line */
static int currentLang = -1;

/* converts \n and \\ in place */
static void unescape(char *s)
{
    char *d = s;
    while (*s)
    {
        if (*s == '\\' && s[1] == 'n')       { *d++ = '\n'; s += 2; }
        else if (*s == '\\' && s[1] == '\\') { *d++ = '\\'; s += 2; }
        else *d++ = *s++;
    }
    *d = '\0';
}

int lang_set(int lang, char *langBuffer)
{
    TRACE("Set lang:%i\n", lang);

    char *data, *line, *next;
    int i;

    if (lang == currentLang) return 1;

    data = langBuffer;
    if (!data)
    {
        if (currentLang < 0) exit(EXIT_FAILURE);
        return 0;
        TRACE("No lang data\n");
    }

    line = data;
    for (i = 0; i < TEXT_COUNT; i++)
    {
        next = line + strcspn(line, "\r\n");
        if (*next == '\r') *next++ = '\0';
        if (*next == '\n') *next++ = '\0';
        unescape(line);
        textTable[i] = line;
        line = next;
        TRACE("line: %s\n", textTable[i]);
    }

    currentLang = lang;
    return 1;
}

int lang_get(void)
{
    return currentLang;
}

char *txt(int line)
{
    return textTable[line - 1];
}
