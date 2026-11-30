void ImageDecoder_saveAllFrames(APNG * apng, File * outputDir) {
    if ((apng->ihdrChunk == NULL)) {
        /* throw J2C_TODO("new de classe externa", "IllegalStateException") */
    }
    if ((!File_exists(outputDir))) {
        File_mkdirs(outputDir);
    }
    int32_t i = 0;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(apng->frames2); j2c_iNone++) {
        APNGFrame * frame = (APNGFrame *)J2CList_get(apng->frames2, j2c_iNone);
        {
        int8_t * png = ImageDecoder_buildFramePNG__0(apng, frame);
        File * out = File_new2(outputDir, J2C_concat(J2C_concat("frame_", Str_valueOfI((int32_t)(i))), ".png"));
        FileOutputStream * fos = FileOutputStream_new(out);
        OutputStream_writeArray(&fos->out, (const uint8_t *)png);
        FileOutputStream_close(fos);
        (i++);
        }
    }
}
