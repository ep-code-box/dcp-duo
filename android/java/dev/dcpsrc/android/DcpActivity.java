package dev.dcpsrc.android;

import android.hardware.display.DisplayManager;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.util.Log;
import android.view.Display;
import android.view.WindowManager;
import org.libsdl.app.SDLActivity;

/** SDL3 activity: loads libSDL3.so and libmain.so, then runs SDL_main (android/android_main.c). */
public class DcpActivity extends SDLActivity {
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        // Draw under the camera cutout too, so the fullscreen game uses the whole panel.
        WindowManager.LayoutParams lp = getWindow().getAttributes();
        lp.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
        getWindow().setAttributes(lp);
        // A game played with the gamepad alone must not let the screen time out.
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        showDashboard();
    }

    private DashPresentation dash;

    /** The dashboard goes on the first display other than the one the game runs on (the Duo's bottom screen). */
    private void showDashboard() {
        if (dash != null) return;
        DisplayManager dm = (DisplayManager) getSystemService(DISPLAY_SERVICE);
        Display game = getDisplay();
        for (Display d : dm.getDisplays()) {
            if (game != null && d.getDisplayId() == game.getDisplayId()) continue;
            try {
                dash = new DashPresentation(this, d);
                dash.show();
                Log.i("DcpDash", "dashboard on display " + d.getDisplayId() + " " + d.getName());
            } catch (RuntimeException e) {
                Log.e("DcpDash", "dashboard failed", e);
                dash = null;
            }
            return;
        }
        Log.i("DcpDash", "no second display");
    }

    private final Handler watch = new Handler(Looper.getMainLooper());
    private final Runnable keepDashboard = new Runnable() {
        @Override public void run() {
            // The system dismisses a Presentation when its display is switched off, reconfigured or removed (the Duo's
            // dual-screen assistant does this), and the display may not exist yet at start: look again every 2 s.
            if (dash != null && !dash.isShowing()) {
                Log.i("DcpDash", "dashboard was dismissed, showing it again");
                dash = null;
            }
            showDashboard();
            watch.postDelayed(this, 2000);
        }
    };

    @Override
    protected void onResume() {
        super.onResume();
        watch.removeCallbacks(keepDashboard);
        watch.post(keepDashboard);
    }

    @Override
    protected void onStop() {
        // Gone to the home screen: give the bottom screen back (the launcher shows there); onResume brings the dashboard back.
        watch.removeCallbacks(keepDashboard);
        if (dash != null) {
            dash.dismiss();
            dash = null;
        }
        super.onStop();
    }

    @Override
    protected void onDestroy() {
        watch.removeCallbacks(keepDashboard);
        if (dash != null) dash.dismiss();
        super.onDestroy();
    }

    @Override
    protected String[] getLibraries() {
        return new String[] {"SDL3", "main"};
    }
}
