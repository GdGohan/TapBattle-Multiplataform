/* j2c v4: Sk */
#include "j2c_all.h"

void Sk___init(Sk *self, bool z, const char * str, bool z2) {
    if (!self) return;
    (self->val$isNumber = z);
    (self->val$key = J2C_strkeep(str));
    (self->val$ascending = z2);
}

Sk *Sk_new(bool z, const char * str, bool z2) {
    Sk *self = (Sk *)J2C_OBJECT_CALLOC(1, sizeof(Sk));
    if (!self) return NULL;
    self->__cls = Sk_CLSID;
    Sk___init(self, z, str, z2);
    return self;
}

/* completo: 0 TODO */
int32_t Sk_compare(Sk *self, J2CMap * hashMap, J2CMap * hashMap2) {
    if (self->val$isNumber) {
        {
        int32_t intValue = J2C_unbox_i(J2C_box((int32_t)(J2C_parseIntRadix((const char *)(j2c_virt_toString_0((void *)(((void *)(J2CMap_get(hashMap, ((const void *)(self->val$key)))))))), (int32_t)(10)))));
        int32_t intValue2 = J2C_unbox_i(J2C_box((int32_t)(J2C_parseIntRadix((const char *)(j2c_virt_toString_0((void *)(((void *)(J2CMap_get(hashMap2, ((const void *)(self->val$key)))))))), (int32_t)(10)))));
        if (self->val$ascending) {
            {
            if ((intValue < intValue2)) {
                {
                return (-1);
                }
            }
            return ((intValue < intValue2) ? 1 : 0);
            }
        }
        if ((intValue <= intValue2)) {
            {
            return ((intValue > intValue2) ? 1 : 0);
            }
        }
        return (-1);
        }
    }
    if (self->val$ascending) {
        {
        return Str_compareTo(j2c_virt_toString_0((void *)(((void *)(J2CMap_get(hashMap, ((const void *)(self->val$key))))))), j2c_virt_toString_0((void *)(((void *)(J2CMap_get(hashMap2, ((const void *)(self->val$key))))))));
        }
    }
    return Str_compareTo(j2c_virt_toString_0((void *)(((void *)(J2CMap_get(hashMap2, ((const void *)(self->val$key))))))), j2c_virt_toString_0((void *)(((void *)(J2CMap_get(hashMap, ((const void *)(self->val$key))))))));
}

