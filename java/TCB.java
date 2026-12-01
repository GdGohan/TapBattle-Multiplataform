package com.gdgohan.tapbattle.apk;

import java.util.Arrays;

public final class TCB {
    public int[] _work = new int[26];
    public boolean act = false;
    public int iHitCount;
    public int iHitFlag;
    public int iHitStop;
    public int lp = 0;
    public int md = 0;
    public TCB mother = null;
    public TCB next = null;
    public ObjReq obj = null;
    public int prio = 0;
    TCB ptr;
    public int skip = 0;
    public int wFlag;
    
    @Override
    public String toString() {
        return "TCB{" +
                "_work=" + Arrays.toString(_work) +
                ", act=" + act +
                ", iHitCount=" + iHitCount +
                ", iHitFlag=" + iHitFlag +
                ", iHitStop=" + iHitStop +
                ", lp=" + lp +
                ", md=" + md +
                ", mother=" + (mother != null ? "TCB@" + Integer.toHexString(System.identityHashCode(mother)) : "null") +
                ", next=" + (next != null ? "TCB@" + Integer.toHexString(System.identityHashCode(next)) : "null") +
                ", obj=" + (obj != null ? obj.toString() : "null") +
                ", prio=" + prio +
                ", ptr=" + (ptr != null ? "TCB@" + Integer.toHexString(System.identityHashCode(ptr)) : "null") +
                ", skip=" + skip +
                ", wFlag=" + wFlag +
                '}';
    }
}
