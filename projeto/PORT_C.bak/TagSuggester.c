/* j2c v4: TagSuggester */
#include "j2c_all.h"

void TagSuggester___init(TagSuggester *self) {
    if (!self) return;
}

TagSuggester *TagSuggester_new(void) {
    TagSuggester *self = (TagSuggester *)J2C_OBJECT_CALLOC(1, sizeof(TagSuggester));
    if (!self) return NULL;
    self->__cls = TagSuggester_CLSID;
    TagSuggester___init(self);
    return self;
}

/* completo: 0 TODO */
const char * TagSuggester_suggest(const char * typed, const char * * known) {
    if (((typed == NULL) || (known == NULL))) {
        return NULL;
    }
    const char * t = Str_toLower(typed);
    const char * best = NULL;
    int32_t bestD = Integer_MAX_VALUE;
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(known); j2c_iNone++) {
        const char * k = known[j2c_iNone];
        {
        if ((k == NULL)) {
            continue;
        }
        int32_t d = TagSuggester_dist(t, Str_toLower(k));
        if ((d < bestD)) {
            {
            (bestD = d);
            (best = k);
            }
        }
        }
    }
    int32_t limit = J2C_maxI(2, (Str_len(t) / 3));
    return (((best != NULL) && (bestD <= limit)) ? best : NULL);
}

/* completo: 0 TODO */
int32_t TagSuggester_dist(const char * a, const char * b) {
    int32_t * p = J2C_NEWARR(int32_t, (Str_len(b) + 1));
    int32_t * c = J2C_NEWARR(int32_t, (Str_len(b) + 1));
    for (int32_t j = 0; (j <= Str_len(b)); (j++)) {
        (p[j] = j);
    }
    for (int32_t i = 1; (i <= Str_len(a)); (i++)) {
        {
        (c[0] = i);
        for (int32_t j = 1; (j <= Str_len(b)); (j++)) {
            {
            int32_t cost = ((Str_charAt(a, (i - 1)) == Str_charAt(b, (j - 1))) ? 0 : 1);
            (c[j] = J2C_minI(J2C_minI((c[(j - 1)] + 1), (p[j] + 1)), (p[(j - 1)] + cost)));
            }
        }
        int32_t * tmp = p;
        (p = c);
        (c = tmp);
        }
    }
    return p[Str_len(b)];
}

