package javax.microedition.m3g;
public class Transform { float[] m = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 }; public void set(float[] v) { m = v.clone(); } }
