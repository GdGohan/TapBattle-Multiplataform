package com.gdgohan.tapbattle.apk;

import java.lang.reflect.Field;
import java.util.HashMap;

public class ResourceMiner {
    /*private static ResourceMiner miner = null;
    private HashMap<String, HashMap<String, Object>> resourceMap = new HashMap<>();

    private ResourceMiner() {
        constructInnerClasses();
    }

    private void constructInnerClasses() {
        for (Class cls : R.class.getClasses()) {
            StringBuffer stringBuffer = new StringBuffer(cls.getName());
            String substring = stringBuffer.substring(stringBuffer.indexOf("$") + 1);
            Field[] fields = cls.getFields();
            try {
                HashMap hashMap = new HashMap();
                for (Field field : fields) {
                    hashMap.put(field.getName(), field.get(field.getName()));
                }
                this.resourceMap.put(substring, hashMap);
            } catch (IllegalArgumentException e) {
                e.printStackTrace(System.err);
            } catch (IllegalAccessException e2) {
                e2.printStackTrace(System.err);
            }
        }
    }

    public static ResourceMiner getInstance() {
        if (miner == null) {
            miner = new ResourceMiner();
        }
        return miner;
    }

    public Object getFieldValue(String str, String str2) {
        return this.resourceMap.get(str).get(str2);
    }*/
}
