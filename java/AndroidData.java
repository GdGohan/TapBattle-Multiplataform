package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.content.ContentResolver;
import android.content.ContentUris;
import android.content.Context;
import java.io.IOException;
import android.content.Intent;
import android.content.SharedPreferences;
import android.database.Cursor;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.provider.DocumentsContract;
import java.util.zip.ZipEntry;
import java.util.zip.ZipOutputStream;
import java.util.zip.ZipInputStream;
import androidx.documentfile.provider.DocumentFile;
import android.provider.MediaStore;
import android.util.Log;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import android.os.Environment;
import android.os.Handler;
import android.os.Looper;
import ext.o;
import ext.a;
import android.app.UiModeManager;
import android.content.Context;
import android.content.res.Configuration;

public class AndroidData extends Activity {

    private static final String ORIGEM = "Documents/TFTB";
    private static final String PREFS_NAME = "AppPrefs";
    private static final String KEY_URI = "uriPermitida";
    private Uri uriPermitida;
    public static boolean Android14 = false;
    public static boolean privatem = false;
    public static boolean privatem2 = false;
    public static String Android = "not14";
    public static String privatee = "nopriv";
    public static String privatee2 = "originalpriv";
    public static String assetsString = "notAs";
    public static boolean sucesso = false;
    public static boolean assets = false;
    
    /** Arquivo do jogo base, ignorando o mod ativo. */
    public static File getBaseFile(Context ctx, String filename) {
        if (Android14) {
            return new File(ctx.getExternalFilesDir(null), filename);
        } else {
            File dir = new File(Environment.getExternalStorageDirectory(), "Documents/TFTB");
            return new File(dir, filename);
        }
    }

    /** Arquivo da pasta de dados: do mod ativo (ModLoader) se houver, senao do jogo base. */
    public static File getFile(Context ctx, String filename) {
        return NetSync.overlayFile(filename, ModLoader.redirect(filename, getBaseFile(ctx, filename)));
    }

    /** Como {@link #getFile}, mas sem os mods Multiple/Loja: use para CRIAR/ESCREVER arquivos (nunca cai dentro de um Multiple). */
    public static File getOwnFile(Context ctx, String filename) {
        return NetSync.overlayFile(filename, ModLoader.redirectOwn(filename, getBaseFile(ctx, filename)));
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        boolean tv = isAndroidTV(this);
        Android14 = "yes14".equals(Android) || tv ? true : false;
        privatem = "yepriv".equals(privatee) ? true : false;
        privatem2 = "customclpriv".equals(privatee2) ? true : false;
        assets = "yesAs".equals(assetsString);
        if (!Android14 /*Build.VERSION.SDK_INT < Build.VERSION_CODES.Q*/) {
            if (checkSelfPermission("android.permission.READ_EXTERNAL_STORAGE") == -1 ||
                checkSelfPermission("android.permission.WRITE_EXTERNAL_STORAGE") == -1) {
                requestPermissions(new String[]{"android.permission.READ_EXTERNAL_STORAGE", "android.permission.WRITE_EXTERNAL_STORAGE"}, 1000);
            }
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.Q) {
                if (checkSelfPermission("android.permission.MANAGE_EXTERNAL_STORAGE") == -1) {
                    requestPermissions(new String[]{"android.permission.MANAGE_EXTERNAL_STORAGE"}, 1000);
                }
            }
        }
        
        if (Android14) {
            // Recupera a URI salva, se houver
            SharedPreferences prefs = getSharedPreferences(PREFS_NAME, MODE_PRIVATE);
            String uriString = prefs.getString(KEY_URI, null);
            if (uriString != null) {
                uriPermitida = Uri.parse(uriString);
            }
            
            File dir = tv ? getExternalFilesDir(null) : getExternalMediaDirs()[0];
            if (dir != null && dir.exists()) {
                File[] files = dir.listFiles();
                if (files != null && files.length > 0) {
                    sucesso = true;
                }
            }
        } else sucesso = true;
        // Verifica se há arquivos para mover ao iniciar
        if (Android14 && !sucesso) {
            verificarArquivos();
        } 
        if (sucesso) {
            startActivity();
        }
    }
    
    public static boolean isAndroidTV(Context context) {
        UiModeManager uiModeManager = (UiModeManager) context.getSystemService(Context.UI_MODE_SERVICE);
        if (uiModeManager != null) {
            return uiModeManager.getCurrentModeType() == Configuration.UI_MODE_TYPE_TELEVISION;
        }
        return false;
    }
    
    private void verificarArquivos() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
            if (uriPermitida == null) {
                solicitarPermissaoSAF();
            } else {
                moverArquivosSAF();
            }
        } else {
            moverArquivosDireto();
        }
    }

    private void solicitarPermissaoSAF() {
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE);
        intent.putExtra(DocumentsContract.EXTRA_INITIAL_URI, Uri.parse("content://com.android.externalstorage.documents/document/primary:Documents/TFTB"));
        startActivityForResult(intent, 1);
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode == 1 && resultCode == RESULT_OK && data != null) {
            uriPermitida = data.getData();
            getContentResolver().takePersistableUriPermission(uriPermitida, Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION);

            // Salva a URI para não pedir acesso novamente
            SharedPreferences prefs = getSharedPreferences(PREFS_NAME, MODE_PRIVATE);
            prefs.edit().putString(KEY_URI, uriPermitida.toString()).apply();

            moverArquivosSAF();
        }
    }

    private void moverArquivosDireto() {
    File origem = new File(Environment.getExternalStorageDirectory(), ORIGEM);
    File destino = !Android14 ? getCacheDir() : getExternalFilesDir(null);

    if (!origem.exists()) {
        return;
    }

    moverDiretorio(origem, destino);

    launchGame();
}

/** Abre o jogo, depois da tela de mods (so aparece se existir Mods/<nome>/). */
private void launchGame() {
    ModLoader.show(this, new Runnable() {
        public void run() {
            openGame();
        }
    });
}

private void openGame() {
    Intent i = new Intent(getApplicationContext(), touhouflowerstap$1.class);
    startActivity(i);
}

private void moverDiretorio(File origem, File destino) {
    if (!destino.exists() && !destino.mkdirs()) {
        Log.e("MoverDiretorio", "Falha ao criar diretório: " + destino.getAbsolutePath());
        return;
    }

    File[] arquivos = origem.listFiles();
    if (arquivos != null) {
        for (File arquivo : arquivos) {
            File novoDestino = new File(destino, arquivo.getName());

            if (arquivo.isDirectory()) {
                moverDiretorio(arquivo, novoDestino); // Recursivamente mover subdiretórios
                //arquivo.delete(); // Apagar pasta vazia
            } else {
                moverArquivo(arquivo, novoDestino);
            }
        }
    }
}

    private void moverArquivo(File origem, File destino) {
        try {
            InputStream in = new FileInputStream(origem);
            OutputStream out = new FileOutputStream(destino);

            byte[] buffer = new byte[1024];
            int len;
            while ((len = in.read(buffer)) > 0) {
                out.write(buffer, 0, len);
            }

            in.close();
            out.close();

            //origem.delete(); // Remove o original

        } catch (Exception e) {
            Log.e("MoverArquivo", "Erro ao mover arquivo", e);
        }
    }

public boolean isDirectoryNotEmpty(Uri uri, ContentResolver contentResolver) {
    // Verifica se o URI é um diretório
    if (uri != null && "content".equals(uri.getScheme())) {
        try (Cursor cursor = contentResolver.query(uri, null, null, null, null)) {
            if (cursor != null && cursor.moveToFirst()) {
                // Verifica se há pelo menos um arquivo no diretório
                return cursor.getCount() > 0;
            }
        }
    }
    return false; // O diretório está vazio ou URI inválido
}

private void moverArquivosSAF() {
    if (uriPermitida == null) {
        solicitarPermissaoSAF();
        return;
    }

    Thread thread = new Thread(new Runnable() {
        @Override
        public void run() {
            moverPastaSAF(uriPermitida, !Android14 ? getCacheDir() : getExternalFilesDir(null));
            sucesso = true;

            // Após mover tudo, chamar startActivity na UI Thread
            new Handler(Looper.getMainLooper()).post(new Runnable() {
                @Override
                public void run() {
                    startActivity();
                }
            });
        }
    });
    
    thread.start();
}

public void moverPastaSAF(Uri origemUri, File destino) {
    DocumentFile origem = DocumentFile.fromTreeUri(this, origemUri);

    if (origem != null && origem.isDirectory() && destino != null) {
        // Criar a pasta de destino, se não existir
        if (!destino.exists()) {
            destino.mkdirs();
        }

        // Iterar sobre os arquivos e subpastas
        for (DocumentFile file : origem.listFiles()) {
            File novoDestino = new File(destino, file.getName());
            if (file.isDirectory()) {
                moverPastaSAF(file.getUri(), novoDestino); // Recursão para pastas
            } else {
                moverArquivoSAF(file.getUri(), novoDestino); // Mover arquivo
            }
        }
    }
}

public void moverArquivoSAF(Uri origemUri, File destino) {
    try (InputStream is = getContentResolver().openInputStream(origemUri);
         FileOutputStream os = new FileOutputStream(destino)) {

        if (is != null && os != null) {
            byte[] buffer = new byte[1024];
            int len;
            while ((len = is.read(buffer)) > 0) {
                os.write(buffer, 0, len);
            }
        }

        // Apagar o arquivo original após mover
        /*DocumentFile origem = DocumentFile.fromSingleUri(this, origemUri);
        if (origem != null) {
            origem.delete();
        }*/

    } catch (IOException e) {
        e.printStackTrace();
    }
}

private void startActivity() {
if (sucesso) {
launchGame();
                        } else {
                        startActivity();
                        }
}
}