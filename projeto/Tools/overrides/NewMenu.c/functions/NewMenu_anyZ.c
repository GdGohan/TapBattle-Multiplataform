/* for (Rec r : map.values()) if (r.p.pvisible && r.p.z != 0) -> true */
static bool NewMenu_anyZ(J2CMap * m) {
    if (m == NULL) {
        return false;
    }
    for (int32_t i = 0; i < m->cap; i++) {
        if (m->e[i].used && m->e[i].v != NULL) {
            Rec * r = (Rec *)m->e[i].v;
            if (r->p != NULL && r->p->pvisible && r->p->z != 0) {
                return true;
            }
        }
    }
    return false;
}
