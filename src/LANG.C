#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lang.h"

static const char *langFile[] = { "ES.TXT", "EN.TXT" };
static char *langData = NULL;          /* the whole text file */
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

/* loads the file and checks it has TEXT_COUNT lines */
static char *read_file(const char *path)
{
    FILE *f = fopen(path, "rb");
    char *data = NULL, *p;
    long size;
    int lines = 0;

    if (f)
    {
        fseek(f, 0, SEEK_END);
        size = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (size > 0) data = malloc(size + 1);
        if (data && fread(data, 1, size, f) == (size_t)size)
        {
            data[size] = '\0';
            for (p = data; (p = strchr(p, '\n')) != NULL; p++)
                lines++;
            if (data[size - 1] != '\n') lines++;
        }
        fclose(f);
    }

    if (lines != TEXT_COUNT)
    {
        fprintf(stderr, "%s: cannot load (%d lines, %d expected)\n", path, lines, TEXT_COUNT);
        free(data);
        return NULL;
    }
    return data;
}

int lang_set_disk(int lang)
{
    char *data, *line, *next;
    int i;

    if (lang == currentLang) return 1;

    data = read_file(langFile[lang]);
    if (!data)
    {
        if (currentLang < 0) exit(EXIT_FAILURE);
        return 0;
    }

    free(langData);
    langData = data;

    line = data;
    for (i = 0; i < TEXT_COUNT; i++)
    {
        next = line + strcspn(line, "\r\n");
        if (*next == '\r') *next++ = '\0';
        if (*next == '\n') *next++ = '\0';
        unescape(line);
        textTable[i] = line;
        line = next;
    }

    currentLang = lang;
    return 1;
}

int lang_set(int lang, char *langBuffer)
{
    char *data, *line, *next;
    int i;

    if (lang == currentLang) return 1;

    data = langBuffer;
    if (!data)
    {
        if (currentLang < 0) exit(EXIT_FAILURE);
        return 0;
    }

    //if (langData)
    free(langData);
    langData = data;

    line = data;
    for (i = 0; i < TEXT_COUNT; i++)
    {
        next = line + strcspn(line, "\r\n");
        if (*next == '\r') *next++ = '\0';
        if (*next == '\n') *next++ = '\0';
        unescape(line);
        textTable[i] = line;
        line = next;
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
