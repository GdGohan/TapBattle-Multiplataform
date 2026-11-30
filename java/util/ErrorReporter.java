package com.zue.gd.util;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

/** Coletor de erros de compilação (thread-safe). Nunca aborta a geração dos binários. */
public class ErrorReporter {
    private final List<CompileError> errors = Collections.synchronizedList(new ArrayList<CompileError>());

    public void report(CompileError e) { if (e != null) errors.add(e); }
    public void report(CompileError.Builder b) { if (b != null) errors.add(b.build()); }

    public static void reportIfPresent(ErrorReporter r, CompileError.Builder b) { if (r != null) r.report(b); }
    public static void reportIfPresent(ErrorReporter r, CompileError e) { if (r != null) r.report(e); }

    public boolean hasErrors() {
        synchronized (errors) {
            for (CompileError e : errors) if (e.severity == CompileError.Severity.ERROR) return true;
        }
        return false;
    }

    public List<CompileError> getErrors() {
        synchronized (errors) { return new ArrayList<CompileError>(errors); }
    }

    public void clear() { errors.clear(); }
}
