package Utils;

import android.view.KeyEvent;
import android.view.MotionEvent;
import android.content.Context;
import android.hardware.input.InputManager;
import android.view.InputDevice;

public class GamepadInput {

    private boolean[] pressed = new boolean[KeyEvent.getMaxKeyCode() + 1];

    private float lx, ly;
    private float rx, ry;
    private float hx, hy; // D-pad enviado como eixo (HAT) por alguns controles
    public static boolean j;
    public static boolean k;

    public boolean onKeyDown(int keyCode, KeyEvent event) {
        if (keyCode >= 0 && keyCode < pressed.length)
            pressed[keyCode] = true;
        return true;
    }

    public boolean onKeyUp(int keyCode, KeyEvent event) {
        if (keyCode >= 0 && keyCode < pressed.length)
            pressed[keyCode] = false;
        return true;
    }

    public boolean isPressed(int keyCode) {
        boolean z = keyCode >= 0 && keyCode < pressed.length && pressed[keyCode];
        k = z;
        return z;
    }

    public boolean right() { return isPressed(KeyEvent.KEYCODE_DPAD_RIGHT) || hx > 0.5f; }
    public boolean left()  { return isPressed(KeyEvent.KEYCODE_DPAD_LEFT)  || hx < -0.5f; }
    public boolean up()    { return isPressed(KeyEvent.KEYCODE_DPAD_UP)    || hy < -0.5f; }
    public boolean down()  { return isPressed(KeyEvent.KEYCODE_DPAD_DOWN)  || hy > 0.5f; }

    /** Tecla pressionada sem mexer nas flags de debug (k). */
    public boolean held(int keyCode) {
        return keyCode >= 0 && keyCode < pressed.length && pressed[keyCode];
    }

    /** Só D-pad (teclas + HAT), mesmo formato do {@link #dirBits()}. */
    public int padBits() {
        int b = 0;
        if (held(KeyEvent.KEYCODE_DPAD_UP) || hy < -0.5f) b |= 1;
        if (held(KeyEvent.KEYCODE_DPAD_DOWN) || hy > 0.5f) b |= 2;
        if (held(KeyEvent.KEYCODE_DPAD_LEFT) || hx < -0.5f) b |= 4;
        if (held(KeyEvent.KEYCODE_DPAD_RIGHT) || hx > 0.5f) b |= 8;
        return b;
    }

    /**
     * Direção atual (D-pad + HAT + analógico esquerdo) no formato do Controller do jogo:
     * 1 = cima, 2 = baixo, 4 = esquerda, 8 = direita (pode combinar para diagonais).
     */
    public int dirBits() {
        final float t = 0.4f;
        int b = padBits();
        if (ly < -t) b |= 1;
        if (ly > t) b |= 2;
        if (lx < -t) b |= 4;
        if (lx > t) b |= 8;
        return b;
    }

    /** true se algum botão/direção do controle está sendo usado agora. */
    public boolean anyActive() {
        if (dirBits() != 0) return true;
        return held(KeyEvent.KEYCODE_BUTTON_A) || held(KeyEvent.KEYCODE_BUTTON_B)
                || held(KeyEvent.KEYCODE_BUTTON_X) || held(KeyEvent.KEYCODE_BUTTON_Y)
                || held(KeyEvent.KEYCODE_BUTTON_L1) || held(KeyEvent.KEYCODE_BUTTON_R1)
                || held(KeyEvent.KEYCODE_BUTTON_L2) || held(KeyEvent.KEYCODE_BUTTON_R2)
                || held(KeyEvent.KEYCODE_BUTTON_START);
    }
    public boolean center() { return isPressed(KeyEvent.KEYCODE_DPAD_CENTER) || isPressed(KeyEvent.KEYCODE_ENTER); }
    public boolean back() { return isPressed(KeyEvent.KEYCODE_BACK); }
    
    public boolean buttonA() { return isPressed(KeyEvent.KEYCODE_BUTTON_A); }
    public boolean buttonB() { return isPressed(KeyEvent.KEYCODE_BUTTON_B); }
    public boolean buttonX() { return isPressed(KeyEvent.KEYCODE_BUTTON_X); }
    public boolean buttonY() { return isPressed(KeyEvent.KEYCODE_BUTTON_Y); }
    
    public boolean buttonStart() { return isPressed(KeyEvent.KEYCODE_BUTTON_START); }
    public boolean buttonSelect() { return isPressed(KeyEvent.KEYCODE_BUTTON_SELECT) || isPressed(KeyEvent.KEYCODE_BUTTON_MODE); }
    
    public boolean buttonL1() { return isPressed(KeyEvent.KEYCODE_BUTTON_L1); }

    public boolean buttonR1() { return isPressed(KeyEvent.KEYCODE_BUTTON_R1); }
    
    public boolean buttonL2() { return isPressed(KeyEvent.KEYCODE_BUTTON_L2); }

    public boolean buttonR2() { return isPressed(KeyEvent.KEYCODE_BUTTON_R2); }
    
    public boolean num(int n) {
        if (n >= 0 && n <= 9)
            return isPressed(KeyEvent.KEYCODE_0 + n);
        return false;
    }

    public boolean onGenericMotionEvent(MotionEvent e) {
        int src = e.getSource();
        if ((src & InputDevice.SOURCE_JOYSTICK) == 0)
            return false;

        if (e.getAction() != MotionEvent.ACTION_MOVE)
            return false;

        lx = getCenteredAxis(e, MotionEvent.AXIS_X);
        ly = getCenteredAxis(e, MotionEvent.AXIS_Y);
        rx = getCenteredAxis(e, MotionEvent.AXIS_Z);
        ry = getCenteredAxis(e, MotionEvent.AXIS_RZ);
        hx = e.getAxisValue(MotionEvent.AXIS_HAT_X);
        hy = e.getAxisValue(MotionEvent.AXIS_HAT_Y);
        j = true;

        return true;
    }

    private float getCenteredAxis(MotionEvent e, int axis) {
        InputDevice dev = e.getDevice();
        if (dev == null) return 0f;

        InputDevice.MotionRange range = dev.getMotionRange(axis, e.getSource());
        if (range == null) return 0f;

        float value = e.getAxisValue(axis);
        float dead = range.getFlat();

        if (Math.abs(value) < dead) return 0f;
        return value;
    }

    public float leftX()  { return lx; }
    public float leftY()  { return ly; }
    public float rightX() { return rx; }
    public float rightY() { return ry; }
    
    public boolean leftStickDown() { return ly > 0.5f; }

    public boolean leftStickUp() { return ly < -0.5f; }
    
    public boolean leftStickLeft() { return lx < -0.5f; }
    
    public boolean leftStickRight() { return lx > 0.5f; }

    public static boolean isGamepadConnected(Context ctx) {
        InputManager im = (InputManager) ctx.getSystemService(Context.INPUT_SERVICE);
        int[] ids = im.getInputDeviceIds();

        for (int id : ids) {
            InputDevice dev = im.getInputDevice(id);
            if (dev == null) continue;
            int src = dev.getSources();
            boolean isPad =
                    (src & InputDevice.SOURCE_JOYSTICK) == InputDevice.SOURCE_JOYSTICK ||
                    (src & InputDevice.SOURCE_GAMEPAD)  == InputDevice.SOURCE_GAMEPAD;
            if (isPad) return true;
        }
        return false;
    }
}