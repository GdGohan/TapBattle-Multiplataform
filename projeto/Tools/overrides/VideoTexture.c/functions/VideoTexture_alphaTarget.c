int64_t VideoTexture_alphaTarget(VideoTexture *self, AlphaDecoder * a, int64_t posUs) {
    int64_t target = J2C_maxL(0LL, self->colorOrd);
    int32_t cnt = AlphaDecoder_frameCount(a);
    if ((cnt > 1)) {
        {
        int32_t posIdx = AlphaDecoder_indexAt(a, posUs);
        int32_t diff = (posIdx - ((int32_t)((target % cnt))));
        if ((diff > (cnt / 2))) {
            (diff -= cnt);
        } else if ((diff < ((-cnt) / 2))) {
            (diff += cnt);
        }
        if ((diff < self->stDmin)) {
            (self->stDmin = diff);
        }
        if ((diff > self->stDmax)) {
            (self->stDmax = diff);
        }
        if ((self->ordLogLeft > 0)) {
            {
            (self->ordLogLeft--);
            VideoLog_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->targetTexId))), " sync: ord="), Str_valueOfL((int64_t)(self->colorOrd))), " idxPos="), Str_valueOfI((int32_t)(posIdx))), " dif="), Str_valueOfI((int32_t)(diff))));
            }
        }
        (self->ordDiffs[(self->ordDn++)] = diff);
        if ((self->ordDn == J2C_ALEN(self->ordDiffs))) {
            {
            (self->ordDn = 0);
            int32_t * c = J2C_arrcopyOf(self->ordDiffs, (int32_t)J2C_ALEN(self->ordDiffs), sizeof(*(self->ordDiffs)));
            J2C_sortPrim(c, 'i');
            int32_t med = c[(J2C_ALEN(c) / 2)];
            if ((J2C_absI(med) >= 2)) {
                {
                (self->colorOrd = J2C_maxL(0LL, (self->colorOrd + med)));
                (target = J2C_maxL(0LL, self->colorOrd));
                VideoLog_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->targetTexId))), " ressincroniza alpha: "), ((med > 0) ? "+" : "")), Str_valueOfI((int32_t)(med))), " frames"));
                }
            }
            }
        }
        }
    }
    return target;
}
