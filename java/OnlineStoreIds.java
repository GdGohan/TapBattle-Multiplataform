package com.gdgohan.tapbattle.apk;

import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * Regras de numeracao da loja online (sem dependencias de Android).
 *
 * Secao do .ini:
 *   [XX]    -> char NOVO: usa o proximo numero livre depois do ultimo char do armazenamento
 *   [XX-R]  -> REPLACE: substitui o char de numero XX (comportamento antigo)
 */
final class OnlineStoreIds {

    private static final Pattern CHARDEMO = Pattern.compile("^chardemo(\\d+)\\.pac$", Pattern.CASE_INSENSITIVE);
    private static final Pattern HEADER = Pattern.compile("^\\s*(\\d+)\\s*(-\\s*[rR])?\\s*$");

    private OnlineStoreIds() {}

    /** Resultado do parse de "[XX]" / "[XX-R]". */
    static final class Header {
        final int number;
        final boolean replace;

        Header(int number, boolean replace) {
            this.number = number;
            this.replace = replace;
        }
    }

    /** inner = texto entre colchetes. null se for invalido. */
    static Header parseHeader(String inner) {
        if (inner == null) return null;
        Matcher m = HEADER.matcher(inner);
        if (!m.matches()) return null;
        try {
            return new Header(Integer.parseInt(m.group(1)), m.group(2) != null);
        } catch (NumberFormatException e) {
            return null;
        }
    }

    /** Maior N entre os arquivos "chardemoN.pac" + 1 (0 se nao houver nenhum). */
    static int proximoId(Iterable<String> nomesDeArquivo) {
        int max = -1;
        if (nomesDeArquivo != null) {
            for (String n : nomesDeArquivo) {
                if (n == null) continue;
                Matcher m = CHARDEMO.matcher(n.trim());
                if (!m.matches()) continue;
                try {
                    max = Math.max(max, Integer.parseInt(m.group(1)));
                } catch (NumberFormatException ignored) {
                }
            }
        }
        return max + 1;
    }

    /** Ultimo trecho da URL/caminho, sem query string. */
    static String ultimoSegmento(String url) {
        if (url == null) return "";
        int q = url.indexOf('?');
        if (q >= 0) url = url.substring(0, q);
        int s = url.lastIndexOf('/');
        return s >= 0 ? url.substring(s + 1) : url;
    }

    /**
     * Nome do pac com o numero NOVO. O tipo vem do nome do arquivo na URL
     * (chardemo.. / charf.. / char..); se nao der para reconhecer, vale a posicao
     * (1 = char, 2 = chardemo, 3 = charf00).
     */
    static String nomeLocal(String url, int posicao, int id) {
        String n = ultimoSegmento(url).toLowerCase();
        String nn = String.format("%02d", id);
        String prefixo;
        if (n.startsWith("chardemo")) prefixo = "chardemo";
        else if (n.startsWith("charf")) prefixo = "charf00";
        else if (n.startsWith("char")) prefixo = "char";
        else prefixo = posicao == 2 ? "chardemo" : posicao == 3 ? "charf00" : "char";
        return prefixo + nn + ".pac";
    }
}
