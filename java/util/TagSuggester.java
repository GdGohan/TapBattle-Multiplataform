package com.zue.gd.util;

/** Sugere a tag conhecida mais parecida (distância de edição). */
public final class TagSuggester {
    private TagSuggester() {}

    public static String suggest(String typed, String[] known) {
        if (typed == null || known == null) return null;
        String t = typed.toLowerCase();
        String best = null;
        int bestD = Integer.MAX_VALUE;
        for (String k : known) {
            if (k == null) continue;
            int d = dist(t, k.toLowerCase());
            if (d < bestD) { bestD = d; best = k; }
        }
        int limit = Math.max(2, t.length() / 3);
        return (best != null && bestD <= limit) ? best : null;
    }

    private static int dist(String a, String b) {
        int[] p = new int[b.length() + 1], c = new int[b.length() + 1];
        for (int j = 0; j <= b.length(); j++) p[j] = j;
        for (int i = 1; i <= a.length(); i++) {
            c[0] = i;
            for (int j = 1; j <= b.length(); j++) {
                int cost = a.charAt(i - 1) == b.charAt(j - 1) ? 0 : 1;
                c[j] = Math.min(Math.min(c[j - 1] + 1, p[j] + 1), p[j - 1] + cost);
            }
            int[] tmp = p; p = c; c = tmp;
        }
        return p[b.length()];
    }
}
