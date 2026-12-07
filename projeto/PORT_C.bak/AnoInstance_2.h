/* j2c v4: AnoInstance (de AnoInstance.java) */
#ifndef J2C_ANOINSTANCE_2_H
#define J2C_ANOINSTANCE_2_H

typedef struct AnoInstance_2 {
    int32_t __cls;
    int32_t index;
    bool used;
    bool hasPriority;
    int32_t priority;
    J2CList * links;
    J2CList * mpts;
} AnoInstance_2;


void AnoInstance_2___init(AnoInstance_2 *self, int32_t index);
AnoInstance_2 *AnoInstance_2_new(int32_t index);
MptInstance * AnoInstance_2_getOrCreateMpt(AnoInstance_2 *self, int32_t mptIndex);
void AnoInstance_2_setPriority(AnoInstance_2 *self, int32_t prio);
void AnoInstance_2_addLink(AnoInstance_2 *self, int32_t bx, int32_t by, int32_t flag4, int32_t ano12);
int32_t AnoInstance_2_getMptCountUsed(AnoInstance_2 *self);
#endif
