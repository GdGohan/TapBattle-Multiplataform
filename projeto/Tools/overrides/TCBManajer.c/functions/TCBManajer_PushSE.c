void TCBManajer_PushSE(TCBManajer *self, GlobalWork * var1, int32_t var2) {
    if (TCBManajer_iReqSEBuf == NULL) {
        (TCBManajer_iReqSENo = (-1));
        return;
    }
    if ((TCBManajer_iReqSECount < 0)) {
        (TCBManajer_iReqSECount = 0);
    }
    if ((TCBManajer_iReqSECount < 4)) {
        {
        (TCBManajer_iReqSEBuf[TCBManajer_iReqSECount] = TCBManajer_iReqSENo);
        (++TCBManajer_iReqSECount);
        }
    }
    (TCBManajer_iReqSENo = (-1));
}
