package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.app.AlertDialog;
import android.app.ProgressDialog;
import android.content.DialogInterface;
import android.os.Bundle;
import android.os.CountDownTimer;
import android.view.View;
import android.widget.ArrayAdapter;
import android.widget.Button;
import android.widget.ListView;
import android.widget.Toast;
import android.widget.TextView;

import java.util.List;

public class OnlineSearch extends Activity {

    private ProgressDialog progress;

    private ArrayAdapter<String> adapter;
    private ListView list;
    private Button btReload;
    private Button btAccept;
    private TextView tvInvite;

    private OnlineLobbyClient client;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(getResources().getIdentifier("onlinesearch", "layout", getPackageName()));

        list    = findViewById(getResources().getIdentifier("nonPairedDeviceList", "id", getPackageName()));
        btReload = findViewById(getResources().getIdentifier("bt_reload", "id", getPackageName()));
        // Esconder inicialmente
        tvInvite = findViewById(getResources().getIdentifier("textinvitereceivedfrom", "id", getPackageName()));
        btAccept = findViewById(getResources().getIdentifier("bt_accept", "id", getPackageName()));

         tvInvite.setVisibility(View.GONE);
         btAccept.setVisibility(View.GONE);

        adapter = new ArrayAdapter<String>(this, android.R.layout.simple_list_item_1);
        list.setAdapter(adapter);

        client = OnlineLobbyClient.getInstance();
        
        // OnlineSearch.java, dentro do onCreate, depois de pegar o client
        client.setOnMatchStart(new Runnable() {
            @Override public void run() {
                // Só fecha a Activity e volta pro jogo
                setResult(RESULT_OK);
                finish();
            }
        });

        // 🔥 NOVO — detectar desconexão automática
        client.setOnDisconnected(new Runnable() {
            @Override public void run() {
                Toast.makeText(OnlineSearch.this,
                        "Lobby connection lost!",
                        Toast.LENGTH_LONG
                ).show();
                finish(); // fecha a Activity ao perder o lobby
            }
        });

        client.requestList();

        // callback de lista
        client.setOnPlayerListUpdated(new Runnable() {
            @Override public void run() {
                reloadPlayerList();
            }
        });

        // clique em jogador → convite
        list.setOnItemClickListener(new android.widget.AdapterView.OnItemClickListener() {
            @Override
            public void onItemClick(android.widget.AdapterView<?> parent, View view,
                                    int position, long id) {

                String alvo = adapter.getItem(position);
                if (alvo != null) {
                    client.invite(alvo);
                    Toast.makeText(OnlineSearch.this,
                            "Invitation sent!", Toast.LENGTH_SHORT).show();
                }
            }
        });

        // botão atualizar
        btReload.setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) {
                client.requestList();
                reloadPlayerList();
                Toast.makeText(OnlineSearch.this,
                        "Updating list...", Toast.LENGTH_SHORT).show();
            }
        });
        
        btAccept.setOnClickListener(new View.OnClickListener() {
    @Override public void onClick(View v) {

        String from = (String) btAccept.getTag();
        if (from != null) {
            client.accept(from);
        }

        // esconder UI
        TextView tvInvite = findViewById(getResources().getIdentifier("textinvitereceivedfrom", "id", getPackageName()));
        tvInvite.setVisibility(View.GONE);
        btAccept.setVisibility(View.GONE);

        Toast.makeText(OnlineSearch.this,
                "Invitation accepted!",
                Toast.LENGTH_SHORT).show();
    }
});

        showNicknameDialog();
    }

    //====================================================
    // NICKNAME
    //====================================================
    private void showNicknameDialog() {

        final android.widget.EditText input =
                new android.widget.EditText(this);

        input.setHint("Enter your nickname");
        input.setSingleLine(true);

        new AlertDialog.Builder(this)
                .setTitle("Online Mode")
                .setMessage("Choose a nickname:")
                .setView(input)
                .setCancelable(false)
                .setPositiveButton("OK", new DialogInterface.OnClickListener() {
                    @Override public void onClick(DialogInterface dialog, int which) {

                        String nick = input.getText().toString().trim();

                        if (nick.length() < 3) {
                            Toast.makeText(OnlineSearch.this,
                                    "Nicknames must have at least 3 letters.",
                                    Toast.LENGTH_SHORT).show();
                            showNicknameDialog();
                            return;
                        }
                        
                        if (nick.length() > 12) {
    Toast.makeText(OnlineSearch.this,
            "Nicknames must have a maximum of 12 characters.",
            Toast.LENGTH_SHORT).show();
    showNicknameDialog();
    return;
}

                        iniciarLobby(nick);
                    }
                }).show();
    }
    
    public void mostrarConvite(final String from) {

    tvInvite.setText("Invitation from: " + from);
    tvInvite.setVisibility(View.VISIBLE);
    btAccept.setVisibility(View.VISIBLE);

    btAccept.setTag(from);

    // 🔥 Ocultar após 7 segundos
    tvInvite.postDelayed(new Runnable() {
        @Override public void run() {
            tvInvite.setVisibility(View.GONE);
            btAccept.setVisibility(View.GONE);
        }
    }, 7000);
}

    //====================================================
    // CONECTAR AO LOBBY
    //====================================================
    private void iniciarLobby(final String nick) {

    progress = new ProgressDialog(this);
    progress.setTitle("Online");
    progress.setMessage("Connecting to the server...");
    progress.setIndeterminate(true);
    progress.setCancelable(false);
    progress.show();

    final OnlineLobbyClient client = OnlineLobbyClient.getInstance();

    // Callback quando LOGIN_OK chegar
    client.setOnLoginOk(new Runnable() {
        @Override public void run() {
            runOnUiThread(new Runnable() {
                @Override public void run() {
                    try { progress.dismiss(); } catch (Exception ignored) {}

                    // Aqui o jogo já está logado -> podemos mostrar o lobby
                    reloadPlayerList();
                }
            });
        }
    });

    client.start(this, nick, OnlineLobbyClient.server, OnlineLobbyClient.port);

    // Timeout real, sem travar a UI
    new Thread(new Runnable() {
        @Override public void run() {
            try { Thread.sleep(8000); } catch (Exception ignored) {}

            if (!client.isConnected()) {
                runOnUiThread(new Runnable() {
                    @Override public void run() {
                        try { progress.dismiss(); } catch (Exception ignored) {}

                        Toast.makeText(
                                OnlineSearch.this,
                                "Failed to connect.",
                                Toast.LENGTH_LONG
                        ).show();

                        finish();
                    }
                });
            }
        }
    }).start();
}

    //====================================================
    // ATUALIZAR LISTA
    //====================================================
    private void reloadPlayerList() {

        List<String> players = client.getPlayers();

        adapter.clear();
        if (players != null) {
            for (String p : players) adapter.add(p);
        }
        adapter.notifyDataSetChanged();
    }

    //====================================================
    // BOTÃO VOLTAR → confirmar saída
    //====================================================
    @Override
    public void onBackPressed() {

        new AlertDialog.Builder(this)
                .setTitle("Exit Online Mode")
                .setMessage("Do you really want to leave the lobby?")
                .setCancelable(true)
                .setNegativeButton("No", null)
                .setPositiveButton("Yes", new DialogInterface.OnClickListener() {
                    @Override public void onClick(DialogInterface dialog, int which) {
                        client.disconnect();
                        finish();
                    }
                }).show();
    }

    //====================================================
    // NÃO desconectar ao minimizar
    //====================================================
    @Override
    protected void onStop() {
        super.onStop();
        // Mantém conexão ativa
    }

    //====================================================
    // destroy → desconecta
    //====================================================
    @Override
    protected void onDestroy() {
        client.disconnect();
        super.onDestroy();
    }
}