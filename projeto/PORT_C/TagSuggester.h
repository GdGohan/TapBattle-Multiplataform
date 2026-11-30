/* j2c v4: TagSuggester (de TagSuggester.java) */
#ifndef J2C_TAGSUGGESTER_H
#define J2C_TAGSUGGESTER_H

typedef struct TagSuggester {
    int32_t __cls;
} TagSuggester;


void TagSuggester___init(TagSuggester *self);
TagSuggester *TagSuggester_new(void);
const char * TagSuggester_suggest(const char * typed, const char * * known);
int32_t TagSuggester_dist(const char * a, const char * b);
#endif
