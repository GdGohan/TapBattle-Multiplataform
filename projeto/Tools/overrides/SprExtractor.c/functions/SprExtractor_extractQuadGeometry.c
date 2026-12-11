/* corrigido: Math.hypot/Math.toDegrees trocados por hypot/atan2 da libc (como o Java). */
double * SprExtractor_extractQuadGeometry(int16_t * vt, double prevRot) {
    double p0x = vt[0];
    double p0y = vt[1];
    double p1x = vt[2];
    double p1y = vt[3];
    double p2x = vt[4];
    double p2y = vt[5];
    double p3x = vt[6];
    double p3y = vt[7];
    double * bestResult = NULL;
    double bestScore = Double_MAX_VALUE;
    for (int32_t flipX = 0; (flipX <= 1); (flipX++)) {
        {
        for (int32_t flipY = 0; (flipY <= 1); (flipY++)) {
            {
            double * q = J2C_ARRLIT(double, 8, p0x, p0y, p1x, p1y, p2x, p2y, p3x, p3y);
            if ((flipX == 1)) {
                {
                (q = J2C_ARRLIT(double, 8, q[6], q[7], q[4], q[5], q[2], q[3], q[0], q[1]));
                }
            }
            if ((flipY == 1)) {
                {
                (q = J2C_ARRLIT(double, 8, q[2], q[3], q[0], q[1], q[6], q[7], q[4], q[5]));
                }
            }
            double cx = ((((q[0] + q[2]) + q[4]) + q[6]) / 4.0);
            double cy = ((((q[1] + q[3]) + q[5]) + q[7]) / 4.0);
            double h = hypot(q[2] - q[0], q[3] - q[1]);
            double w = hypot(q[4] - q[2], q[5] - q[3]);
            double baseAngle = atan2(-h / 2.0, -w / 2.0) * (180.0 / M_PI);
            double measuredAngle = atan2(q[1] - cy, q[0] - cx) * (180.0 / M_PI);
            double rot = (measuredAngle - baseAngle);
            (rot = fmod((fmod(rot, 360) + 360), 360));
            double score;
            if (J2C_isNaN(prevRot)) {
                {
                (score = SprExtractor_angleDiff(rot, 0));
                }
            } else {
                {
                (score = SprExtractor_angleDiff(rot, prevRot));
                }
            }
            if ((score < bestScore)) {
                {
                (bestScore = score);
                double x = (cx - (w / 2.0));
                double y = (cy - (h / 2.0));
                (bestResult = J2C_ARRLIT(double, 7, x, y, w, h, rot, flipX, flipY));
                }
            }
            }
        }
        }
    }
    return bestResult;
}
