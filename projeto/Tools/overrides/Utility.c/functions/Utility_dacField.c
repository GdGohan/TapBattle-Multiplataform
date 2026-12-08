const char * Utility_dacField(const char * line, const char * key) {
    Matcher * m = Pattern_matcher(Pattern_compile(J2C_concat(J2C_concat("(?<![A-Za-z])", key), ":[ \\t]*((?!\\w+:)\\S*)")), line);
    return (Matcher_find(m) ? Matcher_group(m, 1) : NULL);
}
