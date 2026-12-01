package com.gdgohan.tapbattle.apk;

import android.content.ContentResolver;
import android.content.ContentUris;
import android.content.Context;
import android.database.Cursor;
import android.net.Uri;
import android.os.Environment;
import android.provider.MediaStore;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;

public class FileAccessHelper {

    private final Context context;
    private final File cacheDir;

    public FileAccessHelper(Context context) {
        this.context = context;
        this.cacheDir = context.getCacheDir();
    }

    // Copia um arquivo específico para o cache
    public void copyFileFromFullPublicPath(String fullRelativePath) throws IOException {
        Uri collectionUri = getCollectionUriFromPath(fullRelativePath);
        ContentResolver resolver = context.getContentResolver();

        String[] pathParts = splitPath(fullRelativePath);
        String baseFolder = pathParts[0];
        String relativeFolder = pathParts[1];
        String fileName = pathParts[2];

        String selection;
        String[] selectionArgs;

        if (!relativeFolder.isEmpty()) {
            selection = MediaStore.MediaColumns.DISPLAY_NAME + "=? AND " + MediaStore.MediaColumns.RELATIVE_PATH + " LIKE ?";
            selectionArgs = new String[]{fileName, baseFolder + "/" + relativeFolder + "%"};
        } else {
            selection = MediaStore.MediaColumns.DISPLAY_NAME + "=? AND " + MediaStore.MediaColumns.RELATIVE_PATH + " LIKE ?";
            selectionArgs = new String[]{fileName, baseFolder + "/%"};
        }

        try (Cursor cursor = resolver.query(
                collectionUri,
                new String[]{MediaStore.MediaColumns._ID},
                selection,
                selectionArgs,
                null
        )) {
            if (cursor != null && cursor.moveToFirst()) {
                long id = cursor.getLong(0);
                Uri fileUri = ContentUris.withAppendedId(collectionUri, id);

                File targetFile = new File(cacheDir, fileName);
                try (InputStream in = resolver.openInputStream(fileUri);
                     OutputStream out = new FileOutputStream(targetFile)) {
                    byte[] buffer = new byte[8192];
                    int len;
                    while ((len = in.read(buffer)) != -1) {
                        out.write(buffer, 0, len);
                    }
                }
                //return targetFile;
            } else {
                throw new IOException("Arquivo não encontrado: " + fullRelativePath);
            }
        }
    }

    // Copia uma "pasta" inteira (baseada no RELATIVE_PATH) para o cache
    public void copyFolderFromFullPublicPath(String fullRelativeFolderPath) throws IOException {
        Uri collectionUri = getCollectionUriFromPath(fullRelativeFolderPath);
        ContentResolver resolver = context.getContentResolver();

        String[] pathParts = splitPath(fullRelativeFolderPath);
        String baseFolder = pathParts[0];
        String relativeFolder = pathParts[1];

        String targetPath = baseFolder + "/" + relativeFolder;

        String selection = MediaStore.MediaColumns.RELATIVE_PATH + " LIKE ?";
        String[] selectionArgs = new String[]{targetPath + "%"};

        File targetDir = new File(cacheDir, relativeFolder);
        if (!targetDir.exists()) {
            if (!targetDir.mkdirs()) {
                throw new IOException("Falha ao criar pasta no cache: " + targetDir.getAbsolutePath());
            }
        }

        try (Cursor cursor = resolver.query(
                collectionUri,
                new String[]{MediaStore.MediaColumns._ID, MediaStore.MediaColumns.DISPLAY_NAME},
                selection,
                selectionArgs,
                null
        )) {
            if (cursor != null && cursor.moveToFirst()) {
                do {
                    long id = cursor.getLong(0);
                    String name = cursor.getString(1);
                    Uri fileUri = ContentUris.withAppendedId(collectionUri, id);

                    File targetFile = new File(targetDir, name);
                    try (InputStream in = resolver.openInputStream(fileUri);
                         OutputStream out = new FileOutputStream(targetFile)) {
                        byte[] buffer = new byte[8192];
                        int len;
                        while ((len = in.read(buffer)) != -1) {
                            out.write(buffer, 0, len);
                        }
                    }
                } while (cursor.moveToNext());
                //return targetDir;
            } else {
                throw new IOException("Nenhum arquivo encontrado na pasta: " + fullRelativeFolderPath);
            }
        }
    }

    // Retorna um File no cache sem copiar
    public File getFileInCache(String fileName) {
        String[] parts = fileName.split("/", 2);
        File targetFile = new File(cacheDir, parts.length < 2 ? fileName : parts[1]);
        return targetFile.exists() ? targetFile : null;
    }

    public File getFolderInCache(String folderName) {
        String[] parts = folderName.split("/", 2);
        File targetDir = new File(cacheDir, parts.length < 2 ? folderName : parts[1]);
        return targetDir.exists() && targetDir.isDirectory() ? targetDir : null;
    }

    public void clearCache() {
        deleteRecursive(cacheDir);
    }

    private void deleteRecursive(File fileOrDir) {
        if (fileOrDir.isDirectory()) {
            File[] children = fileOrDir.listFiles();
            if (children != null) {
                for (File child : children) {
                    deleteRecursive(child);
                }
            }
        }
        fileOrDir.delete();
    }

    // Detecta a coleção (Downloads, Documents, etc) baseado no início do caminho
    private Uri getCollectionUriFromPath(String fullRelativePath) {
        String lower = fullRelativePath.toLowerCase();
        if (lower.startsWith("documents/")) {
            return MediaStore.Files.getContentUri("external");
        } else if (lower.startsWith("download/") || lower.startsWith("downloads/")) {
            return MediaStore.Downloads.EXTERNAL_CONTENT_URI;
        } else if (lower.startsWith("pictures/") || lower.startsWith("images/")) {
            return MediaStore.Images.Media.EXTERNAL_CONTENT_URI;
        } else if (lower.startsWith("music/") || lower.startsWith("audio/")) {
            return MediaStore.Audio.Media.EXTERNAL_CONTENT_URI;
        } else if (lower.startsWith("video/")) {
            return MediaStore.Video.Media.EXTERNAL_CONTENT_URI;
        } else {
            throw new IllegalArgumentException("Pasta pública não reconhecida: " + fullRelativePath);
        }
    }

    // Separa base folder (Documents, Downloads, etc), subpasta e nome do arquivo
    // Retorna array: [baseFolder, relativeFolder, fileName]
    private String[] splitPath(String fullRelativePath) {
        String[] parts = fullRelativePath.split("/", 2);
        String baseFolder;

        switch (parts[0].toLowerCase()) {
            case "documents":
                baseFolder = Environment.DIRECTORY_DOCUMENTS;
                break;
            case "download":
            case "downloads":
                baseFolder = Environment.DIRECTORY_DOWNLOADS;
                break;
            case "pictures":
            case "images":
                baseFolder = Environment.DIRECTORY_PICTURES;
                break;
            case "music":
            case "audio":
                baseFolder = Environment.DIRECTORY_MUSIC;
                break;
            case "video":
                baseFolder = Environment.DIRECTORY_MOVIES; // Ajuste conforme seu caso
                break;
            default:
                throw new IllegalArgumentException("Pasta pública desconhecida: " + parts[0]);
        }

        String relativeFolder = "";
        String fileName = "";

        if (parts.length > 1) {
            int lastSlash = parts[1].lastIndexOf('/');
            if (lastSlash != -1) {
                relativeFolder = parts[1].substring(0, lastSlash + 1); // inclui barra final
                fileName = parts[1].substring(lastSlash + 1);
            } else {
                fileName = parts[1];
            }
        }

        return new String[]{baseFolder, relativeFolder, fileName};
    }
}