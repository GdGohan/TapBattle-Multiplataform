bool DacParser_readLine(DacParser * self) {
    const char * line = BufferedReader_readLine(self->br);
    if (line != NULL && Str_startsWith(line, "\xEF\xBB\xBF")) line = Str_sub(line, 3);
    self->line = J2C_strkeep(line);
    if (self->line != NULL) self->lineNumber++;
    return self->line != NULL;
}
