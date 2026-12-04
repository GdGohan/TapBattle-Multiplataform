package Utils;

import com.gdgohan.tapbattle.apk.*;
import javax.microedition.khronos.opengles.GL10;

public final class WhiteBallController {

    public int x = 0;
    public int y = 0;

    private static final int SPEED = 8;

    private GamepadInput gamepad;
    private KeyData keyData;
    private int id;
    public AndroidGLTexture ballTexture;
    public float[] coord;
    public byte[] data;
    public boolean created;
    public boolean use;

    public void createTexture() {
        if (ballTexture == null) ballTexture = new AndroidGLTexture();
        try {
            data = Utility.getFileBytes("Config/ball.png");
        } catch (Exception e) {
        }
    }

<<<<<<< HEAD
    private static final int CLICK_ID = 300;
=======
    private static final int CLICK_ID = 0; // os menus classicos so leem os dedos 0 a 4
>>>>>>> deec5fe (commit)
    private boolean placed;
    private boolean clicking;

    /**
     * Um passo do ponteiro dos menus. Mover a bolinha NÃO toca na tela: só o botão A "clica"
     * (toque falso na ponta da bolinha, que segue o ponteiro enquanto A estiver segurado).
     * O mouse/toque real continua funcionando normalmente porque não há mais toque fantasma.
     */
    public void step(GlobalWork gw, GamepadInput gp, KeyData keyData) {
        if (ballTexture == null || data == null) return;
        int sw = gw.iScreenBaseWidth, sh = gw.iScreenBaseHeight;
        if (!placed) {
            x = sw > 0 ? sw / 2 : 240;
            y = sh > 0 ? sh / 2 : 160;
            placed = true;
        }

        int bits = gp.padBits();
        int mx = 0, my = 0;
        if ((bits & 1) != 0) my -= SPEED;
        if ((bits & 2) != 0) my += SPEED;
        if ((bits & 4) != 0) mx -= SPEED;
        if ((bits & 8) != 0) mx += SPEED;
        mx += (int) (gp.leftX() * SPEED);
        my += (int) (gp.leftY() * SPEED);
        if (mx != 0 || my != 0) {
            x += mx;
            y += my;
            if (sw > 0) x = Math.max(0, Math.min(sw - 1, x));
            if (sh > 0) y = Math.max(0, Math.min(sh - 1, y));
            use = true;
        }

        boolean down = gp.held(android.view.KeyEvent.KEYCODE_BUTTON_A);
        if (down) {
            use = true;
            keyData.Set(x, y, clicking ? 0 : 1, CLICK_ID);
            clicking = true;
        } else {
            release(keyData);
        }
    }

    /** Solta o clique (ao sair do modo menu ou quando A é solto). */
    public void release(KeyData keyData) {
        if (clicking) {
            keyData.Clear(CLICK_ID);
            clicking = false;
        }
    }

    public int getWidth() {
        return ballTexture.GetWidth();
    }
    
    public int getHeight() {
        return ballTexture.GetHeight();
    }
    
    public void drawWhiteBall(GL10 gl, GlobalWork gw) {
        if (ballTexture == null || data == null) return;
        
        if (!created) {
            ballTexture.loadTexture(gl, data, 0, data.length, false);
            created = true;
        }

        if (coord == null) {
            coord = new float[12];
            coord[0] = 0; coord[1] = 0;
            coord[2] = 0; coord[3] = 1;
            coord[4] = 1; coord[5] = 1;
            coord[8] = 1; coord[9] = 0;
        }
        
        int w = getWidth();
        int h = getHeight();
        
        int posx = x;
        int posy = y;
        
        int[] vertex = new int[12];
        vertex[0] = posx;
        vertex[1] = -posy;
        vertex[2] = posx;
        vertex[3] = -(posy + h);
        vertex[4] = posx + w;
        vertex[5] = -(posy + h);
        vertex[8] = posx + w;
        vertex[9] = -posy;
    
        Graphics2D g = Graphics2D.getInstance();
<<<<<<< HEAD
        g.drawMode(gl, 2);
        g.setColor(gl, 255, 255, 255, 255);
=======
        g.drawMode(gl, 0);
        g.setColorGl(gl, 255, 255, 255, 255);
>>>>>>> deec5fe (commit)
        g.drawTexture(gl, ballTexture.GetImage(), vertex, coord);
        g.clearMatrix(gl);
        g.drawMode(gl, 0);
    }
}