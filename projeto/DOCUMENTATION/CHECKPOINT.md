# CHECKPOINT 015 (v027)

1. Projeto: AndroidToPSP — porte nativo (C + PSPSDK) do jogo Android `com.gdgohan.tapbattle.apk` para PSP/PPSSPP.
2. Etapa atual: **depuração da inicialização do jogo real**. O porte traduzido e o EBOOT real compilam, mas a validação jogável ainda não foi aprovada.
3. Estado verificado nesta sessão:
   - 267 classes indexadas a partir de 142 arquivos Java;
   - 268/268 arquivos C traduzidos compilam com `gcc -fsyntax-only`;
   - 0 erros host;
   - 3.817 ocorrências de `J2C_TODO` restantes, concentradas em APIs Android externas, classes anônimas/lambdas e campos sem informação de tipo;
   - camada `PSP/android_psp_compat` compila e linka com PSPSDK;
   - `EBOOT.PBP` real contém `game_main`, todos os objetos traduzidos e o PRX do jogo, com aproximadamente 6,28 MB;
   - PPSSPP reconhece e inicializa o EBOOT, mas a captura permanece preta;
   - o log do PPSSPP ainda registra 99 acessos inválidos consecutivos em endereços baixos, de `0x00` a `0xc4`;
   - o mod loader continua deliberadamente não iniciado.
4. Correções desta rodada:
   - normalização reaplicável no `Tools/j2c.py` para arrays/retornos opacos, concatenação Java, casts numéricos e chamadas com aridade incompatível;
   - `InputMethodManager` incluído como tipo externo opcional;
   - `AssetManager.openFd`, `ContentUris.withAppendedId` e `InputDevice.getMotionRange` ajustados para retornos de objeto/pointer;
   - `Paint.setXfermode` aceita argumentos opacos gerados pelo tradutor;
   - correções para `Handler.postDelayed`, interpoladores, `ViewGroup.addView` e demais overloads que bloqueavam compilação;
   - entrada PSP real cria contexto, atividade, `GlobalWork`, `AndroidGLView`, renderer, input e loop;
   - vetores estáticos de toque e deslocamento de tela que eram ponteiros nulos foram alocados no entrypoint PSP antes do primeiro frame.
5. Investigação desta rodada:
   - a alocação dos vetores de toque não eliminou os acessos baixos;
   - isolar temporariamente `TCBManajer_Run` também reproduziu a falha, indicando que o problema ocorre antes ou fora do corpo principal do gerenciador;
   - o isolamento e a instrumentação temporários foram revertidos; o código atual mantém somente a inicialização PSP dos vetores;
   - a origem deve ser localizada no caminho de boot/surface/compatibilidade PSP ou em outro ponteiro nulo usado durante a inicialização.
6. Próximas ações obrigatórias:
   - rastrear o ponto exato após o boot do PRX com instrumentação compatível com PPSSPP;
   - validar primeiro um frame diagnóstico simples da camada GLES/sceGu;
   - corrigir wrappers GLES e a inicialização da atividade/TCB;
   - substituir os `J2C_TODO` que participam do caminho real por implementações funcionais;
   - só após menu e batalha reais serem visualizados e jogáveis no PPSSPP iniciar o mod loader.

# CHECKPOINT 016 (v028)
1. Foi confirmado que o workspace recebido não contém o APK original nem arquivos `.pac` (`gamedata.pac`, `common.pac`, `text00.pac`, etc.). Os arquivos presentes em `ASSETS/apk/assets` são assets auxiliares, configurações, imagens, áudio e documentação HDAT, mas não os dados binários necessários para inicializar a base do jogo.
2. O caminho PSP foi ajustado para usar `Context/assets` como origem de recursos empacotados (`AndroidData_assets = true`, `AndroidData_Android14 = true`).
3. Foi corrigida no pós-processamento reaplicável de `Tools/j2c.py` a função `TCBManajer_GetResData2`: o C gerado zerava `var7` imediatamente antes do retorno, apagando os bytes válidos carregados. A normalização agora preserva o resultado do carregamento.
4. O build host e o build PSP concluíram sem erro; o EBOOT real foi relinkado em `PSP/android_psp_compat/EBOOT.PBP` com 6.285.618 bytes.
5. A validação completa de menu/batalha permanece bloqueada até que os PACs originais sejam fornecidos. Não declarar o porte jogável sem esses dados e sem validar no PPSSPP.
6. O mod loader continua não iniciado, conforme prioridade definida.

# CHECKPOINT 017 (v029)
1. O usuário forneceu `game_resources.zip` com 148 recursos reais do jogo, incluindo `gamedata.pac`, `text00.pac`, `common.pac`, `select0.pac`, PACs de personagens/cenários/cartas e arquivos OGG.
2. Os recursos foram integrados em `ASSETS/apk/assets/` preservando os arquivos na raiz e as subpastas existentes. O script `Tools/run_ppsspp.sh` copia essa árvore para `ms0:/PSP/GAME/TCB/assets/`.
3. Correções aplicadas ao caminho real:
   - inicialização de `Utility_bo` e `Utility_arr` no entrypoint PSP;
   - EOF de `Utility_getBytes` corrigido de `read == 1` para `read <= 0`;
   - `Utility_InttoString` implementado com conversão numérica real;
   - `SoundEffect_load` substituído por carregamento PSP seguro que valida o OGG real sem `replaceFirst`/`AssetFileDescriptor` Android inexistentes.
4. Validação PPSSPP: `TCBManajer_Init` completa; `gamedata.pac` e `text00.pac` são lidos; os frames f0, f1 e f2 completam Input, Looper, GLES begin, render e GLES end.
5. A imagem continua totalmente preta e o log PPSSPP ainda registra acessos inválidos baixos durante o caminho de desenho. A próxima etapa é localizar os TODOs/ponteiros nulos do renderer e corrigir os wrappers GL; o porte ainda não está validado como jogável.
6. Mod loader permanece adiado.

# CHECKPOINT 018 (v030)
1. Conforme orientação do usuário, os 148 arquivos de `game_resources.zip` foram removidos de `ASSETS/apk/assets/` e permanecem somente como pacote externo de teste.
2. O projeto passa a conter apenas os assets que já estavam na extração original do APK, além do código, ferramentas, documentação e histórico de checkpoints.
3. O checkpoint continua dentro do projeto em `DOCUMENTATION/CHECKPOINT.md`, preservando o registro das versões anteriores.
4. Para executar a validação com dados completos, manter `game_resources.zip` separado e extrair seu conteúdo para `PSP/GAME/TCB/assets/` sem adicioná-lo ao ZIP do projeto.

# CHECKPOINT 019 (rodada 11)
1. Ambiente: Windows sem WSL; w64devkit (gcc 16.2, i686) e venv com javalang dentro de `psp/toolchain`. psp-gcc indisponivel: EBOOT via GitHub Actions (`.github/workflows/build.yml`, ainda nao executado).
2. Corrigidos (com teste no PC): chiado da BGM (mixer com decodificacao adiantada, trava propria, ponto fixo, 3 buffers), vozes (j2c `Outer.this`, AudioTrack Android, constantes AudioFormat), ball.png (assets/Extra, j2c `new X().m()` e nomes qualificados, projecao centrada, clique com ID 0).
3. PORT_C agora e exatamente a saida de `Tools/regen_port.py` (j2c + overrides explicitos em `Tools/overrides`). Backup: `PORT_C.bak-20261130-151402`.
4. TODOs: 3.696 -> 3.482. Testes do tradutor: 12/12 OK.
5. Pendentes: compilacao psp-gcc, teste no PPSSPP, cartas (nao reproduzido no PC), try/catch, classes anonimas, multiplataforma. Ver `TODO.md` e `CHANGES_rodada11.md`.