void TCBManajer_PlaySE(TCBManajer *self, GlobalWork * var1, int32_t var2) {
    if ((TCBManajer_iReqSEBuf == NULL) || (TCBManajer_iReqSECount <= 0)) {
        return;
    }
    if ((TCBManajer_iReqSECount > 5)) {
        (TCBManajer_iReqSECount = 5);
    }
    if ((TCBManajer_iReqSECount > 0)) {
        {
        int32_t var4 = TCBManajer_iReqSEBuf[0];
        for ((var2 = 0); (var2 < 4); (++var2)) {
            {
            (TCBManajer_iReqSEBuf[var2] = TCBManajer_iReqSEBuf[(var2 + 1)]);
            }
        }
        (--TCBManajer_iReqSECount);
        (TCBManajer_iReqSEBuf[4] = (-1));
        TCBManajer_PlaySE2(self, var1, var4);
        }
    }
}
