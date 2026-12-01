/* j2c v4: StoryRepository */
#include "j2c_all.h"

J2CMap * StoryRepository_data;
void StoryRepository___init(StoryRepository *self) {
    if (!self) return;
}

StoryRepository *StoryRepository_new(void) {
    StoryRepository *self = (StoryRepository *)J2C_OBJECT_CALLOC(1, sizeof(StoryRepository));
    if (!self) return NULL;
    self->__cls = StoryRepository_CLSID;
    StoryRepository___init(self);
    return self;
}

/* completo: 0 TODO */
void StoryRepository_loadMenu(void) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * br = BufferedReader_new(InputStreamReader_new(Utility_getFileIn__0("Config/StoryMode.ini"), NULL));
            int32_t volatile diff = (-1);
            int32_t volatile charId = (-1);
            CharacterStory * volatile cs = NULL;
            Saga * volatile saga = NULL;
            Episode * volatile ep = NULL;
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                (line = Str_trim(line));
                if (((Str_len(line) == 0) || Str_startsWith(line, ";"))) {
                    continue;
                }
                if (Str_eq(line, "[Easy]")) {
                    (diff = 0);
                } else if (Str_eq(line, "[Normal]")) {
                    (diff = 1);
                } else if (Str_eq(line, "[Hard]")) {
                    (diff = 2);
                } else if (Str_eq(line, "[Generic]")) {
                    (diff = 3);
                } else if (Str_startsWith(line, "[char")) {
                    {
                    (charId = ((int32_t)(J2C_parseIntRadix((const char *)(Str_sub2(line, 5, (Str_len(line) - 1))), (int32_t)(10)))));
                    if ((!J2CMap_has(StoryRepository_data, ((const void *)&(int32_t){(int32_t)(charId)})))) {
                        J2CMap_putK(StoryRepository_data, ((const void *)(J2C_box(charId))), (void *)((void *)(J2CMap_new())), J2C_K_INT);
                    }
                    (cs = CharacterStory_new());
                    J2CMap_putK(((J2CMap *)(J2CMap_get(StoryRepository_data, ((const void *)&(int32_t){(int32_t)(charId)})))), ((const void *)(J2C_box(diff))), (void *)((void *)(cs)), J2C_K_INT);
                    (saga = NULL);
                    (ep = NULL);
                    }
                } else if ((Str_eq(line, "[menu_sagas]") && (cs != NULL))) {
                    {
                    (cs->menu = MenuBase_new());
                    }
                } else if (Str_startsWith(line, "[saga")) {
                    {
                    (saga = Saga_new());
                    (saga->id = J2C_strkeep(Str_trim(Str_sub2(line, 6, (Str_len(line) - 1)))));
                    J2CList_add(cs->sagas, (void *)(saga));
                    (ep = NULL);
                    }
                } else if (Str_startsWith(line, "[episode")) {
                    {
                    (ep = Episode_new());
                    (ep->id = J2C_strkeep(Str_trim(Str_sub2(line, 8, (Str_len(line) - 1)))));
                    J2CList_add(saga->episodes, (void *)(ep));
                    }
                } else if (Str_matches(line, "\\[\\d+\\]")) {
                    {
                    (saga = NULL);
                    (ep = NULL);
                    }
                } else if ((Str_indexOfC(line, '=') != (-1))) {
                    {
                    const char * * p = Str_splitMax(line, "=", 2);
                    const char * k = p[0];
                    const char * v = p[1];
                    if ((ep != NULL)) {
                        {
                        if (Str_eq(k, "name")) {
                            (ep->name = J2C_strkeep(v));
                        } else if (Str_eq(k, "image")) {
                            (ep->image = J2C_strkeep(v));
                        } else if (Str_eq(k, "story_start")) {
                            (ep->storyStart = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                        } else if (Str_eq(k, "story_end")) {
                            (ep->storyEnd = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                        } else if (Str_eq(k, "fights")) {
                            (ep->iStageMax = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                        } else if (Str_eq(k, "boss")) {
                            (ep->boss = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                        } else if (Str_eq(k, "dialogs")) {
                            (ep->dialogs = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                        }
                        }
                    } else if ((saga != NULL)) {
                        {
                        if (Str_eq(k, "name")) {
                            (saga->name = J2C_strkeep(v));
                        } else if (Str_eq(k, "image")) {
                            (saga->image = J2C_strkeep(v));
                        } else if (Str_eq(k, "bg")) {
                            (saga->bg = J2C_strkeep(v));
                        } else if (Str_eq(k, "nframe")) {
                            (saga->frame = J2C_strkeep(v));
                        } else if (Str_eq(k, "mouthpack")) {
                            (saga->mouthpack = J2C_strkeep(v));
                        } else if (Str_eq(k, "text")) {
                            (saga->text = J2C_strkeep(v));
                        } else if (Str_eq(k, "fights")) {
                            (saga->iStageMax = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                        } else if (Str_eq(k, "boss")) {
                            (saga->boss = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                        } else if (Str_eq(k, "dialogs")) {
                            (saga->dialogs = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                        }
                        }
                    } else if (((cs != NULL) && (cs->menu != NULL))) {
                        {
                        if (Str_eq(k, "bg")) {
                            (cs->menu->bg = J2C_strkeep(v));
                        } else if (Str_eq(k, "nframe")) {
                            (cs->menu->frame = J2C_strkeep(v));
                        } else if (Str_eq(k, "mouthpack")) {
                            (cs->menu->mouthpack = J2C_strkeep(v));
                        } else if (Str_eq(k, "text")) {
                            (cs->menu->text = J2C_strkeep(v));
                        }
                        }
                    }
                    }
                }
                }
            }
            BufferedReader_close(br);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

void StoryRepository__clinit(void) {
    StoryRepository_data = J2CMap_new();
}

