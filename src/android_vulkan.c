/* Vulkan entry point on Android: the system driver, or a Turnip build packaged in the APK and loaded with
 * libadrenotools in place of it for this process only (the system driver is never touched).
 * DCP_TURNIP selects it: duo (Turnip Duo v5.1, tuned for the Retroid Pocket Duo's Adreno 722), v32 (mainline
 * Turnip v32), 0 = system driver. */
#define _GNU_SOURCE
#include <vulkan/vulkan.h>
#include <SDL3/SDL.h>
#include <jni.h>
#include <adrenotools/driver.h>
#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DCP_TURNIP_DEFAULT "duo"

static PFN_vkGetInstanceProcAddr get_proc;

static int native_library_dir(char *out, size_t size) {
    JNIEnv *env = (JNIEnv *)SDL_GetAndroidJNIEnv();
    jobject activity = (jobject)SDL_GetAndroidActivity();
    if (!env || !activity) return 0;
    jclass cls = (*env)->GetObjectClass(env, activity);
    jmethodID method = (*env)->GetMethodID(env, cls, "getApplicationInfo", "()Landroid/content/pm/ApplicationInfo;");
    jobject info = (*env)->CallObjectMethod(env, activity, method);
    jclass icls = (*env)->GetObjectClass(env, info);
    jfieldID field = (*env)->GetFieldID(env, icls, "nativeLibraryDir", "Ljava/lang/String;");
    jstring path = (jstring)(*env)->GetObjectField(env, info, field);
    const char *utf = (*env)->GetStringUTFChars(env, path, NULL);
    snprintf(out, size, "%s/", utf);
    (*env)->ReleaseStringUTFChars(env, path, utf);
    (*env)->DeleteLocalRef(env, path);
    (*env)->DeleteLocalRef(env, icls);
    (*env)->DeleteLocalRef(env, info);
    (*env)->DeleteLocalRef(env, cls);
    (*env)->DeleteLocalRef(env, activity);
    return 1;
}

static void open_loader(void) {
    const char *choice = getenv("DCP_TURNIP");
    if (!choice) choice = DCP_TURNIP_DEFAULT;
    void *loader = NULL;
    const char *library = !strcmp(choice, "duo") ? "libturnip_duo51.so" : !strcmp(choice, "v32") ? "libturnip_v32.so" : NULL;
    char dir[1024];
    if (library && native_library_dir(dir, sizeof(dir))) {
        if (!strcmp(choice, "v32")) setenv("TU_DEBUG", "sysmem", 0); /* mainline Turnip needs sysmem on A722 */
        loader = adrenotools_open_libvulkan(RTLD_NOW | RTLD_LOCAL, ADRENOTOOLS_DRIVER_CUSTOM, NULL, dir, dir, library,
                                            NULL, NULL);
        printf("Vulkan: %s %s\n", library, loader ? "loaded (Turnip)" : "failed to load; system driver");
    }
    if (!loader) loader = dlopen("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
    if (loader) get_proc = (PFN_vkGetInstanceProcAddr)dlsym(loader, "vkGetInstanceProcAddr");
    if (!get_proc) printf("Vulkan: no vkGetInstanceProcAddr (%s)\n", dlerror());
}

PFN_vkGetInstanceProcAddr dcp_android_vk_gipa(void) {
    static pthread_once_t once = PTHREAD_ONCE_INIT;
    pthread_once(&once, open_loader);
    return get_proc;
}
