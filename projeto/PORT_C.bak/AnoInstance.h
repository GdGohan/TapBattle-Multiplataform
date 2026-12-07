/* j2c v4: AnoInstance (de AnoInstance.java) */
#ifndef J2C_ANOINSTANCE_H
#define J2C_ANOINSTANCE_H

typedef struct AnoInstance {
    int32_t __cls;
    int32_t index;
    bool used;
    bool hasPriority;
    int32_t priority;
    J2CList * links;
    J2CList * mpts;
} AnoInstance;


void AnoInstance___init(AnoInstance *self, int32_t index);
AnoInstance *AnoInstance_new(int32_t index);
MptInstance * AnoInstance_getOrCreateMpt(AnoInstance *self, int32_t mptIndex);
void AnoInstance_setPriority(AnoInstance *self, int32_t prio);
void AnoInstance_addLink(AnoInstance *self, int32_t bx, int32_t by, int32_t spawnPos, int32_t xy, int32_t mpt, int32_t ano12);
int32_t AnoInstance_getMptCountUsed(AnoInstance *self);
#endif
