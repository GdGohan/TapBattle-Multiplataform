package com.zue.gd.util;

/** Erro/aviso de compilação coletado por {@link ErrorReporter}. */
public final class CompileError {
    public enum Severity { ERROR, WARNING }

    public final Severity severity;
    public final String fileKind, fileName, pacFolder, rawLine, fieldTag, message, suggestion;
    public final Integer lineNumber, anoIndex, mptIndex, hdatIndex;

    private CompileError(Builder b) {
        severity = b.severity; fileKind = b.fileKind; fileName = b.fileName; pacFolder = b.pacFolder;
        rawLine = b.rawLine; fieldTag = b.fieldTag; message = b.message; suggestion = b.suggestion;
        lineNumber = b.lineNumber; anoIndex = b.anoIndex; mptIndex = b.mptIndex; hdatIndex = b.hdatIndex;
    }

    public static Builder builder() { return new Builder(); }

    @Override public String toString() {
        StringBuilder sb = new StringBuilder();
        sb.append(severity == Severity.WARNING ? "[AVISO] " : "[ERRO] ");
        if (pacFolder != null) sb.append(pacFolder).append('/');
        if (fileName != null) sb.append(fileName);
        if (lineNumber != null) sb.append(':').append(lineNumber);
        if (anoIndex != null) sb.append(" ANO_").append(anoIndex);
        if (mptIndex != null) sb.append(" MPT_").append(mptIndex);
        if (hdatIndex != null) sb.append(" HDAT_").append(hdatIndex);
        if (fieldTag != null) sb.append(" ").append(fieldTag);
        sb.append(" - ").append(message);
        if (suggestion != null) sb.append(" (sugestão: ").append(suggestion).append(')');
        return sb.toString();
    }

    public static final class Builder {
        Severity severity = Severity.ERROR;
        String fileKind, fileName, pacFolder, rawLine, fieldTag, message, suggestion;
        Integer lineNumber, anoIndex, mptIndex, hdatIndex;

        public Builder severity(Severity v) { severity = v; return this; }
        public Builder fileKind(String v) { fileKind = v; return this; }
        public Builder fileName(String v) { fileName = v; return this; }
        public Builder pacFolder(String v) { pacFolder = v; return this; }
        public Builder rawLine(String v) { rawLine = v; return this; }
        public Builder fieldTag(String v) { fieldTag = v; return this; }
        public Builder message(String v) { message = v; return this; }
        public Builder suggestion(String v) { suggestion = v; return this; }
        public Builder lineNumber(Integer v) { lineNumber = v; return this; }
        public Builder anoIndex(Integer v) { anoIndex = v; return this; }
        public Builder mptIndex(Integer v) { mptIndex = v; return this; }
        public Builder hdatIndex(Integer v) { hdatIndex = v; return this; }
        public CompileError build() { return new CompileError(this); }
    }
}
