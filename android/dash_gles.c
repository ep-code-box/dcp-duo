/* Bottom-screen dashboard surface (Retroid Pocket Duo's second display), step 1: an EGL/GLES3 context on the
 * Presentation's Surface, a render thread, and touch input. Drawing is scissored clears only; ImGui comes next.
 * The game never waits on this thread. */
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <android/log.h>
#include <android/bitmap.h>
#include <android/native_window_jni.h>
#include <stdlib.h>
#include <jni.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#define TAG "DcpDash"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, TAG, __VA_ARGS__)

enum { MAX_POINTERS = 10, TAB_COUNT = 4, TAB_BAR_HEIGHT = 120 };

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t wake = PTHREAD_COND_INITIALIZER;
static ANativeWindow *window;   /* guarded by lock; changes bump generation */
static unsigned generation;
static int view_w, view_h;
static pthread_t thread;
static int thread_started;

static struct { int down; float x, y; } pointers[MAX_POINTERS]; /* guarded by lock */
static atomic_uint touch_events;
static double interactive_until;  /* guarded by lock */

static double now_ms(void);
static void refresh_dashboard(void) {
    interactive_until = now_ms() + 600.0;
    pthread_cond_signal(&wake);
}
/* Android's scale detector accumulates between dashboard frames (30 Hz). */
static struct { int active, pending; float scale, x, y, dx, dy; } gesture = {.scale = 1.0f};
enum { SLOTS = 8 };
/* Pictures from Java (slot 0: the info tab's page, 1..: interface ornaments), guarded by lock. The CPU copy stays so a
 * new GL context can upload them again. */
static struct { uint8_t *pixels; int w, h, dirty; GLuint tex; } slots[SLOTS];
static int dash_ready;

static double now_ms(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1e6;
}


extern int dcp_dash_init(void);
extern void dcp_dash_frame(int width, int height, int down, float x, float y,
                           int pinching, float scale, float focus_x, float focus_y, float pan_x, float pan_y);
extern int dcp_dash_poll_request(void);
extern void dcp_dash_pad_touch(int action, int finger, float x, float y, uint64_t time_ns);
static int latch; /* frames a press stays down, so a tap shorter than a frame is still seen; guarded by lock */

static void upload_pending(void) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < SLOTS; i++) {
        if (!slots[i].pixels || !slots[i].dirty) continue;
        if (!slots[i].tex) glGenTextures(1, &slots[i].tex);
        glBindTexture(GL_TEXTURE_2D, slots[i].tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, slots[i].w, slots[i].h, 0, GL_RGBA, GL_UNSIGNED_BYTE, slots[i].pixels);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        slots[i].dirty = 0;
    }
    pthread_mutex_unlock(&lock);
}

/* Render thread only: the GL texture of a slot (0 when empty) and its size. */
unsigned dcp_dash_texture(int slot, int *w, int *h) {
    if (slot < 0 || slot >= SLOTS || slots[slot].dirty || !slots[slot].tex) return 0;
    *w = slots[slot].w;
    *h = slots[slot].h;
    return slots[slot].tex;
}

static void draw(int w, int h, unsigned frame) {
    (void)frame;
    upload_pending();
    pthread_mutex_lock(&lock);
    int down = pointers[0].down || latch > 0;
    float x = pointers[0].x, y = pointers[0].y;
    int pinching = gesture.active || gesture.pending;
    float scale = gesture.scale, focus_x = gesture.x, focus_y = gesture.y;
    float pan_x = gesture.dx - (1 - scale) * focus_x;
    float pan_y = gesture.dy - (1 - scale) * focus_y;
    gesture.scale = 1.0f;
    gesture.dx = gesture.dy = 0;
    gesture.pending = 0;
    if (latch > 0) latch--;
    pthread_mutex_unlock(&lock);
    glViewport(0, 0, w, h);
    glClearColor(0.07f, 0.06f, 0.09f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    dcp_dash_frame(w, h, down, x, y, pinching, scale, focus_x, focus_y, pan_x, pan_y);
}

static void *render_main(void *unused) {
    (void)unused;
    EGLDisplay dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    eglInitialize(dpy, NULL, NULL);
    const EGLint cfg_attrs[] = {EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT, EGL_SURFACE_TYPE, EGL_WINDOW_BIT, EGL_RED_SIZE, 8,
                                EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_NONE};
    EGLConfig cfg;
    EGLint n = 0;
    eglChooseConfig(dpy, cfg_attrs, &cfg, 1, &n);
    const EGLint ctx_attrs[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
    EGLContext ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, ctx_attrs);
    if (n < 1 || ctx == EGL_NO_CONTEXT) {
        LOGI("EGL setup failed (configs %d)", n);
        return NULL;
    }
    EGLSurface surf = EGL_NO_SURFACE;
    unsigned seen = 0, frame = 0, fps_frames = 0;
    double fps_t = now_ms();
    for (;;) {
        pthread_mutex_lock(&lock);
        while (!window && surf == EGL_NO_SURFACE) pthread_cond_wait(&wake, &lock);
        ANativeWindow *win = window;
        unsigned gen = generation;
        pthread_mutex_unlock(&lock);
        if (gen != seen) {
            seen = gen;
            if (surf != EGL_NO_SURFACE) {
                eglMakeCurrent(dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
                eglDestroySurface(dpy, surf);
                surf = EGL_NO_SURFACE;
            }
            if (win) {
                surf = eglCreateWindowSurface(dpy, cfg, win, NULL);
                eglMakeCurrent(dpy, surf, surf, ctx);
                eglSwapInterval(dpy, 1);
                if (!dash_ready) dash_ready = dcp_dash_init() ? 1 : -1;
                for (int i = 0; i < SLOTS; i++) { /* a new context lost the textures */
                    slots[i].tex = 0;
                    slots[i].dirty = slots[i].pixels != NULL;
                }
                LOGI("surface %dx%d", ANativeWindow_getWidth(win), ANativeWindow_getHeight(win));
            }
        }
        if (surf == EGL_NO_SURFACE || dash_ready < 0) continue;
        EGLint w = 0, h = 0;
        eglQuerySurface(dpy, surf, EGL_WIDTH, &w);
        eglQuerySurface(dpy, surf, EGL_HEIGHT, &h);
        const double frame_start = now_ms();
        draw(w, h, frame++);
        eglSwapBuffers(dpy, surf);
        // A static secondary display should not compete with gameplay. Wake
        // immediately on new input, but cap drag/pinch redraws at 30 Hz.
        pthread_mutex_lock(&lock);
        while (generation == seen) {
            const double now = now_ms();
            const int active = now < interactive_until || pointers[0].down || latch || gesture.active || gesture.pending;
            const double left = frame_start + 1000.0 / (active ? 30 : 6) - now;
            if (left <= 0) break;
            struct timespec deadline;
            clock_gettime(CLOCK_REALTIME, &deadline);
            deadline.tv_nsec += (long)(left * 1e6);
            if (deadline.tv_nsec >= 1000000000L) {
                deadline.tv_sec++;
                deadline.tv_nsec -= 1000000000L;
            }
            if (pthread_cond_timedwait(&wake, &lock, &deadline) != 0) break;
        }
        pthread_mutex_unlock(&lock);
        if (++fps_frames >= 300) {
            double t = now_ms();
            LOGI("dashboard %.1f fps, touch events %u", fps_frames * 1000.0 / (t - fps_t), atomic_load(&touch_events));
            fps_t = t;
            fps_frames = 0;
        }
    }
    return NULL;
}

JNIEXPORT void JNICALL Java_dev_dcpsrc_android_DashPresentation_nativeSurface(JNIEnv *env, jclass cls, jobject surface, jint w, jint h) {
    (void)cls;
    pthread_mutex_lock(&lock);
    if (window) ANativeWindow_release(window);
    window = surface ? ANativeWindow_fromSurface(env, surface) : NULL;
    view_w = w;
    view_h = h;
    generation++;
    refresh_dashboard();
    if (!thread_started && window) {
        thread_started = 1;
        pthread_create(&thread, NULL, render_main, NULL);
    }
    pthread_cond_broadcast(&wake);
    pthread_mutex_unlock(&lock);
}

JNIEXPORT void JNICALL Java_dev_dcpsrc_android_DashPresentation_nativeTouch(JNIEnv *env, jclass cls, jint action, jint pointer, jfloat x, jfloat y) {
    (void)env; (void)cls;
    if (pointer < 0 || pointer >= MAX_POINTERS) return;
    pthread_mutex_lock(&lock);
    refresh_dashboard();
    pointers[pointer].x = x;
    pointers[pointer].y = y;
    switch (action) {
    case 0: case 5: /* DOWN, POINTER_DOWN */
        pointers[pointer].down = 1;
        if (pointer == 0) latch = 3;
        break;
    case 3: /* CANCEL: discard the tap latch and release outside all widgets. */
        memset(pointers, 0, sizeof(pointers));
        pointers[0].x = pointers[0].y = -1000000.0f;
        latch = 0;
        break;
    case 1: case 6: pointers[pointer].down = 0; break; /* UP, POINTER_UP */
    default: break;
    }
    pthread_mutex_unlock(&lock);
    atomic_fetch_add(&touch_events, 1);
}

JNIEXPORT void JNICALL Java_dev_dcpsrc_android_DashPresentation_nativeGesture(
    JNIEnv *env, jclass cls, jboolean active, jfloat scale, jfloat x, jfloat y, jfloat dx, jfloat dy) {
    (void)env; (void)cls;
    pthread_mutex_lock(&lock);
    refresh_dashboard();
    gesture.active = active;
    gesture.pending = 1;
    /* Compose transforms in event order: focus can move while fingers spread. */
    if (scale > 0 && scale < 100.0f) {
        gesture.dx = scale * gesture.dx + (1 - scale) * x + scale * dx;
        gesture.dy = scale * gesture.dy + (1 - scale) * y + scale * dy;
        gesture.scale *= scale;
    }
    gesture.x = x;
    gesture.y = y;
    pthread_mutex_unlock(&lock);
}

/* The touchpad tab's fingers, straight to the game's touch surface. */
JNIEXPORT void JNICALL Java_dev_dcpsrc_android_DashPresentation_nativePadTouch(
    JNIEnv *env, jclass cls, jint action, jint finger, jfloat x, jfloat y, jlong time_ms) {
    (void)env; (void)cls;
    dcp_dash_pad_touch(action, finger, x, y, (uint64_t)time_ms * 1000000u);
}

/* Java decodes the image; the pixels are handed to the render thread. */
JNIEXPORT void JNICALL Java_dev_dcpsrc_android_DashPresentation_nativeImage(JNIEnv *env, jclass cls, jint slot, jobject bitmap) {
    (void)cls;
    if (slot < 0 || slot >= SLOTS) return;
    AndroidBitmapInfo info;
    void *px;
    if (AndroidBitmap_getInfo(env, bitmap, &info) < 0 || info.format != ANDROID_BITMAP_FORMAT_RGBA_8888) return;
    if (AndroidBitmap_lockPixels(env, bitmap, &px) < 0) return;
    uint8_t *copy = malloc((size_t)info.width * info.height * 4);
    for (uint32_t y = 0; y < info.height; y++) memcpy(copy + (size_t)y * info.width * 4, (uint8_t *)px + (size_t)y * info.stride, info.width * 4);
    AndroidBitmap_unlockPixels(env, bitmap);
    pthread_mutex_lock(&lock);
    free(slots[slot].pixels);
    slots[slot].pixels = copy;
    slots[slot].w = info.width;
    slots[slot].h = info.height;
    slots[slot].dirty = 1;
    refresh_dashboard();
    pthread_mutex_unlock(&lock);
}

JNIEXPORT jint JNICALL Java_dev_dcpsrc_android_DashPresentation_nativePollRequest(JNIEnv *env, jclass cls) {
    (void)env; (void)cls;
    return dcp_dash_poll_request();
}
