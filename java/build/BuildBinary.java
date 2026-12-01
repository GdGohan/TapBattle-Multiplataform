package com.gdgohan.tapbattle.apk.build;

import java.io.*;
import com.ibm.icu.text.CharsetDetector;
import com.ibm.icu.text.CharsetMatch;
import java.util.List;
import com.zue.gd.util.*;

public class BuildBinary {

    public static byte[] buildSprBinFromTxtBytes(byte[] txtBytes) throws IOException {
        try {
            return null;
            //return SprBuilder.buildBinFromText(decodeTxt(txtBytes));
        } catch (Exception e) {
            return null;
        }
    }
    
    public static byte[] buildBinFromTxtBytes(byte[] txtBytes) throws IOException {
        try {
            return null;
            //return BinBuilder.build(decodeTxt(txtBytes));
        } catch (Exception e) {
            return null;
        }
    }
    
    public static byte[] buildCnvFromTxtBytes(byte[] txtBytes, boolean isChar) throws IOException {
        try {
            return null;
            //return CnvBuilder.build(decodeTxt(txtBytes), isChar);
        } catch (Exception e) {
            return null;
        }
    }
    
    public static byte[] buildDacFromTxtBytes(byte[] txtBytes) throws Exception {
        try {
            return null;
            /*ByteArrayInputStream dumpStream = new ByteArrayInputStream(txtBytes);
            int anoCount = DacBuilder.descobrirAnoCount(decodeTxt(txtBytes));
            if (anoCount <= 0) throw new Exception("The ANO count could not be detected in the dump.");
            DacBuilder rb = new DacBuilder(anoCount);
            DacBuilder.DacParser parser = new DacBuilder.DacParser(dumpStream, anoCount);
            rb = parser.parse();
            return rb.build();*/
        } catch (Exception e) {
            return null;
        }
    }
    
    public static byte[] buildBinFromTxtSpecial(byte[] txtBytes, String name) throws Exception {
        return null;
        // gamedata → BIN disfarçado de DAC
        /*if (name.contains("gamedata")) {
            return BinBuilder.build(decodeTxt(txtBytes));
        }

        // text00 → formato próprio
        if (name.contains("text00")) {
            return Text00Builder.build(decodeTxt(txtBytes));
        }
        throw new IllegalArgumentException("TXT format not supported: " + name);*/
    }

    public static byte[] readAllBytes(InputStream is) throws IOException {
        ByteArrayOutputStream baos = new ByteArrayOutputStream();
        byte[] buf = new byte[8192];
        int r;
        while ((r = is.read(buf)) != -1) {
            baos.write(buf, 0, r);
        }
        return baos.toByteArray();
    }
    
    public static String decodeTxt(byte[] data) {
        CharsetDetector detector = new CharsetDetector();
        detector.setText(data);
        CharsetMatch match = detector.detect();
        String txt;
        try {
            txt = match.getString();
            return txt;
        } catch (Exception e) {
            try {
                return new String(data, "UTF-8");
            } catch (Exception e2) {
                return "";
            }
        }
    }
}
