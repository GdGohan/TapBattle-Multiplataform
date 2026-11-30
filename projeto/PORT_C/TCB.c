/* j2c v4: TCB */
#include "j2c_all.h"

void TCB___init(TCB *self) {
    if (!self) return;
}

TCB *TCB_new(void) {
    TCB *self = (TCB *)J2C_OBJECT_CALLOC(1, sizeof(TCB));
    if (!self) return NULL;
    self->__cls = TCB_CLSID;
    self->_work = J2C_NEWARR(int32_t, 26);
    self->act = false;
    self->lp = 0;
    self->md = 0;
    self->mother = NULL;
    self->next = NULL;
    self->obj = NULL;
    self->prio = 0;
    self->skip = 0;
    TCB___init(self);
    return self;
}

/* parcial: 3 TODO */
const char * TCB_toString(TCB *self) {
    return J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("TCB{", "_work="), Str_valueOfI((int32_t)(J2C_TODO("Arrays.toString")))), ", act="), Str_valueOfB((bool)(self->act))), ", iHitCount="), Str_valueOfI((int32_t)(self->iHitCount))), ", iHitFlag="), Str_valueOfI((int32_t)(self->iHitFlag))), ", iHitStop="), Str_valueOfI((int32_t)(self->iHitStop))), ", lp="), Str_valueOfI((int32_t)(self->lp))), ", md="), Str_valueOfI((int32_t)(self->md))), ", mother="), ((self->mother != NULL) ? J2C_concat("TCB@", Str_valueOfI((int32_t)(J2C_TODO("Java boxed static API", "Integer.toHexString")))) : "null")), ", next="), ((self->next != NULL) ? J2C_concat("TCB@", Str_valueOfI((int32_t)(J2C_TODO("Java boxed static API", "Integer.toHexString")))) : "null")), ", obj="), ((self->obj != NULL) ? j2c_virt_toString_0((void *)(self->obj)) : "null")), ", prio="), Str_valueOfI((int32_t)(self->prio))), ", ptr="), ((self->ptr != NULL) ? J2C_concat("TCB@", Str_valueOfI((int32_t)(J2C_TODO("Java boxed static API", "Integer.toHexString")))) : "null")), ", skip="), Str_valueOfI((int32_t)(self->skip))), ", wFlag="), Str_valueOfI((int32_t)(self->wFlag))), Str_valueOfC((int)('}')));
}

