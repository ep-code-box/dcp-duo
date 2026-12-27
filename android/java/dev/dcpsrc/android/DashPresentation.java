package dev.dcpsrc.android;

import android.app.Presentation;
import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.os.Bundle;
import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.IOException;
import java.util.Arrays;
import android.view.Display;
import android.view.MotionEvent;
import android.view.ScaleGestureDetector;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.WindowManager;

/** The bottom-screen dashboard (Retroid Pocket Duo's second display): a SurfaceView drawn by android/dash_gles.c. */
public class DashPresentation extends Presentation {
    static native void nativeSurface(Surface surface, int width, int height);
    static native int nativePollRequest();
    static native void nativeImage(int slot, Bitmap bitmap);
    static native void nativeTouch(int action, int pointer, float x, float y);
    static native void nativePadTouch(int action, int finger, float x, float y, long timeMs);
    static native void nativeGesture(boolean active, float scale, float x, float y, float dx, float dy);

    private boolean suppressTouch;
    private int tab, page;
    private String[] files = new String[0];

    private Bitmap decodeImage(File file) {
        BitmapFactory.Options options = new BitmapFactory.Options();
        options.inPreferredConfig = Bitmap.Config.ARGB_8888;
        // The GLES backend uses SRC_ALPHA blending, so translucent sprite edges need straight-alpha pixels.
        options.inPremultiplied = false;
        return BitmapFactory.decodeFile(file.getPath(), options);
    }

    /** Pictures of the tab, from files/dash_cache/t<tab>/ (pushed or extracted from the game's own archives). */
    private void loadTab(int newTab, int newPage) {
        File dir = new File(getContext().getExternalFilesDir(null), "dash_cache/t" + newTab);
        String[] list = dir.list();
        if (list == null || list.length == 0) return;
        Arrays.sort(list);
        tab = newTab;
        files = list;
        page = ((newPage % files.length) + files.length) % files.length;
        Bitmap bmp = decodeImage(new File(dir, files[page]));
        if (bmp != null) nativeImage(0, bmp);
    }

    /** Interface ornaments from files/dash_cache/ui/<slot>_<name>.png, cut from the game's own interface atlas. */
    private void loadUi() {
        File dir = new File(getContext().getExternalFilesDir(null), "dash_cache/ui");
        String[] list = dir.list();
        // The menu skin packed in the APK matches this build's tabs; a cached one is only a fallback.
        boolean skinLoaded = loadPackedUi(6, "6_menu_skin.png");
        if (list != null) for (String name : list) {
            if (name.length() < 3 || name.charAt(1) != '_') continue;
            int slot = name.charAt(0) - '0';
            if (slot == 7 || (slot == 6 && skinLoaded)) continue;
            Bitmap bmp = decodeImage(new File(dir, name));
            if (bmp != null && slot > 0 && slot < 7) nativeImage(slot, bmp);
        }
        // Older cached rune atlases lack the six carried stones.
        loadPackedUi(7, "7_runes.png");
    }

    private boolean loadPackedUi(int slot, String name) {
        try (InputStream in = getContext().getAssets().open("dashboard/ui/" + name)) {
            BitmapFactory.Options options = new BitmapFactory.Options();
            options.inPreferredConfig = Bitmap.Config.ARGB_8888;
            options.inPremultiplied = false;
            Bitmap bmp = BitmapFactory.decodeStream(in, null, options);
            if (bmp == null) return false;
            nativeImage(slot, bmp);
            return true;
        } catch (IOException ignored) {
            return false;
        }
    }

    /** The dashboard files packed in the APK (assets/dashboard/cache, tools/android_dash_build.py), copied to
     *  files/dash_cache once per installed APK, before the renderer reads its font and texts. */
    private void unpackCache() {
        File root = new File(getContext().getExternalFilesDir(null), "dash_cache");
        String stamp;
        try {
            stamp = Long.toString(getContext().getPackageManager()
                    .getPackageInfo(getContext().getPackageName(), 0).lastUpdateTime);
        } catch (Exception e) {
            return;
        }
        File marker = new File(root, ".apk_cache");
        try {
            if (marker.isFile() && stamp.equals(new String(java.nio.file.Files.readAllBytes(marker.toPath())))) return;
            if (!copyAssets("dashboard/cache", root)) return;
            try (FileOutputStream out = new FileOutputStream(marker)) {
                out.write(stamp.getBytes());
            }
        } catch (IOException ignored) { }
    }

    private boolean copyAssets(String path, File target) throws IOException {
        String[] children = getContext().getAssets().list(path);
        if (children == null || children.length == 0) {
            if (path.equals("dashboard/cache")) return false;
            File parent = target.getParentFile();
            if (!parent.isDirectory() && !parent.mkdirs()) return false;
            File temporary = new File(parent, target.getName() + ".tmp");
            try (InputStream in = getContext().getAssets().open(path);
                 FileOutputStream out = new FileOutputStream(temporary)) {
                byte[] buffer = new byte[65536];
                for (int count; (count = in.read(buffer)) != -1;) out.write(buffer, 0, count);
            }
            return temporary.renameTo(target);
        }
        boolean ok = true;
        for (String child : children) ok &= copyAssets(path + "/" + child, new File(target, child));
        return ok;
    }

    /** Prepare text before nativeSurface starts the renderer and reads the research records. */
    private void prepareRuneRecords() {
        File file = new File(getContext().getExternalFilesDir(null), "dash_cache/text/RuneWords.tsv");
        if (file.isFile()) return;
        try (InputStream in = getContext().getAssets().open("dashboard/text/RuneWords.tsv")) {
            File parent = file.getParentFile();
            if (!parent.isDirectory() && !parent.mkdirs()) return;
            File temporary = new File(parent, "RuneWords.tsv.tmp");
            try (FileOutputStream out = new FileOutputStream(temporary)) {
                byte[] buffer = new byte[4096];
                for (int count; (count = in.read(buffer)) != -1;) out.write(buffer, 0, count);
            }
            if (!temporary.renameTo(file)) temporary.delete();
        } catch (IOException ignored) { }
    }

    /** Every finger for the touchpad tab, before the pinch filter below drops them. */
    private static void padTouch(MotionEvent e) {
        final int index = e.getActionIndex();
        final long time = e.getEventTime();
        switch (e.getActionMasked()) {
            case MotionEvent.ACTION_DOWN:
            case MotionEvent.ACTION_POINTER_DOWN:
                nativePadTouch(0, e.getPointerId(index), e.getX(index), e.getY(index), time);
                break;
            case MotionEvent.ACTION_UP:
            case MotionEvent.ACTION_POINTER_UP:
                nativePadTouch(1, e.getPointerId(index), e.getX(index), e.getY(index), time);
                break;
            case MotionEvent.ACTION_MOVE:
                for (int i = 0; i < e.getPointerCount(); i++)
                    nativePadTouch(2, e.getPointerId(i), e.getX(i), e.getY(i), time);
                break;
            case MotionEvent.ACTION_CANCEL:
                nativePadTouch(3, 0, 0, 0, time);
                break;
            default:
                break;
        }
    }

    private void pollRequest() {
        int request = nativePollRequest();
        if (request == 0) return;
        int delta = (request & 255) - 128;
        loadTab(request >> 8, delta == 0 ? 0 : page + delta);
    }

    public DashPresentation(Context context, Display display) {
        super(context, display);
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        // Never take input focus from the game: a focused second window pauses the game's input and steals its pad/key events.
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON
                | WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE
                | WindowManager.LayoutParams.FLAG_NOT_TOUCH_MODAL
                | WindowManager.LayoutParams.FLAG_ALT_FOCUSABLE_IM);
        SurfaceView view = new SurfaceView(getContext());
        ScaleGestureDetector scaleDetector = new ScaleGestureDetector(getContext(),
                new ScaleGestureDetector.SimpleOnScaleGestureListener() {
                    private float focusX, focusY;

                    @Override public boolean onScaleBegin(ScaleGestureDetector detector) {
                        focusX = detector.getFocusX();
                        focusY = detector.getFocusY();
                        nativeGesture(true, 1, focusX, focusY, 0, 0);
                        return true;
                    }

                    @Override public boolean onScale(ScaleGestureDetector detector) {
                        float x = detector.getFocusX(), y = detector.getFocusY();
                        nativeGesture(true, detector.getScaleFactor(), x, y, x - focusX, y - focusY);
                        focusX = x;
                        focusY = y;
                        return true;
                    }

                    @Override public void onScaleEnd(ScaleGestureDetector detector) {
                        nativeGesture(false, 1, focusX, focusY, 0, 0);
                    }
                });
        scaleDetector.setQuickScaleEnabled(false);
        scaleDetector.setStylusScaleEnabled(false);
        view.getHolder().addCallback(new SurfaceHolder.Callback() {
            @Override public void surfaceCreated(SurfaceHolder holder) {
                unpackCache();
                prepareRuneRecords();
                nativeSurface(holder.getSurface(), 0, 0);
                loadUi();
                loadTab(tab, page);
            }
            @Override public void surfaceChanged(SurfaceHolder holder, int format, int w, int h) {
                nativeSurface(holder.getSurface(), w, h);
            }
            @Override public void surfaceDestroyed(SurfaceHolder holder) {
                nativeTouch(MotionEvent.ACTION_CANCEL, 0, 0, 0);
                nativePadTouch(3, 0, 0, 0, 0);
                nativeGesture(false, 1, 0, 0, 0, 0);
                nativeSurface(null, 0, 0);
            }
        });
        view.setOnTouchListener((v, e) -> {
            int action = e.getActionMasked();
            padTouch(e);
            if (action == MotionEvent.ACTION_DOWN) suppressTouch = false;
            if (e.getPointerCount() > 1 && !suppressTouch) {
                // Cancel the ImGui press before a pinch: lifting a finger must not activate a tab or a recipe.
                suppressTouch = true;
                nativeTouch(MotionEvent.ACTION_CANCEL, 0, e.getX(), e.getY());
            }
            scaleDetector.onTouchEvent(e);
            if (action == MotionEvent.ACTION_UP && !suppressTouch) {
                // The click is seen by the next frames; ask then whether the dashboard wants another picture.
                for (int delay : new int[] {60, 150, 300}) v.postDelayed(this::pollRequest, delay);
            }
            if (!suppressTouch) {
                // Android pointer IDs need not start at zero; ImGui gets one logical primary pointer.
                nativeTouch(action, 0, e.getX(), e.getY());
            }
            return true;
        });
        setContentView(view);
    }
}
