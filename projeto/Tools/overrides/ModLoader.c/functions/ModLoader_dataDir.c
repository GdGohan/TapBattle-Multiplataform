/* Mantém Dump/<pack> visível ao Compiler quando está ao lado de assets/. */
File * ModLoader_dataDir(File * folder) {
    File * a = File_new2(folder, "assets");
    File * dump = File_new2(folder, "Dump");
    if (File_isDirectory(a) && File_isDirectory(dump)) return folder;
    return File_isDirectory(a) ? a : folder;
}
