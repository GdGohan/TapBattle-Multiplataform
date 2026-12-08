#include "j2c_all.h"

static const int32_t j2c_parent[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 257, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 180, 442, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 136, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 97, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 257, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 180, 442, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 257, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 469, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 136, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int32_t J2C_cls_parent(int32_t id) { return (id > 0 && id < (int32_t)(sizeof(j2c_parent) / sizeof(int32_t))) ? j2c_parent[id] : 0; }
bool J2C_isinst(const void *obj, int32_t id) {
    if (!obj) return false;
    int32_t c = *(const int32_t *)obj;
    for (int32_t i = 0; i < 64 && c; i++) { if (c == id) return true; c = J2C_cls_parent(c); }
    return false;
}

void j2c_virt_AddBP_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_AddBP((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_AddBP((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_AddBall_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_AddBall((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    case TCBManajer_CLSID: TCBManajer_AddBall((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
void j2c_virt_AddBallLine_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_AddBallLine((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_AddBallLine((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
bool j2c_virt_AddCard_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_AddCard((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_AddCard((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_AddRP_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_AddRP((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    case TCBManajer_CLSID: TCBManajer_AddRP((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
void j2c_virt_AddScore_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_AddScore((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    case TCBManajer_CLSID: TCBManajer_AddScore((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
void j2c_virt_AddTicket_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_AddTicket((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_AddTicket((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_AttackEnd_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_AttackEnd((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_AttackEnd((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_AutoCardFlash_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_AutoCardFlash((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_AutoCardFlash((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
bool j2c_virt_AutoCardSet_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_AutoCardSet((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_AutoCardSet((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_BuyAppFree_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_BuyAppFree((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_BuyAppFree((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_CREATE_STRING_16(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10, int32_t a11, int32_t a12, int32_t a13, int32_t a14, int32_t a15) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_CREATE_STRING((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (int32_t)(a11), (int32_t)(a12), (int32_t)(a13), (int32_t)(a14), (int32_t)(a15)); return;
    case TCBManajer_CLSID: TCBManajer_CREATE_STRING((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (int32_t)(a11), (int32_t)(a12), (int32_t)(a13), (int32_t)(a14), (int32_t)(a15)); return;
    default: break;
    }
}
void j2c_virt_CardGDTString_11(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_CardGDTString((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10)); return;
    case TCBManajer_CLSID: TCBManajer_CardGDTString((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10)); return;
    default: break;
    }
}
int32_t j2c_virt_CardPutCheck_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_CardPutCheck((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_CardPutCheck((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (int32_t)0;
}
void j2c_virt_CardPutClear_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_CardPutClear((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_CardPutClear((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
int32_t j2c_virt_CardPutCount_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_CardPutCount((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_CardPutCount((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
void j2c_virt_CardRefresh_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_CardRefresh((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_CardRefresh((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
bool j2c_virt_CharGDTString_10(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_CharGDTString((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_CharGDTString((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9)));
    default: break;
    }
    return (bool)0;
}
int32_t j2c_virt_CharOpen_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_CharOpen((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_CharOpen((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
bool j2c_virt_Check2Byte_1(void *self, int32_t a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_Check2Byte((TCBMan_2 *)self, (int32_t)(a0)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_Check2Byte((TCBManajer *)self, (int32_t)(a0)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_CheckBack_4(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_CheckBack((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_CheckBack((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_CheckBall_12(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10, bool a11) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_CheckBall((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (bool)(a11)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_CheckBall((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (bool)(a11)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_CheckBallLine_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_CheckBallLine((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_CheckBallLine((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_CheckCardFiles_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_CheckCardFiles((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_CheckCardFiles((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_CheckCharctorFiles_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_CheckCharctorFiles((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_CheckCharctorFiles((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_CheckDefaultCharctor_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_CheckDefaultCharctor((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_CheckDefaultCharctor((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_CheckDownBtn_4(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_CheckDownBtn((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_CheckDownBtn((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_ChrSePlay_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_ChrSePlay((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_ChrSePlay((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_ClearCharDL_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_ClearCharDL((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_ClearCharDL((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_ClearCharDLALL_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_ClearCharDLALL((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_ClearCharDLALL((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_CmdClear_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_CmdClear((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_CmdClear((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_CreateCamera_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_CreateCamera((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_CreateCamera((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
bool j2c_virt_CreateFramebuffer_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_CreateFramebuffer((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_CreateFramebuffer((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_CreateGamepad_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_CreateGamepad((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_CreateGamepad((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
TCB * j2c_virt_CreatePanel_16(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10, int32_t a11, int32_t a12, int32_t a13, int32_t a14, int32_t a15) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (TCB *)(TCBMan_2_CreatePanel((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (int32_t)(a11), (int32_t)(a12), (int32_t)(a13), (int32_t)(a14), (int32_t)(a15)));
    case TCBManajer_CLSID: return (TCB *)(TCBManajer_CreatePanel((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (int32_t)(a11), (int32_t)(a12), (int32_t)(a13), (int32_t)(a14), (int32_t)(a15)));
    default: break;
    }
    return (TCB *)0;
}
TCB * j2c_virt_CreatePanelSingle_8(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (TCB *)(TCBMan_2_CreatePanelSingle((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7)));
    case TCBManajer_CLSID: return (TCB *)(TCBManajer_CreatePanelSingle((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7)));
    default: break;
    }
    return (TCB *)0;
}
void j2c_virt_CreatePlayer_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_CreatePlayer((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_CreatePlayer((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_CreateValueObject_10(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_CreateValueObject((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9)); return;
    case TCBManajer_CLSID: TCBManajer_CreateValueObject((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9)); return;
    default: break;
    }
}
void j2c_virt_CreateValueObjectB_12(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10, int32_t a11) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_CreateValueObjectB((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (int32_t)(a11)); return;
    case TCBManajer_CLSID: TCBManajer_CreateValueObjectB((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (int32_t)(a11)); return;
    default: break;
    }
}
void j2c_virt_CreateWipeInOut_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_CreateWipeInOut((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_CreateWipeInOut((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_DL_ClearData_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_DL_ClearData((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_DL_ClearData((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
int8_t * j2c_virt_DL_GetData_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int8_t *)(TCBMan_2_DL_GetData((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (int8_t *)(TCBManajer_DL_GetData((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (int8_t *)0;
}
int32_t j2c_virt_DL_GetError_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_DL_GetError((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_DL_GetError((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_DL_GetSize_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_DL_GetSize((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_DL_GetSize((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (int32_t)0;
}
bool j2c_virt_DL_IsDownload_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_DL_IsDownload((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_DL_IsDownload((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_DL_SetAPI_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_DL_SetAPI((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_DL_SetAPI((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_DL_SetURL_2(void *self, GlobalWork * a0, const char * a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_DL_SetURL((TCBMan_2 *)self, (GlobalWork *)(a0), (const char *)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_DL_SetURL((TCBManajer *)self, (GlobalWork *)(a0), (const char *)(a1)); return;
    default: break;
    }
}
void j2c_virt_DamageEnd_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_DamageEnd((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_DamageEnd((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_DebugSetLevel_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_DebugSetLevel((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    case TCBManajer_CLSID: TCBManajer_DebugSetLevel((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
void j2c_virt_DeleteCamera_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_DeleteCamera((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_DeleteCamera((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_Dispose_1(void *self, GL10 * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case AndroidGLTexture_CLSID: AndroidGLTexture_Dispose((AndroidGLTexture *)self, (GL10 *)(a0)); return;
    case Compiler_CLSID: GameData_Dispose((GameData *)self, (GlobalWork *)(a0)); return;
    case CompilerSpriteData_CLSID: SpriteData_Dispose((SpriteData *)self, (GlobalWork *)(a0)); return;
    case GameData_CLSID: GameData_Dispose((GameData *)self, (GlobalWork *)(a0)); return;
    case SpriteData_CLSID: SpriteData_Dispose((SpriteData *)self, (GlobalWork *)(a0)); return;
    case PrivGameData_CLSID: GameData_Dispose((GameData *)self, (GlobalWork *)(a0)); return;
    case PrivSpriteData_CLSID: SpriteData_Dispose((SpriteData *)self, (GlobalWork *)(a0)); return;
    case StringTexture_CLSID: StringTexture_Dispose((StringTexture *)self, (GL10 *)(a0)); return;
    case TCBMan_2_CLSID: TCBMan_2_Dispose((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_Dispose((TCBManajer *)self, (GlobalWork *)(a0)); return;
    case offscreen_CLSID: offscreen_Dispose((offscreen *)self, (GL10 *)(a0)); return;
    default: break;
    }
}
void j2c_virt_Draw_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_Draw((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_Draw((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_DrawImage_12(void *self, GlobalWork * a0, ObjReq * a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10, int32_t a11) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_DrawImage((TCBMan_2 *)self, (GlobalWork *)(a0), (ObjReq *)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (int32_t)(a11)); return;
    case TCBManajer_CLSID: TCBManajer_DrawImage((TCBManajer *)self, (GlobalWork *)(a0), (ObjReq *)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (int32_t)(a11)); return;
    default: break;
    }
}
void j2c_virt_DrawSprite_7(void *self, GlobalWork * a0, ObjReq * a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_DrawSprite((TCBMan_2 *)self, (GlobalWork *)(a0), (ObjReq *)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6)); return;
    case TCBManajer_CLSID: TCBManajer_DrawSprite((TCBManajer *)self, (GlobalWork *)(a0), (ObjReq *)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6)); return;
    default: break;
    }
}
void j2c_virt_DrawText_12(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, const char * a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10, int32_t a11) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_DrawText((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (const char *)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (int32_t)(a11)); return;
    case TCBManajer_CLSID: TCBManajer_DrawText((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (const char *)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (int32_t)(a11)); return;
    default: break;
    }
}
void j2c_virt_DrawTextClear_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_DrawTextClear((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_DrawTextClear((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
int32_t j2c_virt_EventDamage_4(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_EventDamage((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_EventDamage((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)));
    default: break;
    }
    return (int32_t)0;
}
bool j2c_virt_FILEInit_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_FILEInit((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_FILEInit((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_GDTString_9(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_GDTString((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8)); return;
    case TCBManajer_CLSID: TCBManajer_GDTString((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8)); return;
    default: break;
    }
}
void j2c_virt_Game13_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_Game13((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_Game13((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_GdtBGM_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_GdtBGM((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_GdtBGM((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
int32_t j2c_virt_GetAppFree_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetAppFree((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetAppFree((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetAtanTable_2(void *self, int32_t a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetAtanTable((TCBMan_2 *)self, (int32_t)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetAtanTable((TCBManajer *)self, (int32_t)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetAttack_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetAttack((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetAttack((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetAttackSelect_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetAttackSelect((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetAttackSelect((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetBOSS_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetBOSS((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetBOSS((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetBall_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetBall((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetBall((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetBallLine_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetBallLine((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetBallLine((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCPU_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCPU((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCPU((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardAddAtack_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardAddAtack((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardAddAtack((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardAngry_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardAngry((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardAngry((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardAttack_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardAttack((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardAttack((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardAttackFm_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardAttackFm((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardAttackFm((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardAttackFmALL_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardAttackFmALL((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardAttackFmALL((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardBattlePoint_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardBattlePoint((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardBattlePoint((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardBattlePointFm_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardBattlePointFm((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardBattlePointFm((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardDefenceFm_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardDefenceFm((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardDefenceFm((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardDefenceFmALL_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardDefenceFmALL((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardDefenceFmALL((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardDeffence_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardDeffence((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardDeffence((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardLevel_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardLevel((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardLevel((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardNo_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardNo((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardNo((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardSynchro_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardSynchro((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardSynchro((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardSynchroStock_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardSynchroStock((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardSynchroStock((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCardVersion_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCardVersion((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCardVersion((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCharVersion_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCharVersion((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCharVersion((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetConfigValue_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetConfigValue((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetConfigValue((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetCost_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetCost((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetCost((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetDeffence_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetDeffence((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetDeffence((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetDeffenceSelect_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetDeffenceSelect((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetDeffenceSelect((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetExp_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetExp((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetExp((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetGDTAddTicket_3(void *self, GlobalWork * a0, int32_t a1, bool a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetGDTAddTicket((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (bool)(a2)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetGDTAddTicket((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (bool)(a2)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetGamePadKey_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetGamePadKey((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetGamePadKey((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetHP_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetHP((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetHP((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetLevel_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetLevel((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetLevel((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
ObjReq * j2c_virt_GetNewObj_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (ObjReq *)(TCBMan_2_GetNewObj((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (ObjReq *)(TCBManajer_GetNewObj((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (ObjReq *)0;
}
int32_t j2c_virt_GetPutCardAttack_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetPutCardAttack((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetPutCardAttack((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetPutCardCost_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetPutCardCost((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetPutCardCost((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetPutCardDefence_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetPutCardDefence((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetPutCardDefence((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int8_t * j2c_virt_GetResData2_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int8_t *)(TCBMan_2_GetResData2((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (int8_t *)(TCBManajer_GetResData2((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (int8_t *)0;
}
const char * j2c_virt_GetResName2_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (const char *)(TCBMan_2_GetResName2((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (const char *)(TCBManajer_GetResName2__0((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (const char *)0;
}
int32_t j2c_virt_GetStagePoint_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetStagePoint((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetStagePoint((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
const char * j2c_virt_GetString_4(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (const char *)(TCBMan_2_GetString((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)));
    case TCBManajer_CLSID: return (const char *)(TCBManajer_GetString((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)));
    default: break;
    }
    return (const char *)0;
}
int32_t j2c_virt_GetSynchro_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetSynchro((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetSynchro((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_GetTicket_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_GetTicket((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_GetTicket((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (int32_t)0;
}
void j2c_virt_ImageDrawSet_9(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_ImageDrawSet((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8)); return;
    case TCBManajer_CLSID: TCBManajer_ImageDrawSet((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8)); return;
    default: break;
    }
}
void j2c_virt_Init_1(void *self, int32_t a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case GameTimer_CLSID: GameTimer_Init((GameTimer *)self, (int32_t)(a0)); return;
    case TCBMan_2_CLSID: TCBMan_2_Init((TCBMan_2 *)self, (GlobalWork *)(intptr_t)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_Init((TCBManajer *)self, (GlobalWork *)(intptr_t)(a0)); return;
    default: break;
    }
}
bool j2c_virt_Init_3_GlobalWork_int_ByteBuffer(void *self, GlobalWork * a0, int32_t a1, ByteBuffer * a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case SpriteData_CLSID: return (bool)(SpriteData_Init__0((SpriteData *)self, (GlobalWork *)(a0), (int32_t)(a1), (ByteBuffer *)(a2)));
    case PrivSpriteData_CLSID: return (bool)(PrivSpriteData_Init((PrivSpriteData *)self, (GlobalWork *)(a0), (int32_t)(a1), (ByteBuffer *)(a2)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_Init_3_GlobalWork_int_byteArr(void *self, GlobalWork * a0, int32_t a1, int8_t * a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case CompilerSpriteData_CLSID: return (bool)(CompilerSpriteData_Init((CompilerSpriteData *)self, (GlobalWork *)(a0), (int32_t)(a1), (int8_t *)(a2)));
    case SpriteData_CLSID: return (bool)(SpriteData_Init__2((SpriteData *)self, (GlobalWork *)(a0), (int32_t)(a1), (int8_t *)(a2)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_Init_4_GlobalWork_String_int_int(void *self, GlobalWork * a0, const char * a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case Compiler_CLSID: return (bool)(GameData_Init__1((GameData *)self, (GlobalWork *)(a0), (const char *)(a1), (int32_t)(a2), (int32_t)(a3)));
    case GameData_CLSID: return (bool)(GameData_Init__1((GameData *)self, (GlobalWork *)(a0), (const char *)(a1), (int32_t)(a2), (int32_t)(a3)));
    case PrivGameData_CLSID: return (bool)(PrivGameData_Init__1((PrivGameData *)self, (GlobalWork *)(a0), (const char *)(a1), (int32_t)(a2), (int32_t)(a3)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_Init_4_GlobalWork_byteArr_int_int(void *self, GlobalWork * a0, int8_t * a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case Compiler_CLSID: return (bool)(GameData_Init__0((GameData *)self, (GlobalWork *)(a0), (int8_t *)(a1), (int32_t)(a2), (int32_t)(a3)));
    case GameData_CLSID: return (bool)(GameData_Init__0((GameData *)self, (GlobalWork *)(a0), (int8_t *)(a1), (int32_t)(a2), (int32_t)(a3)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_InitAutoCardBuf_4(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_InitAutoCardBuf((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)); return;
    case TCBManajer_CLSID: TCBManajer_InitAutoCardBuf((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)); return;
    default: break;
    }
}
void j2c_virt_InitCard_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_InitCard((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_InitCard((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_InitCharAttr_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_InitCharAttr((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_InitCharAttr((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
bool j2c_virt_InitGameData_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_InitGameData((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_InitGameData((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_InitTicket_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_InitTicket((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_InitTicket((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_LIFE_ADD_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_LIFE_ADD((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    case TCBManajer_CLSID: TCBManajer_LIFE_ADD((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
void j2c_virt_LIFE_DEC_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_LIFE_DEC((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    case TCBManajer_CLSID: TCBManajer_LIFE_DEC((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
void j2c_virt_MissionClear_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_MissionClear((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_MissionClear((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
int32_t j2c_virt_MissionLifeCheck_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_MissionLifeCheck((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_MissionLifeCheck((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (int32_t)0;
}
void j2c_virt_MissionLoad_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_MissionLoad((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_MissionLoad((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_MissionSave_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_MissionSave((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_MissionSave((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
bool j2c_virt_MissionText_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_MissionText((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_MissionText((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_PushCheck_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_PushCheck((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_PushCheck((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_PushSE_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_PushSE((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_PushSE((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_ReadStop_1(void *self, bool a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case ConnectionManajer_CLSID: ConnectionManajer_ReadStop((ConnectionManajer *)self, (bool)(a0)); return;
    case OnlineManajer_CLSID: OnlineManajer_ReadStop((OnlineManajer *)self, (bool)(a0)); return;
    default: break;
    }
}
void j2c_virt_ReleaseFramebuffer_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_ReleaseFramebuffer((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_ReleaseFramebuffer((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_ReleaseImage_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_ReleaseImage((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_ReleaseImage((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
bool j2c_virt_RushCheck_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_RushCheck((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_RushCheck((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_RushGoCheck_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_RushGoCheck((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_RushGoCheck((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_SaveConfig_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_SaveConfig((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_SaveConfig((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
bool j2c_virt_SelfDamage_4(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_SelfDamage((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_SelfDamage((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_SetCardNo_4(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_SetCardNo((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)); return;
    case TCBManajer_CLSID: TCBManajer_SetCardNo((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)); return;
    default: break;
    }
}
void j2c_virt_SetCardVersion_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_SetCardVersion((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    case TCBManajer_CLSID: TCBManajer_SetCardVersion((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
void j2c_virt_SetCharDL_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_SetCharDL((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_SetCharDL((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_SetCharVersion_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_SetCharVersion((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    case TCBManajer_CLSID: TCBManajer_SetCharVersion((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
void j2c_virt_SetDefaultOpen_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_SetDefaultOpen((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_SetDefaultOpen((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_SetObj_3(void *self, GlobalWork * a0, int32_t a1, ObjReq * a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_SetObj((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (ObjReq *)(a2)); return;
    case TCBManajer_CLSID: TCBManajer_SetObj((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (ObjReq *)(a2)); return;
    default: break;
    }
}
void j2c_virt_SetString_13(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10, int32_t a11, int32_t a12) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_SetString((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (int32_t)(a11), (int32_t)(a12)); return;
    case TCBManajer_CLSID: TCBManajer_SetString((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9), (int32_t)(a10), (int32_t)(a11), (int32_t)(a12)); return;
    default: break;
    }
}
int32_t j2c_virt_SmapDataCount_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_SmapDataCount((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_SmapDataCount((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)));
    default: break;
    }
    return (int32_t)0;
}
bool j2c_virt_SmapDataEnd_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_SmapDataEnd((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_SmapDataEnd((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (bool)0;
}
int32_t j2c_virt_SmapDataError_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_SmapDataError((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_SmapDataError((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (int32_t)0;
}
bool j2c_virt_SmapDataInit_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_SmapDataInit((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_SmapDataInit((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (bool)0;
}
int32_t j2c_virt_SmapDataNo_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_SmapDataNo((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_SmapDataNo((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (int32_t)0;
}
const char * j2c_virt_SmapDataURL_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (const char *)(TCBMan_2_SmapDataURL((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (const char *)(TCBManajer_SmapDataURL((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (const char *)0;
}
int32_t j2c_virt_SmapDataVersion_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_SmapDataVersion((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_SmapDataVersion((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (int32_t)0;
}
void j2c_virt_SoundLoad_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_SoundLoad((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_SoundLoad((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_SpriteRun_1(void *self, ObjReq * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_SpriteRun((TCBMan_2 *)self, (ObjReq *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_SpriteRun((TCBManajer *)self, (ObjReq *)(a0)); return;
    default: break;
    }
}
void j2c_virt_SpriteSet_2(void *self, ObjReq * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_SpriteSet((TCBMan_2 *)self, (ObjReq *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_SpriteSet((TCBManajer *)self, (ObjReq *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_StartPlayerAttack_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_StartPlayerAttack((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_StartPlayerAttack((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_SwapGameData_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_SwapGameData((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    case TCBManajer_CLSID: TCBManajer_SwapGameData((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
bool j2c_virt_TapGuradCnacelCheck_4(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_TapGuradCnacelCheck((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_TapGuradCnacelCheck((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_TextGDTString_9(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_TextGDTString((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8)); return;
    case TCBManajer_CLSID: TCBManajer_TextGDTString((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8)); return;
    default: break;
    }
}
void j2c_virt_TextGDTStringAlpha_10(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_TextGDTStringAlpha((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9)); return;
    case TCBManajer_CLSID: TCBManajer_TextGDTStringAlpha((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6), (int32_t)(a7), (int32_t)(a8), (int32_t)(a9)); return;
    default: break;
    }
}
void j2c_virt_Voice_4(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_Voice((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)); return;
    case TCBManajer_CLSID: TCBManajer_Voice((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)); return;
    default: break;
    }
}
void j2c_virt__ActReq_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2__ActReq((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer__ActReq((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt__FILELoad_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2__FILELoad((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer__FILELoad((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt__FILESave_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2__FILESave((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer__FILESave((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt__LinkAdd_4(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2__LinkAdd((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)); return;
    case TCBManajer_CLSID: TCBManajer__LinkAdd((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)); return;
    default: break;
    }
}
void j2c_virt__SetObj_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2__SetObj((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer__SetObj((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt__SetObjFlag_4(void *self, GlobalWork * a0, ObjReq * a1, int32_t a2, bool a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2__SetObjFlag((TCBMan_2 *)self, (GlobalWork *)(a0), (ObjReq *)(a1), (int32_t)(a2), (bool)(a3)); return;
    case TCBManajer_CLSID: TCBManajer__SetObjFlag((TCBManajer *)self, (GlobalWork *)(a0), (ObjReq *)(a1), (int32_t)(a2), (bool)(a3)); return;
    default: break;
    }
}
void j2c_virt__SetSize_5(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2__SetSize((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4)); return;
    case TCBManajer_CLSID: TCBManajer__SetSize((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4)); return;
    default: break;
    }
}
void j2c_virt__SetXY_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2__SetXY((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    case TCBManajer_CLSID: TCBManajer__SetXY((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
void j2c_virt__TFlag_4(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2__TFlag((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)); return;
    case TCBManajer_CLSID: TCBManajer__TFlag((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3)); return;
    default: break;
    }
}
void j2c_virt__TKill_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2__TKill((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer__TKill((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt__TKilx_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2__TKilx((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    case TCBManajer_CLSID: TCBManajer__TKilx((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
void j2c_virt__TLoop_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2__TLoop((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    case TCBManajer_CLSID: TCBManajer__TLoop((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
TCB * j2c_virt__TaskMake_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (TCB *)(TCBMan_2__TaskMake((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (TCB *)(TCBManajer__TaskMake((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (TCB *)0;
}
bool j2c_virt_binCnv_3(void *self, int8_t * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case Compiler_CLSID: return (bool)(GameData_binCnv__0((GameData *)self, (int8_t *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case GameData_CLSID: return (bool)(GameData_binCnv__0((GameData *)self, (int8_t *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case PrivGameData_CLSID: return (bool)(PrivGameData_binCnv((PrivGameData *)self, (int32_t)(intptr_t)(a0), (ByteBuffer *)(intptr_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (bool)0;
}
int8_t * j2c_virt_build_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case DacRebuilder_CLSID: return (int8_t *)(DacRebuilder_build((DacRebuilder *)self));
    case DacWriterCore_CLSID: return (int8_t *)(DacWriterCore_build((DacWriterCore *)self));
    case DacRebuilder_2_CLSID: return (int8_t *)(DacRebuilder_2_build((DacRebuilder_2 *)self));
    case DacWriterCore_2_CLSID: return (int8_t *)(DacWriterCore_2_build((DacWriterCore_2 *)self));
    case Builder_CLSID: return (int8_t *)(Builder_build((Builder *)self));
    default: break;
    }
    return (int8_t *)0;
}
void j2c_virt_cancel_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case ConnectionManajer_CLSID: ConnectionManajer_cancel((ConnectionManajer *)self); return;
    case Picker_CLSID: Picker_cancel((Picker *)self); return;
    case Carousel_CLSID: Carousel_cancel((Carousel *)self); return;
    case Screen_CLSID: Screen_cancel((Screen *)self); return;
    case OnlineManajer_CLSID: ConnectionManajer_cancel((ConnectionManajer *)self); return;
    case AutoCardTask_CLSID: AutoCardTask_cancel((AutoCardTask *)self); return;
    case AcceptThread_CLSID: AcceptThread_cancel((AcceptThread *)self); return;
    case ConnectThread_CLSID: ConnectThread_cancel((ConnectThread *)self); return;
    case ConnectedThread_CLSID: ConnectedThread_cancel((ConnectedThread *)self); return;
    default: break;
    }
}
bool j2c_virt_checkNewsDate_3(void *self, GlobalWork * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_checkNewsDate((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_checkNewsDate((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_clear_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case BluetoothServerThread_CLSID: BluetoothServerThread_clear((BluetoothServerThread *)self); return;
    case ButtonObject_CLSID: ButtonObject_clear((ButtonObject *)self); return;
    case StringTexture_CLSID: StringTexture_clear((StringTexture *)self); return;
    case ErrorReporter_CLSID: ErrorReporter_clear((ErrorReporter *)self); return;
    default: break;
    }
}
void j2c_virt_clearData_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case ConnectionManajer_CLSID: ConnectionManajer_clearData((ConnectionManajer *)self); return;
    case OnlineManajer_CLSID: OnlineManajer_clearData((OnlineManajer *)self); return;
    default: break;
    }
}
void j2c_virt_close_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case ImageLoader_CLSID: ImageLoader_close((ImageLoader *)self); return;
    case BufReader_CLSID: BufReader_close((BufReader *)self); return;
    case SprWriter_CLSID: SprWriter_close((SprWriter *)self); return;
    default: break;
    }
}
int32_t j2c_virt_code_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case VidFunction_CLSID: return (int32_t)(VidFunction_code((VidFunction *)self));
    case GifFunction_CLSID: return (int32_t)(GifFunction_code((GifFunction *)self));
    default: break;
    }
    return (int32_t)0;
}
bool j2c_virt_decodeData_7(void *self, GlobalWork * a0, int8_t * a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6) {
    switch (self ? *(const int32_t *)self : 0) {
    case Compiler_CLSID: return (bool)(GameData_decodeData((GameData *)self, (GlobalWork *)(a0), (int8_t *)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6)));
    case GameData_CLSID: return (bool)(GameData_decodeData((GameData *)self, (GlobalWork *)(a0), (int8_t *)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6)));
    case PrivGameData_CLSID: return (bool)(PrivGameData_decodeData((PrivGameData *)self, (GlobalWork *)(a0), (int32_t)(intptr_t)(a1), (ByteBuffer *)(intptr_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5), (int32_t)(a6)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_disconnect_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case OnlineLobbyClient_CLSID: OnlineLobbyClient_disconnect((OnlineLobbyClient *)self); return;
    default: break;
    }
}
void j2c_virt_dismiss_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case Overlay_CLSID: Overlay_dismiss((Overlay *)self); return;
    default: break;
    }
}
void j2c_virt_dispose_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case ConnectionManajer_CLSID: ConnectionManajer_dispose((ConnectionManajer *)self); return;
    case GlobalWork_CLSID: GlobalWork_dispose((GlobalWork *)self); return;
    case Graphics2D_CLSID: Graphics2D_dispose((Graphics2D *)self); return;
    case OnlineManajer_CLSID: OnlineManajer_dispose((OnlineManajer *)self); return;
    case SoundEffect_CLSID: SoundEffect_dispose((SoundEffect *)self); return;
    default: break;
    }
}
void j2c_virt_draw_1(void *self, GL10 * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case AndroidGLModel_CLSID: AndroidGLModel_draw((AndroidGLModel *)self, (GL10 *)(a0)); return;
    case SubMesh_CLSID: SubMesh_draw((SubMesh *)self, (GL10 *)(a0)); return;
    case AndroidGLModelWithTransform_CLSID: AndroidGLModelWithTransform_draw((AndroidGLModelWithTransform *)self, (GL10 *)(a0)); return;
    case Slant_CLSID: Slant_draw((Slant *)self, (Canvas *)(a0)); return;
    case Slice_CLSID: Slice_draw((Slice *)self, (Canvas *)(a0)); return;
    case ThreePartDrawable_CLSID: ThreePartDrawable_draw((ThreePartDrawable *)self, (Canvas *)(a0)); return;
    default: break;
    }
}
bool j2c_virt_equals_1(void *self, void * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case Form_CLSID: return (bool)(Form_equals((Form *)self, (void *)(a0)));
    default: break;
    }
    return (bool)0;
}
int64_t j2c_virt_genrand_int32_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int64_t)(TCBMan_2_genrand_int32((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (int64_t)(TCBManajer_genrand_int32((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (int64_t)0;
}
int32_t j2c_virt_get_1(void *self, int32_t a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case AutoCardTask_CLSID: return (int32_t)(AutoCardTask_get((AutoCardTask *)self, (int32_t)(a0)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_getAngleKey_5(void *self, GlobalWork * a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_getAngleKey((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_getAngleKey((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_getCount_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case ItemdataAdapter_CLSID: return (int32_t)(ItemdataAdapter_getCount((ItemdataAdapter *)self));
    case TrackAdapter_CLSID: return (int32_t)(TrackAdapter_getCount((TrackAdapter *)self));
    case Listview1Adapter_CLSID: return (int32_t)(Listview1Adapter_getCount((Listview1Adapter *)self));
    default: break;
    }
    return (int32_t)0;
}
int8_t * j2c_virt_getData_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case CompilerSpriteData_CLSID: return (int8_t *)(SpriteData_getData__0((SpriteData *)self));
    case ConnectionManajer_CLSID: return (int8_t *)(ConnectionManajer_getData((ConnectionManajer *)self));
    case SpriteData_CLSID: return (int8_t *)(SpriteData_getData__0((SpriteData *)self));
    case OnlineManajer_CLSID: return (int8_t *)(OnlineManajer_getData((OnlineManajer *)self));
    case PrivSpriteData_CLSID: return (int8_t *)(SpriteData_getData__0((SpriteData *)self));
    default: break;
    }
    return (int8_t *)0;
}
int32_t j2c_virt_getHeight_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case AlphaDecoder_CLSID: return (int32_t)(AlphaDecoder_getHeight((AlphaDecoder *)self));
    case VideoTexture_CLSID: return (int32_t)(VideoTexture_getHeight((VideoTexture *)self));
    case WhiteBallController_CLSID: return (int32_t)(WhiteBallController_getHeight((WhiteBallController *)self));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_getNewsCount_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_getNewsCount((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_getNewsCount((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (int32_t)0;
}
int32_t j2c_virt_getReadDataSize_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case ConnectionManajer_CLSID: return (int32_t)(ConnectionManajer_getReadDataSize((ConnectionManajer *)self));
    case OnlineManajer_CLSID: return (int32_t)(OnlineManajer_getReadDataSize((OnlineManajer *)self));
    default: break;
    }
    return (int32_t)0;
}
int8_t * j2c_virt_getSendData_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case ConnectionManajer_CLSID: return (int8_t *)(ConnectionManajer_getSendData((ConnectionManajer *)self));
    case OnlineManajer_CLSID: return (int8_t *)(OnlineManajer_getSendData((OnlineManajer *)self));
    default: break;
    }
    return (int8_t *)0;
}
int32_t j2c_virt_getWidth_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case AlphaDecoder_CLSID: return (int32_t)(AlphaDecoder_getWidth((AlphaDecoder *)self));
    case VideoTexture_CLSID: return (int32_t)(VideoTexture_getWidth((VideoTexture *)self));
    case WhiteBallController_CLSID: return (int32_t)(WhiteBallController_getWidth((WhiteBallController *)self));
    default: break;
    }
    return (int32_t)0;
}
void j2c_virt_glTexParameterf_3(void *self, int32_t a0, int32_t a1, float a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case GL20_CLSID: GL20_glTexParameterf((GL20 *)self, (int32_t)(a0), (int32_t)(a1), (float)(a2)); return;
    default: break;
    }
}
void j2c_virt_init_by_array_2(void *self, GlobalWork * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_init_by_array((TCBMan_2 *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_init_by_array((TCBManajer *)self, (GlobalWork *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_init_genrand_2(void *self, GlobalWork * a0, int64_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_init_genrand((TCBMan_2 *)self, (GlobalWork *)(a0), (int64_t)(a1)); return;
    case TCBManajer_CLSID: TCBManajer_init_genrand((TCBManajer *)self, (GlobalWork *)(a0), (int64_t)(a1)); return;
    default: break;
    }
}
bool j2c_virt_isConnect_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case ConnectionManajer_CLSID: return (bool)(ConnectionManajer_isConnect((ConnectionManajer *)self));
    case OnlineManajer_CLSID: return (bool)(OnlineManajer_isConnect((OnlineManajer *)self));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_isConnected_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case OnlineLobbyClient_CLSID: return (bool)(OnlineLobbyClient_isConnected((OnlineLobbyClient *)self));
    default: break;
    }
    return (bool)0;
}
int32_t j2c_virt_isMission_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int32_t)(TCBMan_2_isMission((TCBMan_2 *)self, (GlobalWork *)(a0)));
    case TCBManajer_CLSID: return (int32_t)(TCBManajer_isMission((TCBManajer *)self, (GlobalWork *)(a0)));
    default: break;
    }
    return (int32_t)0;
}
bool j2c_virt_isServer_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case ConnectionManajer_CLSID: return (bool)(ConnectionManajer_isServer((ConnectionManajer *)self));
    case OnlineManajer_CLSID: return (bool)(OnlineManajer_isServer((OnlineManajer *)self));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_newsData_3(void *self, GlobalWork * a0, int8_t * a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_newsData((TCBMan_2 *)self, (GlobalWork *)(a0), (int8_t *)(a1), (int32_t)(a2)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_newsData((TCBManajer *)self, (GlobalWork *)(a0), (int8_t *)(a1), (int32_t)(a2)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_onAnimationUpdate_1(void *self, ValueAnimator * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case SpotlightView_anon1_CLSID: SpotlightView_anon1_onAnimationUpdate((SpotlightView_anon1 *)self, (ValueAnimator *)(a0)); return;
    default: break;
    }
}
void j2c_virt_onBuildDone_1(void *self, const char * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case PacBuilder_anon2_CLSID: PacBuilder_anon2_onBuildDone((PacBuilder_anon2 *)self, (const char *)(a0)); return;
    default: break;
    }
}
void j2c_virt_onBuildStart_3(void *self, const char * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case PacBuilder_anon2_CLSID: PacBuilder_anon2_onBuildStart((PacBuilder_anon2 *)self, (const char *)(a0), (int32_t)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
void j2c_virt_onCancel_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case NavAdapter_CLSID: NavAdapter_onCancel((NavAdapter *)self); return;
    case Picker_anon1_CLSID: Picker_anon1_onCancel((Picker_anon1 *)self); return;
    case Carousel_anon1_CLSID: Carousel_anon1_onCancel((Carousel_anon1 *)self); return;
    case Screen_anon2_CLSID: Screen_anon2_onCancel((Screen_anon2 *)self); return;
    case Palette_anon1_anon1_CLSID: Palette_anon1_anon1_onCancel((Palette_anon1_anon1 *)self); return;
    case PreBattle_anon1_anon1_CLSID: PreBattle_anon1_anon1_onCancel((PreBattle_anon1_anon1 *)self); return;
    case SoundEffect_anon4_anon1_CLSID: SoundEffect_anon4_anon1_onCancel((SoundEffect_anon4_anon1 *)self); return;
    case slot_anon1_anon1_CLSID: slot_anon1_anon1_onCancel((slot_anon1_anon1 *)self); return;
    default: break;
    }
}
void j2c_virt_onChosen_1(void *self, const char * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case PreBattle_anon1_anon1_CLSID: PreBattle_anon1_anon1_onChosen((PreBattle_anon1_anon1 *)self, (const char *)(a0)); return;
    case SoundEffect_anon4_anon1_CLSID: SoundEffect_anon4_anon1_onChosen((SoundEffect_anon4_anon1 *)self, (const char *)(a0)); return;
    default: break;
    }
}
void j2c_virt_onClick_1(void *self, View * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case BluetoothSearch_CLSID: BluetoothSearch_onClick((BluetoothSearch *)self, (View *)(a0)); return;
    case CharStore_CLSID: CharStore_onClick((CharStore *)self, (View *)(a0)); return;
    case WifiSearch_CLSID: WifiSearch_onClick((WifiSearch *)self, (View *)(a0)); return;
    case CharStore_anon4_CLSID: CharStore_anon4_onClick((CharStore_anon4 *)self, (View *)(a0)); return;
    case CharStore_anon5_CLSID: CharStore_anon5_onClick((CharStore_anon5 *)self, (View *)(a0)); return;
    case CharStore_anon6_CLSID: CharStore_anon6_onClick((CharStore_anon6 *)self, (View *)(a0)); return;
    case Config_anon1_CLSID: Config_anon1_onClick((Config_anon1 *)self, (View *)(a0)); return;
    case Config_anon2_CLSID: Config_anon2_onClick((Config_anon2 *)self, (View *)(a0)); return;
    case DebugMenu_anon1_CLSID: DebugMenu_anon1_onClick((DebugMenu_anon1 *)self, (View *)(a0)); return;
    case DebugMenu_anon2_CLSID: DebugMenu_anon2_onClick((DebugMenu_anon2 *)self, (View *)(a0)); return;
    case DebugMenu_anon3_CLSID: DebugMenu_anon3_onClick((DebugMenu_anon3 *)self, (View *)(a0)); return;
    case DebugMenu_anon4_CLSID: DebugMenu_anon4_onClick((DebugMenu_anon4 *)self, (View *)(a0)); return;
    case DebugMenu_anon5_CLSID: DebugMenu_anon5_onClick((DebugMenu_anon5 *)self, (View *)(a0)); return;
    case DebugMenu_anon6_CLSID: DebugMenu_anon6_onClick((DebugMenu_anon6 *)self, (View *)(a0)); return;
    case DebugMenu_anon7_CLSID: DebugMenu_anon7_onClick((DebugMenu_anon7 *)self, (View *)(a0)); return;
    case ExtraModes_anon2_CLSID: ExtraModes_anon2_onClick((ExtraModes_anon2 *)self, (View *)(a0)); return;
    case ExtraModes_anon18_CLSID: ExtraModes_anon18_onClick((ExtraModes_anon18 *)self, (View *)(a0)); return;
    case ExtraModes_anon20_CLSID: ExtraModes_anon20_onClick((ExtraModes_anon20 *)self, (View *)(a0)); return;
    case Picker_anon2_CLSID: Picker_anon2_onClick((Picker_anon2 *)self, (View *)(a0)); return;
    case MenuKit_anon5_CLSID: MenuKit_anon5_onClick((MenuKit_anon5 *)self, (View *)(a0)); return;
    case MenuKit_anon6_CLSID: MenuKit_anon6_onClick((MenuKit_anon6 *)self, (View *)(a0)); return;
    case MenuKit_anon9_CLSID: MenuKit_anon9_onClick((MenuKit_anon9 *)self, (View *)(a0)); return;
    case ModLoader_anon3_CLSID: ModLoader_anon3_onClick((ModLoader_anon3 *)self, (View *)(a0)); return;
    case OnScreenKeyboard_anon1_CLSID: OnScreenKeyboard_anon1_onClick((OnScreenKeyboard_anon1 *)self, (View *)(a0)); return;
    case OnScreenKeyboard_anon2_CLSID: OnScreenKeyboard_anon2_onClick((OnScreenKeyboard_anon2 *)self, (View *)(a0)); return;
    case OnlineSearch_anon5_CLSID: OnlineSearch_anon5_onClick((OnlineSearch_anon5 *)self, (View *)(a0)); return;
    case OnlineSearch_anon6_CLSID: OnlineSearch_anon6_onClick((OnlineSearch_anon6 *)self, (View *)(a0)); return;
    case OnlineStore_anon6_CLSID: OnlineStore_anon6_onClick((OnlineStore_anon6 *)self, (View *)(a0)); return;
    case OnlineStoreActivity_anon1_CLSID: OnlineStoreActivity_anon1_onClick((OnlineStoreActivity_anon1 *)self, (View *)(a0)); return;
    case OnlineStoreActivity_anon3_CLSID: OnlineStoreActivity_anon3_onClick((OnlineStoreActivity_anon3 *)self, (View *)(a0)); return;
    case OnlineStoreActivity_anon4_CLSID: OnlineStoreActivity_anon4_onClick((OnlineStoreActivity_anon4 *)self, (View *)(a0)); return;
    case PortMenu_anon4_CLSID: PortMenu_anon4_onClick((PortMenu_anon4 *)self, (View *)(a0)); return;
    case PortMenu_anon8_CLSID: PortMenu_anon8_onClick((PortMenu_anon8 *)self, (View *)(a0)); return;
    case PortMenu_anon11_CLSID: PortMenu_anon11_onClick((PortMenu_anon11 *)self, (View *)(a0)); return;
    case PortMenu_anon16_CLSID: PortMenu_anon16_onClick((PortMenu_anon16 *)self, (View *)(a0)); return;
    case Video_anon1_anon1_anon3_CLSID: Video_anon1_anon1_anon3_onClick((Video_anon1_anon1_anon3 *)self, (View *)(a0)); return;
    case Video_anon2_anon1_anon3_CLSID: Video_anon2_anon1_anon3_onClick((Video_anon2_anon1_anon3 *)self, (View *)(a0)); return;
    case Video_anon6_anon1_anon3_CLSID: Video_anon6_anon1_anon3_onClick((Video_anon6_anon1_anon3 *)self, (View *)(a0)); return;
    case XMLBattleAnimationEngine_anon3_CLSID: XMLBattleAnimationEngine_anon3_onClick((XMLBattleAnimationEngine_anon3 *)self, (View *)(a0)); return;
    case smap_anon1_CLSID: smap_anon1_onClick((smap_anon1 *)self, (View *)(a0)); return;
    case smap_anon2_CLSID: smap_anon2_onClick((smap_anon2 *)self, (View *)(a0)); return;
    case smap_anon3_CLSID: smap_anon3_onClick((smap_anon3 *)self, (View *)(a0)); return;
    case smap_anon4_CLSID: smap_anon4_onClick((smap_anon4 *)self, (View *)(a0)); return;
    case smap_anon5_CLSID: smap_anon5_onClick((smap_anon5 *)self, (View *)(a0)); return;
    case smap_anon6_CLSID: smap_anon6_onClick((smap_anon6 *)self, (View *)(a0)); return;
    case smap_anon7_CLSID: smap_anon7_onClick((smap_anon7 *)self, (View *)(a0)); return;
    case smap_anon8_CLSID: smap_anon8_onClick((smap_anon8 *)self, (View *)(a0)); return;
    case smap_anon9_CLSID: smap_anon9_onClick((smap_anon9 *)self, (View *)(a0)); return;
    case smap_anon10_CLSID: smap_anon10_onClick((smap_anon10 *)self, (View *)(a0)); return;
    case smap_anon11_CLSID: smap_anon11_onClick((smap_anon11 *)self, (View *)(a0)); return;
    case smap_anon13_CLSID: smap_anon13_onClick((smap_anon13 *)self, (View *)(a0)); return;
    case smap_anon14_CLSID: smap_anon14_onClick((smap_anon14 *)self, (View *)(a0)); return;
    case smap_anon15_CLSID: smap_anon15_onClick((smap_anon15 *)self, (View *)(a0)); return;
    case smap_anon16_CLSID: smap_anon16_onClick((smap_anon16 *)self, (View *)(a0)); return;
    case smap_anon17_CLSID: smap_anon17_onClick((smap_anon17 *)self, (View *)(a0)); return;
    case smap_anon18_CLSID: smap_anon18_onClick((smap_anon18 *)self, (View *)(a0)); return;
    case SagaCarouselView_anon2_CLSID: SagaCarouselView_anon2_onClick((SagaCarouselView_anon2 *)self, (View *)(a0)); return;
    case SagaCarouselView_anon3_CLSID: SagaCarouselView_anon3_onClick((SagaCarouselView_anon3 *)self, (View *)(a0)); return;
    case StoryMode_anon6_CLSID: StoryMode_anon6_onClick((StoryMode_anon6 *)self, (View *)(a0)); return;
    case MainActivity_anon3_CLSID: MainActivity_anon3_onClick((MainActivity_anon3 *)self, (View *)(a0)); return;
    case MainActivity_anon4_CLSID: MainActivity_anon4_onClick((MainActivity_anon4 *)self, (View *)(a0)); return;
    default: break;
    }
}
void j2c_virt_onClick_2(void *self, DialogInterface * a0, int32_t a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case OkAdapter2_CLSID: OkAdapter2_onClick((OkAdapter2 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case ClickEvent_2_anon1_CLSID: ClickEvent_2_anon1_onClick((ClickEvent_2_anon1 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case ConnectionActivity_anon1_CLSID: ConnectionActivity_anon1_onClick((ConnectionActivity_anon1 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case ConnectionActivity_anon2_CLSID: ConnectionActivity_anon2_onClick((ConnectionActivity_anon2 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case OnlineSearch_anon7_CLSID: OnlineSearch_anon7_onClick((OnlineSearch_anon7 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case OnlineSearch_anon11_CLSID: OnlineSearch_anon11_onClick((OnlineSearch_anon11 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case OnlineStoreActivity_anon12_anon1_CLSID: OnlineStoreActivity_anon12_anon1_onClick((OnlineStoreActivity_anon12_anon1 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case OnlineStoreActivity_anon12_anon2_CLSID: OnlineStoreActivity_anon12_anon2_onClick((OnlineStoreActivity_anon12_anon2 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case PortMenu_anon17_CLSID: PortMenu_anon17_onClick((PortMenu_anon17 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon2_CLSID: WifiSearch_anon2_onClick((WifiSearch_anon2 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon3_CLSID: WifiSearch_anon3_onClick((WifiSearch_anon3 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon4_CLSID: WifiSearch_anon4_onClick((WifiSearch_anon4 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon6_CLSID: WifiSearch_anon6_onClick((WifiSearch_anon6 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon7_CLSID: WifiSearch_anon7_onClick((WifiSearch_anon7 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon8_CLSID: WifiSearch_anon8_onClick((WifiSearch_anon8 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon9_CLSID: WifiSearch_anon9_onClick((WifiSearch_anon9 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon10_CLSID: WifiSearch_anon10_onClick((WifiSearch_anon10 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon11_CLSID: WifiSearch_anon11_onClick((WifiSearch_anon11 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon14_CLSID: WifiSearch_anon14_onClick((WifiSearch_anon14 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon15_CLSID: WifiSearch_anon15_onClick((WifiSearch_anon15 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon16_CLSID: WifiSearch_anon16_onClick((WifiSearch_anon16 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    case WifiSearch_anon17_CLSID: WifiSearch_anon17_onClick((WifiSearch_anon17 *)self, (DialogInterface *)(a0), (int32_t)(a1)); return;
    default: break;
    }
}
void j2c_virt_onClosed_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case PreBattle_anon1_anon1_CLSID: PreBattle_anon1_anon1_onClosed((PreBattle_anon1_anon1 *)self); return;
    case SoundEffect_anon4_anon1_CLSID: SoundEffect_anon4_anon1_onClosed((SoundEffect_anon4_anon1 *)self); return;
    default: break;
    }
}
void j2c_virt_onCompletion_1(void *self, MediaPlayer * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case SoundEffect_CLSID: SoundEffect_onCompletion((SoundEffect *)self, (MediaPlayer *)(a0)); return;
    case ExtraModes_anon16_CLSID: ExtraModes_anon16_onCompletion((ExtraModes_anon16 *)self, (MediaPlayer *)(a0)); return;
    case MenuKit_anon2_CLSID: MenuKit_anon2_onCompletion((MenuKit_anon2 *)self, (MediaPlayer *)(a0)); return;
    case Screen_anon9_CLSID: Screen_anon9_onCompletion((Screen_anon9 *)self, (MediaPlayer *)(a0)); return;
    case SoundEffect_anon1_anon1_CLSID: SoundEffect_anon1_anon1_onCompletion((SoundEffect_anon1_anon1 *)self, (MediaPlayer *)(a0)); return;
    case SoundEffect_anon3_CLSID: SoundEffect_anon3_onCompletion((SoundEffect_anon3 *)self, (MediaPlayer *)(a0)); return;
    case Video_anon1_anon1_anon4_CLSID: Video_anon1_anon1_anon4_onCompletion((Video_anon1_anon1_anon4 *)self, (MediaPlayer *)(a0)); return;
    case Video_anon2_anon1_anon4_CLSID: Video_anon2_anon1_anon4_onCompletion((Video_anon2_anon1_anon4 *)self, (MediaPlayer *)(a0)); return;
    case Video_anon6_anon1_anon4_CLSID: Video_anon6_anon1_anon4_onCompletion((Video_anon6_anon1_anon4 *)self, (MediaPlayer *)(a0)); return;
    case XMLBattleAnimationEngine_anon11_CLSID: XMLBattleAnimationEngine_anon11_onCompletion((XMLBattleAnimationEngine_anon11 *)self, (MediaPlayer *)(a0)); return;
    case XMLBattleAnimationEngine_anon12_CLSID: XMLBattleAnimationEngine_anon12_onCompletion((XMLBattleAnimationEngine_anon12 *)self, (MediaPlayer *)(a0)); return;
    case TalkingTextPlayer_anon1_CLSID: TalkingTextPlayer_anon1_onCompletion((TalkingTextPlayer_anon1 *)self, (MediaPlayer *)(a0)); return;
    default: break;
    }
}
void j2c_virt_onConfirm_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case NavAdapter_CLSID: NavAdapter_onConfirm((NavAdapter *)self); return;
    case Picker_anon1_CLSID: Picker_anon1_onConfirm((Picker_anon1 *)self); return;
    case Carousel_anon1_CLSID: Carousel_anon1_onConfirm((Carousel_anon1 *)self); return;
    case Screen_anon2_CLSID: Screen_anon2_onConfirm((Screen_anon2 *)self); return;
    default: break;
    }
}
void j2c_virt_onConnected_2(void *self, const char * a0, J2CMap * a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case MainActivity_anon5_CLSID: MainActivity_anon5_onConnected((MainActivity_anon5 *)self, (const char *)(a0), (J2CMap *)(a1)); return;
    default: break;
    }
}
void j2c_virt_onConnectionError_3(void *self, const char * a0, const char * a1, const char * a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case MainActivity_anon5_CLSID: MainActivity_anon5_onConnectionError((MainActivity_anon5 *)self, (const char *)(a0), (const char *)(a1), (const char *)(a2)); return;
    default: break;
    }
}
void j2c_virt_onConnectionStopped_1(void *self, const char * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case MainActivity_anon5_CLSID: MainActivity_anon5_onConnectionStopped((MainActivity_anon5 *)self, (const char *)(a0)); return;
    default: break;
    }
}
void j2c_virt_onDataReceived_3(void *self, const char * a0, int8_t * a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case MainActivity_anon5_CLSID: MainActivity_anon5_onDataReceived((MainActivity_anon5 *)self, (const char *)(a0), (int8_t *)(a1), (int32_t)(a2)); return;
    default: break;
    }
}
void j2c_virt_onDataSent_2(void *self, const char * a0, int8_t * a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case MainActivity_anon5_CLSID: MainActivity_anon5_onDataSent((MainActivity_anon5 *)self, (const char *)(a0), (int8_t *)(a1)); return;
    default: break;
    }
}
void j2c_virt_onDown_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case NavAdapter_CLSID: NavAdapter_onDown((NavAdapter *)self); return;
    case Picker_anon1_CLSID: Picker_anon1_onDown((Picker_anon1 *)self); return;
    case Carousel_anon1_CLSID: NavAdapter_onDown((NavAdapter *)self); return;
    case Screen_anon2_CLSID: Screen_anon2_onDown((Screen_anon2 *)self); return;
    default: break;
    }
}
void j2c_virt_onEpisodeClicked_1(void *self, Episode * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case StoryMode_anon2_CLSID: StoryMode_anon2_onEpisodeClicked((StoryMode_anon2 *)self, (Episode *)(a0)); return;
    default: break;
    }
}
void j2c_virt_onError_1(void *self, const char * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case PacBuilder_anon2_CLSID: PacBuilder_anon2_onError((PacBuilder_anon2 *)self, (const char *)(a0)); return;
    default: break;
    }
}
bool j2c_virt_onError_3(void *self, MediaPlayer * a0, int32_t a1, int32_t a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case ExtraModes_anon17_CLSID: return (bool)(ExtraModes_anon17_onError((ExtraModes_anon17 *)self, (MediaPlayer *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case MenuKit_anon3_CLSID: return (bool)(MenuKit_anon3_onError((MenuKit_anon3 *)self, (MediaPlayer *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case Screen_anon10_CLSID: return (bool)(Screen_anon10_onError((Screen_anon10 *)self, (MediaPlayer *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case VideoTexture_anon2_CLSID: return (bool)(VideoTexture_anon2_onError((VideoTexture_anon2 *)self, (MediaPlayer *)(a0), (int32_t)(a1), (int32_t)(a2)));
    case TalkingTextPlayer_anon2_CLSID: return (bool)(TalkingTextPlayer_anon2_onError((TalkingTextPlayer_anon2 *)self, (MediaPlayer *)(a0), (int32_t)(a1), (int32_t)(a2)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_onHit_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case ExtraModes_anon19_CLSID: ExtraModes_anon19_onHit((ExtraModes_anon19 *)self); return;
    default: break;
    }
}
void j2c_virt_onIPSelected_1(void *self, InetAddress * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case WifiSearch_anon1_CLSID: WifiSearch_anon1_onIPSelected((WifiSearch_anon1 *)self, (InetAddress *)(a0)); return;
    case WifiSearch_anon5_CLSID: WifiSearch_anon5_onIPSelected((WifiSearch_anon5 *)self, (InetAddress *)(a0)); return;
    default: break;
    }
}
void j2c_virt_onItemClick_4(void *self, AdapterView * a0, View * a1, int32_t a2, int64_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case ClickEvent_CLSID: ClickEvent_onItemClick((ClickEvent *)self, (AdapterView *)(a0), (View *)(a1), (int32_t)(a2), (int64_t)(a3)); return;
    case ClickEvent_2_CLSID: ClickEvent_2_onItemClick((ClickEvent_2 *)self, (AdapterView *)(a0), (View *)(a1), (int32_t)(a2), (int64_t)(a3)); return;
    case MusicItemClickListener_CLSID: MusicItemClickListener_onItemClick((MusicItemClickListener *)self, (AdapterView *)(a0), (View *)(a1), (int32_t)(a2), (int64_t)(a3)); return;
    case Screen_anon3_CLSID: Screen_anon3_onItemClick((Screen_anon3 *)self, (AdapterView *)(a0), (View *)(a1), (int32_t)(a2), (int64_t)(a3)); return;
    case OnlineSearch_anon4_CLSID: OnlineSearch_anon4_onItemClick((OnlineSearch_anon4 *)self, (AdapterView *)(a0), (View *)(a1), (int32_t)(a2), (int64_t)(a3)); return;
    default: break;
    }
}
bool j2c_virt_onKey_3(void *self, DialogInterface * a0, int32_t a1, KeyEvent * a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case ExtraModes_anon1_CLSID: return (bool)(ExtraModes_anon1_onKey((ExtraModes_anon1 *)self, (DialogInterface *)(a0), (int32_t)(a1), (KeyEvent *)(a2)));
    case Overlay_anon1_CLSID: return (bool)(Overlay_anon1_onKey((Overlay_anon1 *)self, (View *)(a0), (int32_t)(a1), (KeyEvent *)(a2)));
    case StoryMode_anon3_CLSID: return (bool)(StoryMode_anon3_onKey((StoryMode_anon3 *)self, (DialogInterface *)(a0), (int32_t)(a1), (KeyEvent *)(a2)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_onLeft_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case NavAdapter_CLSID: NavAdapter_onLeft((NavAdapter *)self); return;
    case Picker_anon1_CLSID: Picker_anon1_onLeft((Picker_anon1 *)self); return;
    case Carousel_anon1_CLSID: Carousel_anon1_onLeft((Carousel_anon1 *)self); return;
    case Screen_anon2_CLSID: Screen_anon2_onLeft((Screen_anon2 *)self); return;
    default: break;
    }
}
void j2c_virt_onLoaded_2(void *self, File * a0, Bitmap * a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case Carousel_anon8_CLSID: Carousel_anon8_onLoaded((Carousel_anon8 *)self, (File *)(a0), (Bitmap *)(a1)); return;
    case Screen_anon11_CLSID: Screen_anon11_onLoaded((Screen_anon11 *)self, (File *)(a0), (Bitmap *)(a1)); return;
    default: break;
    }
}
void j2c_virt_onMiss_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case ExtraModes_anon19_CLSID: ExtraModes_anon19_onMiss((ExtraModes_anon19 *)self); return;
    default: break;
    }
}
void j2c_virt_onPick_1(void *self, int32_t a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case Palette_anon1_anon1_CLSID: Palette_anon1_anon1_onPick((Palette_anon1_anon1 *)self, (int32_t)(a0)); return;
    case slot_anon1_anon1_CLSID: slot_anon1_anon1_onPick((slot_anon1_anon1 *)self, (int32_t)(a0)); return;
    default: break;
    }
}
void j2c_virt_onPrepared_1(void *self, MediaPlayer * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case MenuKit_anon1_CLSID: MenuKit_anon1_onPrepared((MenuKit_anon1 *)self, (MediaPlayer *)(a0)); return;
    case Screen_anon7_CLSID: Screen_anon7_onPrepared((Screen_anon7 *)self, (MediaPlayer *)(a0)); return;
    case Video_anon1_anon1_anon1_CLSID: Video_anon1_anon1_anon1_onPrepared((Video_anon1_anon1_anon1 *)self, (MediaPlayer *)(a0)); return;
    case Video_anon2_anon1_anon1_CLSID: Video_anon2_anon1_anon1_onPrepared((Video_anon2_anon1_anon1 *)self, (MediaPlayer *)(a0)); return;
    case Video_anon6_anon1_anon1_CLSID: Video_anon6_anon1_anon1_onPrepared((Video_anon6_anon1_anon1 *)self, (MediaPlayer *)(a0)); return;
    case XMLBattleAnimationEngine_anon10_CLSID: XMLBattleAnimationEngine_anon10_onPrepared((XMLBattleAnimationEngine_anon10 *)self, (MediaPlayer *)(a0)); return;
    default: break;
    }
}
void j2c_virt_onProgressChanged_3(void *self, SeekBar * a0, int32_t a1, bool a2) {
    switch (self ? *(const int32_t *)self : 0) {
    case SeekBarListener_CLSID: SeekBarListener_onProgressChanged((SeekBarListener *)self, (SeekBar *)(a0), (int32_t)(a1), (bool)(a2)); return;
    case PortMenu_anon6_CLSID: PortMenu_anon6_onProgressChanged((PortMenu_anon6 *)self, (SeekBar *)(a0), (int32_t)(a1), (bool)(a2)); return;
    case XMLBattleAnimationEngine_anon5_CLSID: XMLBattleAnimationEngine_anon5_onProgressChanged((XMLBattleAnimationEngine_anon5 *)self, (SeekBar *)(a0), (int32_t)(a1), (bool)(a2)); return;
    case smap_anon12_CLSID: smap_anon12_onProgressChanged((smap_anon12 *)self, (SeekBar *)(a0), (int32_t)(a1), (bool)(a2)); return;
    default: break;
    }
}
void j2c_virt_onResult_1(void *self, bool a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case OnlineStoreActivity_anon8_CLSID: OnlineStoreActivity_anon8_onResult((OnlineStoreActivity_anon8 *)self, (bool)(a0)); return;
    case OnlineStoreActivity_anon10_CLSID: OnlineStoreActivity_anon10_onResult((OnlineStoreActivity_anon10 *)self, (bool)(a0)); return;
    case OnlineStoreActivity_anon11_anon1_CLSID: OnlineStoreActivity_anon11_anon1_onResult((OnlineStoreActivity_anon11_anon1 *)self, (bool)(a0)); return;
    default: break;
    }
}
void j2c_virt_onRight_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case NavAdapter_CLSID: NavAdapter_onRight((NavAdapter *)self); return;
    case Picker_anon1_CLSID: Picker_anon1_onRight((Picker_anon1 *)self); return;
    case Carousel_anon1_CLSID: Carousel_anon1_onRight((Carousel_anon1 *)self); return;
    case Screen_anon2_CLSID: Screen_anon2_onRight((Screen_anon2 *)self); return;
    default: break;
    }
}
void j2c_virt_onSagaClicked_1(void *self, Saga * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case StoryMode_anon1_anon1_anon1_CLSID: StoryMode_anon1_anon1_anon1_onSagaClicked((StoryMode_anon1_anon1_anon1 *)self, (Saga *)(a0)); return;
    default: break;
    }
}
void j2c_virt_onSeekComplete_1(void *self, MediaPlayer * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case Screen_anon8_CLSID: Screen_anon8_onSeekComplete((Screen_anon8 *)self, (MediaPlayer *)(a0)); return;
    case VideoTexture_anon3_CLSID: VideoTexture_anon3_onSeekComplete((VideoTexture_anon3 *)self, (MediaPlayer *)(a0)); return;
    default: break;
    }
}
void j2c_virt_onSegmentPacked_4(void *self, const char * a0, int32_t a1, const char * a2, int32_t a3) {
    switch (self ? *(const int32_t *)self : 0) {
    case PacBuilder_anon2_CLSID: PacBuilder_anon2_onSegmentPacked((PacBuilder_anon2 *)self, (const char *)(a0), (int32_t)(a1), (const char *)(a2), (int32_t)(a3)); return;
    default: break;
    }
}
bool j2c_virt_onTouch_2(void *self, View * a0, MotionEvent * a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case Config_anon3_CLSID: return (bool)(Config_anon3_onTouch((Config_anon3 *)self, (View *)(a0), (MotionEvent *)(a1)));
    case Carousel_anon7_CLSID: return (bool)(Carousel_anon7_onTouch((Carousel_anon7 *)self, (View *)(a0), (MotionEvent *)(a1)));
    case Video_anon1_anon1_anon2_CLSID: return (bool)(Video_anon1_anon1_anon2_onTouch((Video_anon1_anon1_anon2 *)self, (View *)(a0), (MotionEvent *)(a1)));
    case Video_anon2_anon1_anon2_CLSID: return (bool)(Video_anon2_anon1_anon2_onTouch((Video_anon2_anon1_anon2 *)self, (View *)(a0), (MotionEvent *)(a1)));
    case Video_anon6_anon1_anon2_CLSID: return (bool)(Video_anon6_anon1_anon2_onTouch((Video_anon6_anon1_anon2 *)self, (View *)(a0), (MotionEvent *)(a1)));
    default: break;
    }
    return (bool)0;
}
bool j2c_virt_onTouchEvent_1(void *self, MotionEvent * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case AndroidGLView_CLSID: return (bool)(AndroidGLView_onTouchEvent((AndroidGLView *)self, (MotionEvent *)(a0)));
    case SpotlightView_CLSID: return (bool)(SpotlightView_onTouchEvent((SpotlightView *)self, (MotionEvent *)(a0)));
    case SagaCarouselView_CLSID: return (bool)(SagaCarouselView_onTouchEvent((SagaCarouselView *)self, (MotionEvent *)(a0)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_onUp_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case NavAdapter_CLSID: NavAdapter_onUp((NavAdapter *)self); return;
    case Picker_anon1_CLSID: Picker_anon1_onUp((Picker_anon1 *)self); return;
    case Carousel_anon1_CLSID: NavAdapter_onUp((NavAdapter *)self); return;
    case Screen_anon2_CLSID: Screen_anon2_onUp((Screen_anon2 *)self); return;
    default: break;
    }
}
bool j2c_virt_pack_unpack_5(void *self, GlobalWork * a0, int8_t * a1, int32_t a2, int32_t a3, int32_t a4) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (bool)(TCBMan_2_pack_unpack((TCBMan_2 *)self, (GlobalWork *)(a0), (int8_t *)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4)));
    case TCBManajer_CLSID: return (bool)(TCBManajer_pack_unpack((TCBManajer *)self, (GlobalWork *)(a0), (int8_t *)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4)));
    default: break;
    }
    return (bool)0;
}
void j2c_virt_println_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case Printer_CLSID: Printer_println__0((Printer *)self); return;
    default: break;
    }
}
void j2c_virt_println_1(void *self, const char * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case Printer_CLSID: Printer_println__1((Printer *)self, (const char *)(a0)); return;
    default: break;
    }
}
void j2c_virt_release_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case AlphaDecoder_CLSID: AlphaDecoder_release((AlphaDecoder *)self); return;
    default: break;
    }
}
void j2c_virt_reset_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case ConnectionManajer_CLSID: ConnectionManajer_reset((ConnectionManajer *)self); return;
    case OnlineManajer_CLSID: OnlineManajer_reset((OnlineManajer *)self); return;
    case BufReader_CLSID: BufReader_reset((BufReader *)self); return;
    default: break;
    }
}
void j2c_virt_resumeBGM_1(void *self, GlobalWork * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: TCBMan_2_resumeBGM((TCBMan_2 *)self, (GlobalWork *)(a0)); return;
    case TCBManajer_CLSID: TCBManajer_resumeBGM((TCBManajer *)self, (GlobalWork *)(a0)); return;
    default: break;
    }
}
void j2c_virt_run_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case AlphaDecoder_CLSID: AlphaDecoder_run((AlphaDecoder *)self); return;
    case Compiler_anon1_CLSID: Compiler_anon1_run((Compiler_anon1 *)self); return;
    case ConnectionManajer_CLSID: ConnectionManajer_run((ConnectionManajer *)self); return;
    case OnlineManajer_CLSID: ConnectionManajer_run((ConnectionManajer *)self); return;
    case audioThread_CLSID: audioThread_run((audioThread *)self); return;
    case AutoCardTask_CLSID: AutoCardTask_run((AutoCardTask *)self); return;
    case FrameAnimator_CLSID: FrameAnimator_run((FrameAnimator *)self); return;
    case AcceptThread_CLSID: AcceptThread_run((AcceptThread *)self); return;
    case ConnectThread_CLSID: ConnectThread_run((ConnectThread *)self); return;
    case ConnectedThread_CLSID: ConnectedThread_run((ConnectedThread *)self); return;
    case AndroidData_anon1_CLSID: AndroidData_anon1_run((AndroidData_anon1 *)self); return;
    case AndroidData_anon2_CLSID: AndroidData_anon2_run((AndroidData_anon2 *)self); return;
    case AndroidData_anon2_anon1_CLSID: AndroidData_anon2_anon1_run((AndroidData_anon2_anon1 *)self); return;
    case AndroidGLView_anon1_CLSID: AndroidGLView_anon1_run((AndroidGLView_anon1 *)self); return;
    case CharStore_anon3_CLSID: CharStore_anon3_run((CharStore_anon3 *)self); return;
    case ExtraModes_anon3_CLSID: ExtraModes_anon3_run((ExtraModes_anon3 *)self); return;
    case ExtraModes_anon4_CLSID: ExtraModes_anon4_run((ExtraModes_anon4 *)self); return;
    case ExtraModes_anon5_CLSID: ExtraModes_anon5_run((ExtraModes_anon5 *)self); return;
    case ExtraModes_anon6_CLSID: ExtraModes_anon6_run((ExtraModes_anon6 *)self); return;
    case ExtraModes_anon7_CLSID: ExtraModes_anon7_run((ExtraModes_anon7 *)self); return;
    case ExtraModes_anon8_CLSID: ExtraModes_anon8_run((ExtraModes_anon8 *)self); return;
    case ExtraModes_anon9_CLSID: ExtraModes_anon9_run((ExtraModes_anon9 *)self); return;
    case ExtraModes_anon10_CLSID: ExtraModes_anon10_run((ExtraModes_anon10 *)self); return;
    case ExtraModes_anon11_CLSID: ExtraModes_anon11_run((ExtraModes_anon11 *)self); return;
    case ExtraModes_anon12_CLSID: ExtraModes_anon12_run((ExtraModes_anon12 *)self); return;
    case ExtraModes_anon13_CLSID: ExtraModes_anon13_run((ExtraModes_anon13 *)self); return;
    case ExtraModes_anon14_CLSID: ExtraModes_anon14_run((ExtraModes_anon14 *)self); return;
    case ExtraModes_anon15_CLSID: ExtraModes_anon15_run((ExtraModes_anon15 *)self); return;
    case ExtraModes_anon19_anon1_CLSID: ExtraModes_anon19_anon1_run((ExtraModes_anon19_anon1 *)self); return;
    case ExtraModes_anon19_anon1_anon1_CLSID: ExtraModes_anon19_anon1_anon1_run((ExtraModes_anon19_anon1_anon1 *)self); return;
    case ExtraModes_anon21_CLSID: ExtraModes_anon21_run((ExtraModes_anon21 *)self); return;
    case ExtraModes_anon22_CLSID: ExtraModes_anon22_run((ExtraModes_anon22 *)self); return;
    case ExtraModes_anon23_CLSID: ExtraModes_anon23_run((ExtraModes_anon23 *)self); return;
    case ExtraModes_anon24_CLSID: ExtraModes_anon24_run((ExtraModes_anon24 *)self); return;
    case ExtraModes_anon25_CLSID: ExtraModes_anon25_run((ExtraModes_anon25 *)self); return;
    case ForegroundService_anon1_CLSID: ForegroundService_anon1_run((ForegroundService_anon1 *)self); return;
    case Picker_anon3_CLSID: Picker_anon3_run((Picker_anon3 *)self); return;
    case Picker_anon4_CLSID: Picker_anon4_run((Picker_anon4 *)self); return;
    case Picker_anon5_CLSID: Picker_anon5_run((Picker_anon5 *)self); return;
    case LoadingOverlay_anon1_CLSID: LoadingOverlay_anon1_run((LoadingOverlay_anon1 *)self); return;
    case LoadingOverlay_anon1_anon1_CLSID: LoadingOverlay_anon1_anon1_run((LoadingOverlay_anon1_anon1 *)self); return;
    case LoadingOverlay_anon2_CLSID: LoadingOverlay_anon2_run((LoadingOverlay_anon2 *)self); return;
    case LoadingOverlay_anon3_CLSID: LoadingOverlay_anon3_run((LoadingOverlay_anon3 *)self); return;
    case ImageLoader_anon2_CLSID: ImageLoader_anon2_run((ImageLoader_anon2 *)self); return;
    case ImageLoader_anon2_anon1_CLSID: ImageLoader_anon2_anon1_run((ImageLoader_anon2_anon1 *)self); return;
    case ImageLoader_anon3_CLSID: ImageLoader_anon3_run((ImageLoader_anon3 *)self); return;
    case Overlay_anon3_CLSID: Overlay_anon3_run((Overlay_anon3 *)self); return;
    case MenuKit_anon7_CLSID: MenuKit_anon7_run((MenuKit_anon7 *)self); return;
    case FxView_anon1_CLSID: FxView_anon1_run((FxView_anon1 *)self); return;
    case EqView_anon1_CLSID: EqView_anon1_run((EqView_anon1 *)self); return;
    case MenuStage_anon1_CLSID: MenuStage_anon1_run((MenuStage_anon1 *)self); return;
    case Carousel_anon2_CLSID: Carousel_anon2_run((Carousel_anon2 *)self); return;
    case Carousel_anon3_CLSID: Carousel_anon3_run((Carousel_anon3 *)self); return;
    case Carousel_anon4_CLSID: Carousel_anon4_run((Carousel_anon4 *)self); return;
    case Carousel_anon5_CLSID: Carousel_anon5_run((Carousel_anon5 *)self); return;
    case ModLoader_anon2_CLSID: ModLoader_anon2_run((ModLoader_anon2 *)self); return;
    case Screen_anon1_CLSID: Screen_anon1_run((Screen_anon1 *)self); return;
    case Screen_anon4_CLSID: Screen_anon4_run((Screen_anon4 *)self); return;
    case Screen_anon5_CLSID: Screen_anon5_run((Screen_anon5 *)self); return;
    case Screen_anon6_CLSID: Screen_anon6_run((Screen_anon6 *)self); return;
    case MusicPlayerActivity_anon1_CLSID: MusicPlayerActivity_anon1_run((MusicPlayerActivity_anon1 *)self); return;
    case NewsData_anon1_CLSID: NewsData_anon1_run((NewsData_anon1 *)self); return;
    case OnlineLobbyClient_anon1_CLSID: OnlineLobbyClient_anon1_run((OnlineLobbyClient_anon1 *)self); return;
    case OnlineLobbyClient_anon2_CLSID: OnlineLobbyClient_anon2_run((OnlineLobbyClient_anon2 *)self); return;
    case OnlineLobbyClient_anon3_CLSID: OnlineLobbyClient_anon3_run((OnlineLobbyClient_anon3 *)self); return;
    case OnlineLobbyClient_anon4_CLSID: OnlineLobbyClient_anon4_run((OnlineLobbyClient_anon4 *)self); return;
    case OnlineLobbyClient_anon5_CLSID: OnlineLobbyClient_anon5_run((OnlineLobbyClient_anon5 *)self); return;
    case OnlineLobbyClient_anon6_CLSID: OnlineLobbyClient_anon6_run((OnlineLobbyClient_anon6 *)self); return;
    case OnlineLobbyClient_anon7_CLSID: OnlineLobbyClient_anon7_run((OnlineLobbyClient_anon7 *)self); return;
    case OnlineLobbyClient_anon8_CLSID: OnlineLobbyClient_anon8_run((OnlineLobbyClient_anon8 *)self); return;
    case OnlineLobbyClient_anon9_CLSID: OnlineLobbyClient_anon9_run((OnlineLobbyClient_anon9 *)self); return;
    case OnlineLobbyClient_anon10_CLSID: OnlineLobbyClient_anon10_run((OnlineLobbyClient_anon10 *)self); return;
    case OnlineLobbyClient_anon11_CLSID: OnlineLobbyClient_anon11_run((OnlineLobbyClient_anon11 *)self); return;
    case OnlineManajer_anon1_CLSID: OnlineManajer_anon1_run((OnlineManajer_anon1 *)self); return;
    case OnlineSearch_anon1_CLSID: OnlineSearch_anon1_run((OnlineSearch_anon1 *)self); return;
    case OnlineSearch_anon2_CLSID: OnlineSearch_anon2_run((OnlineSearch_anon2 *)self); return;
    case OnlineSearch_anon3_CLSID: OnlineSearch_anon3_run((OnlineSearch_anon3 *)self); return;
    case OnlineSearch_anon8_CLSID: OnlineSearch_anon8_run((OnlineSearch_anon8 *)self); return;
    case OnlineSearch_anon9_CLSID: OnlineSearch_anon9_run((OnlineSearch_anon9 *)self); return;
    case OnlineSearch_anon9_anon1_CLSID: OnlineSearch_anon9_anon1_run((OnlineSearch_anon9_anon1 *)self); return;
    case OnlineSearch_anon10_CLSID: OnlineSearch_anon10_run((OnlineSearch_anon10 *)self); return;
    case OnlineSearch_anon10_anon1_CLSID: OnlineSearch_anon10_anon1_run((OnlineSearch_anon10_anon1 *)self); return;
    case OnlineStore_anon1_CLSID: OnlineStore_anon1_run((OnlineStore_anon1 *)self); return;
    case OnlineStore_anon2_CLSID: OnlineStore_anon2_run((OnlineStore_anon2 *)self); return;
    case OnlineStore_anon3_CLSID: OnlineStore_anon3_run((OnlineStore_anon3 *)self); return;
    case OnlineStore_anon4_CLSID: OnlineStore_anon4_run((OnlineStore_anon4 *)self); return;
    case OnlineStore_anon5_CLSID: OnlineStore_anon5_run((OnlineStore_anon5 *)self); return;
    case OnlineStore_anon7_CLSID: OnlineStore_anon7_run((OnlineStore_anon7 *)self); return;
    case OnlineStore_anon8_CLSID: OnlineStore_anon8_run((OnlineStore_anon8 *)self); return;
    case OnlineStore_anon9_CLSID: OnlineStore_anon9_run((OnlineStore_anon9 *)self); return;
    case OnlineStore_anon10_CLSID: OnlineStore_anon10_run((OnlineStore_anon10 *)self); return;
    case OnlineStore_anon11_CLSID: OnlineStore_anon11_run((OnlineStore_anon11 *)self); return;
    case OnlineStoreActivity_anon2_CLSID: OnlineStoreActivity_anon2_run((OnlineStoreActivity_anon2 *)self); return;
    case OnlineStoreActivity_anon2_anon1_CLSID: OnlineStoreActivity_anon2_anon1_run((OnlineStoreActivity_anon2_anon1 *)self); return;
    case OnlineStoreActivity_anon5_CLSID: OnlineStoreActivity_anon5_run((OnlineStoreActivity_anon5 *)self); return;
    case OnlineStoreActivity_anon5_anon1_CLSID: OnlineStoreActivity_anon5_anon1_run((OnlineStoreActivity_anon5_anon1 *)self); return;
    case OnlineStoreActivity_anon6_CLSID: OnlineStoreActivity_anon6_run((OnlineStoreActivity_anon6 *)self); return;
    case OnlineStoreActivity_anon6_anon1_CLSID: OnlineStoreActivity_anon6_anon1_run((OnlineStoreActivity_anon6_anon1 *)self); return;
    case OnlineStoreActivity_anon6_anon1_anon1_CLSID: OnlineStoreActivity_anon6_anon1_anon1_run((OnlineStoreActivity_anon6_anon1_anon1 *)self); return;
    case OnlineStoreActivity_anon7_CLSID: OnlineStoreActivity_anon7_run((OnlineStoreActivity_anon7 *)self); return;
    case OnlineStoreActivity_anon7_anon1_CLSID: OnlineStoreActivity_anon7_anon1_run((OnlineStoreActivity_anon7_anon1 *)self); return;
    case OnlineStoreActivity_anon9_CLSID: OnlineStoreActivity_anon9_run((OnlineStoreActivity_anon9 *)self); return;
    case OnlineStoreActivity_anon11_CLSID: OnlineStoreActivity_anon11_run((OnlineStoreActivity_anon11 *)self); return;
    case OnlineStoreActivity_anon12_CLSID: OnlineStoreActivity_anon12_run((OnlineStoreActivity_anon12 *)self); return;
    case Palette_anon1_CLSID: Palette_anon1_run((Palette_anon1 *)self); return;
    case PortMenu_anon1_CLSID: PortMenu_anon1_run((PortMenu_anon1 *)self); return;
    case PortMenu_anon2_CLSID: PortMenu_anon2_run((PortMenu_anon2 *)self); return;
    case PortMenu_anon3_CLSID: PortMenu_anon3_run((PortMenu_anon3 *)self); return;
    case PortMenu_anon5_CLSID: PortMenu_anon5_run((PortMenu_anon5 *)self); return;
    case PortMenu_anon7_CLSID: PortMenu_anon7_run((PortMenu_anon7 *)self); return;
    case PortMenu_anon9_CLSID: PortMenu_anon9_run((PortMenu_anon9 *)self); return;
    case PortMenu_anon10_CLSID: PortMenu_anon10_run((PortMenu_anon10 *)self); return;
    case PortMenu_anon12_CLSID: PortMenu_anon12_run((PortMenu_anon12 *)self); return;
    case PortMenu_anon13_CLSID: PortMenu_anon13_run((PortMenu_anon13 *)self); return;
    case PortMenu_anon14_CLSID: PortMenu_anon14_run((PortMenu_anon14 *)self); return;
    case PortMenu_anon15_CLSID: PortMenu_anon15_run((PortMenu_anon15 *)self); return;
    case PreBattle_anon1_CLSID: PreBattle_anon1_run((PreBattle_anon1 *)self); return;
    case SoundEffect_anon1_CLSID: SoundEffect_anon1_run((SoundEffect_anon1 *)self); return;
    case SoundEffect_anon2_CLSID: SoundEffect_anon2_run((SoundEffect_anon2 *)self); return;
    case SoundEffect_anon2_anon1_CLSID: SoundEffect_anon2_anon1_run((SoundEffect_anon2_anon1 *)self); return;
    case SoundEffect_anon4_CLSID: SoundEffect_anon4_run((SoundEffect_anon4 *)self); return;
    case TeamMode_anon1_CLSID: TeamMode_anon1_run((TeamMode_anon1 *)self); return;
    case TeamMode_anon2_CLSID: TeamMode_anon2_run((TeamMode_anon2 *)self); return;
    case TeamMode_anon3_CLSID: TeamMode_anon3_run((TeamMode_anon3 *)self); return;
    case Utility_anon1_CLSID: Utility_anon1_run((Utility_anon1 *)self); return;
    case Utility_anon2_CLSID: Utility_anon2_run((Utility_anon2 *)self); return;
    case Video_anon1_CLSID: Video_anon1_run((Video_anon1 *)self); return;
    case Video_anon1_anon1_CLSID: Video_anon1_anon1_run((Video_anon1_anon1 *)self); return;
    case Video_anon2_CLSID: Video_anon2_run((Video_anon2 *)self); return;
    case Video_anon2_anon1_CLSID: Video_anon2_anon1_run((Video_anon2_anon1 *)self); return;
    case Video_anon3_CLSID: Video_anon3_run((Video_anon3 *)self); return;
    case Video_anon3_anon1_CLSID: Video_anon3_anon1_run((Video_anon3_anon1 *)self); return;
    case Video_anon4_CLSID: Video_anon4_run((Video_anon4 *)self); return;
    case Video_anon4_anon1_CLSID: Video_anon4_anon1_run((Video_anon4_anon1 *)self); return;
    case Video_anon5_CLSID: Video_anon5_run((Video_anon5 *)self); return;
    case Video_anon5_anon1_CLSID: Video_anon5_anon1_run((Video_anon5_anon1 *)self); return;
    case Video_anon6_CLSID: Video_anon6_run((Video_anon6 *)self); return;
    case Video_anon6_anon1_CLSID: Video_anon6_anon1_run((Video_anon6_anon1 *)self); return;
    case Video_anon7_CLSID: Video_anon7_run((Video_anon7 *)self); return;
    case WifiSearch_anon5_anon1_CLSID: WifiSearch_anon5_anon1_run((WifiSearch_anon5_anon1 *)self); return;
    case WifiSearch_anon5_anon1_anon1_CLSID: WifiSearch_anon5_anon1_anon1_run((WifiSearch_anon5_anon1_anon1 *)self); return;
    case WifiSearch_anon12_CLSID: WifiSearch_anon12_run((WifiSearch_anon12 *)self); return;
    case XMLBattleAnimationEngine_anon1_CLSID: XMLBattleAnimationEngine_anon1_run((XMLBattleAnimationEngine_anon1 *)self); return;
    case XMLBattleAnimationEngine_anon1_anon1_CLSID: XMLBattleAnimationEngine_anon1_anon1_run((XMLBattleAnimationEngine_anon1_anon1 *)self); return;
    case XMLBattleAnimationEngine_anon2_CLSID: XMLBattleAnimationEngine_anon2_run((XMLBattleAnimationEngine_anon2 *)self); return;
    case XMLBattleAnimationEngine_anon4_CLSID: XMLBattleAnimationEngine_anon4_run((XMLBattleAnimationEngine_anon4 *)self); return;
    case XMLBattleAnimationEngine_anon6_CLSID: XMLBattleAnimationEngine_anon6_run((XMLBattleAnimationEngine_anon6 *)self); return;
    case XMLBattleAnimationEngine_anon7_CLSID: XMLBattleAnimationEngine_anon7_run((XMLBattleAnimationEngine_anon7 *)self); return;
    case XMLBattleAnimationEngine_anon7_anon1_CLSID: XMLBattleAnimationEngine_anon7_anon1_run((XMLBattleAnimationEngine_anon7_anon1 *)self); return;
    case XMLBattleAnimationEngine_anon8_CLSID: XMLBattleAnimationEngine_anon8_run((XMLBattleAnimationEngine_anon8 *)self); return;
    case XMLBattleAnimationEngine_anon9_CLSID: XMLBattleAnimationEngine_anon9_run((XMLBattleAnimationEngine_anon9 *)self); return;
    case XMLBattleAnimationEngine_anon9_anon1_anon1_CLSID: XMLBattleAnimationEngine_anon9_anon1_anon1_run((XMLBattleAnimationEngine_anon9_anon1_anon1 *)self); return;
    case slot_anon1_CLSID: slot_anon1_run((slot_anon1 *)self); return;
    case smap_anon2_anon1_CLSID: smap_anon2_anon1_run((smap_anon2_anon1 *)self); return;
    case smap_anon2_anon1_anon1_CLSID: smap_anon2_anon1_anon1_run((smap_anon2_anon1_anon1 *)self); return;
    case smap_anon3_anon1_CLSID: smap_anon3_anon1_run((smap_anon3_anon1 *)self); return;
    case smap_anon3_anon1_anon1_CLSID: smap_anon3_anon1_anon1_run((smap_anon3_anon1_anon1 *)self); return;
    case smap_anon4_anon1_CLSID: smap_anon4_anon1_run((smap_anon4_anon1 *)self); return;
    case smap_anon4_anon1_anon1_CLSID: smap_anon4_anon1_anon1_run((smap_anon4_anon1_anon1 *)self); return;
    case smap_anon5_anon1_CLSID: smap_anon5_anon1_run((smap_anon5_anon1 *)self); return;
    case smap_anon5_anon1_anon1_CLSID: smap_anon5_anon1_anon1_run((smap_anon5_anon1_anon1 *)self); return;
    case smap_anon6_anon1_CLSID: smap_anon6_anon1_run((smap_anon6_anon1 *)self); return;
    case smap_anon6_anon1_anon1_CLSID: smap_anon6_anon1_anon1_run((smap_anon6_anon1_anon1 *)self); return;
    case smap_anon7_anon1_CLSID: smap_anon7_anon1_run((smap_anon7_anon1 *)self); return;
    case smap_anon7_anon1_anon1_CLSID: smap_anon7_anon1_anon1_run((smap_anon7_anon1_anon1 *)self); return;
    case smap_anon8_anon1_CLSID: smap_anon8_anon1_run((smap_anon8_anon1 *)self); return;
    case smap_anon8_anon1_anon1_CLSID: smap_anon8_anon1_anon1_run((smap_anon8_anon1_anon1 *)self); return;
    case smap_anon9_anon1_CLSID: smap_anon9_anon1_run((smap_anon9_anon1 *)self); return;
    case smap_anon9_anon1_anon1_CLSID: smap_anon9_anon1_anon1_run((smap_anon9_anon1_anon1 *)self); return;
    case smap_anon10_anon1_CLSID: smap_anon10_anon1_run((smap_anon10_anon1 *)self); return;
    case smap_anon10_anon1_anon1_CLSID: smap_anon10_anon1_anon1_run((smap_anon10_anon1_anon1 *)self); return;
    case smap_anon11_anon1_CLSID: smap_anon11_anon1_run((smap_anon11_anon1 *)self); return;
    case smap_anon11_anon1_anon1_CLSID: smap_anon11_anon1_anon1_run((smap_anon11_anon1_anon1 *)self); return;
    case smap_anon13_anon1_CLSID: smap_anon13_anon1_run((smap_anon13_anon1 *)self); return;
    case smap_anon13_anon1_anon1_CLSID: smap_anon13_anon1_anon1_run((smap_anon13_anon1_anon1 *)self); return;
    case smap_anon14_anon1_CLSID: smap_anon14_anon1_run((smap_anon14_anon1 *)self); return;
    case smap_anon14_anon1_anon1_CLSID: smap_anon14_anon1_anon1_run((smap_anon14_anon1_anon1 *)self); return;
    case smap_anon15_anon1_CLSID: smap_anon15_anon1_run((smap_anon15_anon1 *)self); return;
    case smap_anon15_anon1_anon1_CLSID: smap_anon15_anon1_anon1_run((smap_anon15_anon1_anon1 *)self); return;
    case smap_anon16_anon1_CLSID: smap_anon16_anon1_run((smap_anon16_anon1 *)self); return;
    case smap_anon16_anon1_anon1_CLSID: smap_anon16_anon1_anon1_run((smap_anon16_anon1_anon1 *)self); return;
    case smap_anon17_anon1_CLSID: smap_anon17_anon1_run((smap_anon17_anon1 *)self); return;
    case smap_anon17_anon1_anon1_CLSID: smap_anon17_anon1_anon1_run((smap_anon17_anon1_anon1 *)self); return;
    case smap_anon18_anon1_CLSID: smap_anon18_anon1_run((smap_anon18_anon1 *)self); return;
    case smap_anon18_anon1_anon1_CLSID: smap_anon18_anon1_anon1_run((smap_anon18_anon1_anon1 *)self); return;
    case StoryMode_anon1_CLSID: StoryMode_anon1_run((StoryMode_anon1 *)self); return;
    case StoryMode_anon1_anon1_CLSID: StoryMode_anon1_anon1_run((StoryMode_anon1_anon1 *)self); return;
    case StoryMode_anon4_CLSID: StoryMode_anon4_run((StoryMode_anon4 *)self); return;
    case StoryMode_anon5_CLSID: StoryMode_anon5_run((StoryMode_anon5 *)self); return;
    case StoryMode_anon5_anon1_CLSID: StoryMode_anon5_anon1_run((StoryMode_anon5_anon1 *)self); return;
    case TalkingTextPlayer_anon3_CLSID: TalkingTextPlayer_anon3_run((TalkingTextPlayer_anon3 *)self); return;
    case BluetoothController_anon1_CLSID: BluetoothController_anon1_run((BluetoothController_anon1 *)self); return;
    case BluetoothController_anon2_CLSID: BluetoothController_anon2_run((BluetoothController_anon2 *)self); return;
    case BluetoothController_anon3_CLSID: BluetoothController_anon3_run((BluetoothController_anon3 *)self); return;
    case BluetoothController_anon4_CLSID: BluetoothController_anon4_run((BluetoothController_anon4 *)self); return;
    case ConnectedThread_anon1_CLSID: ConnectedThread_anon1_run((ConnectedThread_anon1 *)self); return;
    case ConnectedThread_anon2_CLSID: ConnectedThread_anon2_run((ConnectedThread_anon2 *)self); return;
    case MainActivity_anon6_CLSID: MainActivity_anon6_run((MainActivity_anon6 *)self); return;
    case MainActivity_anon6_anon1_CLSID: MainActivity_anon6_anon1_run((MainActivity_anon6_anon1 *)self); return;
    default: break;
    }
}
void j2c_virt_setData_1(void *self, int8_t * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case ConnectionManajer_CLSID: ConnectionManajer_setData__0((ConnectionManajer *)self, (int8_t *)(a0)); return;
    case OnlineManajer_CLSID: OnlineManajer_setData((OnlineManajer *)self, (int8_t *)(a0)); return;
    case audioThread_CLSID: audioThread_setData((audioThread *)self, (int32_t)(intptr_t)(a0)); return;
    default: break;
    }
}
void j2c_virt_setSocket_2_BluetoothSocket_boolean(void *self, BluetoothSocket * a0, bool a1) {
    switch (self ? *(const int32_t *)self : 0) {
    case ConnectionManajer_CLSID: ConnectionManajer_setSocket((ConnectionManajer *)self, (BluetoothSocket *)(a0), (bool)(a1)); return;
    case OnlineManajer_CLSID: OnlineManajer_setSocket__0((OnlineManajer *)self, (BluetoothSocket *)(a0), (bool)(a1)); return;
    default: break;
    }
}
void j2c_virt_setTime_1(void *self, int32_t a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case MptInstance_CLSID: MptInstance_setTime((MptInstance *)self, (int32_t)(a0)); return;
    case MptInstance_2_CLSID: MptInstance_2_setTime((MptInstance_2 *)self, (int32_t)(a0)); return;
    default: break;
    }
}
int64_t j2c_virt_sqrt2_1(void *self, int64_t a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case TCBMan_2_CLSID: return (int64_t)(TCBMan_2_sqrt2((TCBMan_2 *)self, (int64_t)(a0)));
    case TCBManajer_CLSID: return (int64_t)(TCBManajer_sqrt2((TCBManajer *)self, (int64_t)(a0)));
    default: break;
    }
    return (int64_t)0;
}
bool j2c_virt_start_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case AlphaDecoder_CLSID: return (bool)(AlphaDecoder_start((AlphaDecoder *)self));
    case OnlineManajer_CLSID: OnlineManajer_start((OnlineManajer *)self); return (bool)0;
    case FrameAnimator_CLSID: FrameAnimator_start((FrameAnimator *)self); return (bool)0;
    default: break;
    }
    return (bool)0;
}
void j2c_virt_stop_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case Backdrop_CLSID: Backdrop_stop((Backdrop *)self); return;
    case FrameAnimator_CLSID: FrameAnimator_stop((FrameAnimator *)self); return;
    default: break;
    }
}
void j2c_virt_suspendBGM_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case AndroidGLRender_CLSID: AndroidGLRender_suspendBGM((AndroidGLRender *)self); return;
    case TCBMan_2_CLSID: TCBMan_2_suspendBGM((TCBMan_2 *)self); return;
    case TCBManajer_CLSID: TCBManajer_suspendBGM((TCBManajer *)self); return;
    default: break;
    }
}
const char * j2c_virt_toString_0(void *self) {
    switch (self ? *(const int32_t *)self : 0) {
    case Form_CLSID: return (const char *)(Form_toString((Form *)self));
    case Result_CLSID: return (const char *)(Result_toString((Result *)self));
    case TCB_CLSID: return (const char *)(TCB_toString((TCB *)self));
    case CompileError_CLSID: return (const char *)(CompileError_toString((CompileError *)self));
    default: break;
    }
    return (const char *)0;
}
void j2c_virt_write_1(void *self, int8_t * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case BluetoothController_CLSID: BluetoothController_write((BluetoothController *)self, (int8_t *)(a0)); return;
    case ConnectedThread_CLSID: ConnectedThread_write((ConnectedThread *)self, (int8_t *)(a0)); return;
    default: break;
    }
}
void j2c_virt_writeByte_1(void *self, int32_t a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case BinWriter_CLSID: BinWriter_writeByte((BinWriter *)self, (int32_t)(a0)); return;
    case BinWriter_2_CLSID: BinWriter_2_writeByte((BinWriter_2 *)self, (int32_t)(a0)); return;
    case DacWriterCore_anon1_CLSID: DacWriterCore_anon1_writeByte((DacWriterCore_anon1 *)self, (int32_t)(a0)); return;
    default: break;
    }
}
void j2c_virt_writeShortLE_1(void *self, int32_t a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case BinWriter_CLSID: BinWriter_writeShortLE((BinWriter *)self, (int32_t)(a0)); return;
    case BinWriter_2_CLSID: BinWriter_2_writeShortLE((BinWriter_2 *)self, (int32_t)(a0)); return;
    case DacWriterCore_anon1_CLSID: DacWriterCore_anon1_writeShortLE((DacWriterCore_anon1 *)self, (int32_t)(a0)); return;
    default: break;
    }
}
void j2c_virt_writeTo_1(void *self, OutputStream * a0) {
    switch (self ? *(const int32_t *)self : 0) {
    case BufReader_CLSID: BufReader_writeTo((BufReader *)self, (OutputStream *)(a0)); return;
    default: break;
    }
}
void j2c_tramp_AnimatorUpdateListener_onAnimationUpdate_1(ValueAnimator * c0, void *user) { j2c_virt_onAnimationUpdate_1(user, (ValueAnimator *)(c0)); }
void j2c_tramp_DialogClickCb_onClick_2(Dialog * c0, int c1, void *user) { j2c_virt_onClick_2(user, (DialogInterface *)(c0), (int32_t)(c1)); }
bool j2c_tramp_MediaPlayer_ErrorListener_onError_3(MediaPlayer * c0, int c1, int c2, void *user) { return (bool)(j2c_virt_onError_3(user, (MediaPlayer *)(c0), (int32_t)(c1), (int32_t)(c2))); }
void j2c_tramp_MediaPlayer_Listener_onCompletion_1(MediaPlayer * c0, void *user) { j2c_virt_onCompletion_1(user, (MediaPlayer *)(c0)); }
void j2c_tramp_MediaPlayer_Listener_onPrepared_1(MediaPlayer * c0, void *user) { j2c_virt_onPrepared_1(user, (MediaPlayer *)(c0)); }
void j2c_tramp_MediaPlayer_Listener_onSeekComplete_1(MediaPlayer * c0, void *user) { j2c_virt_onSeekComplete_1(user, (MediaPlayer *)(c0)); }
void j2c_tramp_OnClickCb_onClick_1(View * c0, void *user) { j2c_virt_onClick_1(user, (View *)(c0)); }
bool j2c_tramp_OnDialogKeyCb_onKey_3(Dialog * c0, int c1, const KeyEvent * c2, void *user) { return (bool)(j2c_virt_onKey_3(user, (DialogInterface *)(c0), (int32_t)(c1), (KeyEvent *)(c2))); }
void j2c_tramp_OnItemClickCb_onItemClick_3(View * c0, View * c1, int c2, void *user) { j2c_virt_onItemClick_4(user, (AdapterView *)(c0), (View *)(c1), (int32_t)(c2), (int64_t)(c2)); }
void j2c_tramp_OnSeekBarChangeCb_onProgressChanged_3(View * c0, int c1, bool c2, void *user) { j2c_virt_onProgressChanged_3(user, (SeekBar *)(c0), (int32_t)(c1), (bool)(c2)); }
bool j2c_tramp_OnViewKeyCb_onKey_3(View * c0, int c1, const KeyEvent * c2, void *user) { return (bool)(j2c_virt_onKey_3(user, (DialogInterface *)(c0), (int32_t)(c1), (KeyEvent *)(c2))); }
bool j2c_tramp_OnViewTouchCb_onTouch_2(View * c0, const MotionEvent * c1, void *user) { return (bool)(j2c_virt_onTouch_2(user, (View *)(c0), (MotionEvent *)(c1))); }
void j2c_tramp_Runnable_run_0(void *user) { j2c_virt_run_0(user); }
void j2c_tramp_Task_run_0(void *user) { j2c_virt_run_0(user); }
