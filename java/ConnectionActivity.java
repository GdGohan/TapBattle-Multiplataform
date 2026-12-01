package com.gdgohan.tapbattle.apk;

import android.Manifest;
import android.app.Activity;
import android.content.DialogInterface;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.os.Build;
import android.os.Bundle;
import android.widget.Toast;
import android.app.AlertDialog;

public class ConnectionActivity extends Activity {

    private static final int PERMISSION_REQUEST_LOCATION = 1;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        // Verifica e solicita a permissão de localização, necessária para Bluetooth e Wi-Fi
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            checkLocationPermission();
        } else {
            // Caso a permissão já seja garantida em versões anteriores ao Android 6.0
            showConnectionChoiceDialog();
        }
    }

    private void checkLocationPermission() {
        // Verifica se a permissão já foi concedida
        if (checkSelfPermission(Manifest.permission.ACCESS_FINE_LOCATION) != PackageManager.PERMISSION_GRANTED) {
            // Solicita a permissão
            requestPermissions(new String[]{Manifest.permission.ACCESS_FINE_LOCATION}, PERMISSION_REQUEST_LOCATION);
        } else {
            // Permissão já concedida, exibe o diálogo de escolha de conexão
            showConnectionChoiceDialog();
        }
    }

    @Override
    public void onRequestPermissionsResult(int requestCode, String[] permissions, int[] grantResults) {
        if (requestCode == PERMISSION_REQUEST_LOCATION) {
            if (grantResults.length > 0 && grantResults[0] == PackageManager.PERMISSION_GRANTED) {
                // Permissão concedida, exibe o diálogo de escolha de conexão
                showConnectionChoiceDialog();
            } else {
                // Permissão negada, mostra uma mensagem de erro
                Toast.makeText(this, "Location permission is required to use Wi-Fi and Bluetooth", Toast.LENGTH_LONG).show();
            }
        }
    }

    private void showConnectionChoiceDialog() {
        AlertDialog.Builder builder = new AlertDialog.Builder(this);
        builder.setTitle("Choose the connection type")
               .setMessage("Select the connection you want to use:")
               .setPositiveButton("Wi-Fi", new DialogInterface.OnClickListener() {
                   @Override
                   public void onClick(DialogInterface dialog, int which) {
                       // Inicia a Activity de busca Wi-Fi
                       Intent wifiIntent = new Intent(ConnectionActivity.this, WifiSearch.class);
                       startActivity(wifiIntent);
                       dialog.dismiss();
                       setResult(-1);
                       finish();
                   }
               })
               .setNegativeButton("Bluetooth", new DialogInterface.OnClickListener() {
                   @Override
                   public void onClick(DialogInterface dialog, int which) {
                       // Inicia a Activity de busca Bluetooth
                       Utility.cm = new ConnectionManajer();
                       Intent bluetoothIntent = new Intent(ConnectionActivity.this, BluetoothSearch.class);
                       startActivity(bluetoothIntent);
                       dialog.dismiss();
                       setResult(-1);
                       finish();
                   }
               })
               .setCancelable(true)
               .create()
               .show();
    }
}
