package dev.dcpsrc.android;

import android.app.Activity;
import android.hardware.display.DisplayManager;
import android.os.Handler;
import android.os.Looper;
import android.util.Log;
import android.view.Display;

/** Keeps the dashboard (DashPresentation) on the first display other than the game's: the Duo's bottom screen. */
public final class DashHost {
    private final Activity activity;
    private final Handler watch = new Handler(Looper.getMainLooper());
    private DashPresentation dash;

    public DashHost(Activity activity) {
        this.activity = activity;
    }

    private void show() {
        if (dash != null) return;
        DisplayManager dm = activity.getSystemService(DisplayManager.class);
        Display game = activity.getDisplay();
        for (Display d : dm.getDisplays()) {
            if (game != null && d.getDisplayId() == game.getDisplayId()) continue;
            try {
                dash = new DashPresentation(activity, d);
                dash.show();
                Log.i("DcpDash", "dashboard on display " + d.getDisplayId() + " " + d.getName());
            } catch (RuntimeException e) {
                Log.e("DcpDash", "dashboard failed", e);
                dash = null;
            }
            return;
        }
    }

    private final Runnable keep = new Runnable() {
        @Override public void run() {
            // The system dismisses a Presentation when its display is switched off, reconfigured or removed (the Duo's
            // dual-screen assistant does this), and the display may not exist yet at start: look again every 2 s.
            if (dash != null && !dash.isShowing()) {
                Log.i("DcpDash", "dashboard was dismissed, showing it again");
                dash = null;
            }
            show();
            watch.postDelayed(this, 2000);
        }
    };

    /** From onResume. */
    public void resume() {
        watch.removeCallbacks(keep);
        watch.post(keep);
    }

    /** From onStop and onDestroy: the bottom screen goes back to the system (its launcher shows there). */
    public void stop() {
        watch.removeCallbacks(keep);
        if (dash != null) {
            dash.dismiss();
            dash = null;
        }
    }
}
