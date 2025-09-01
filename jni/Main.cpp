#include <android/log.h>
#include <unistd.h>
#include <thread>
#include <limits>
#include <string>

#include <xdl.h>
#include <KittyUtils.h>
#include <KittyMemory.h>
#include <Il2Cpp.h>
#include <SubstrateHook.h>
#include <CydiaSubstrate.h>
#include "Struct/Gui.hpp"
#include <Struct/main.h>
#include "fonts/FontAwesome6_solid.h"
#include "ImGui/Toggle.h"
#include "zygisk.hpp"

using zygisk::Api;
using zygisk::AppSpecializeArgs;
using zygisk::ServerSpecializeArgs;

void hack();

class MyModule : public zygisk::ModuleBase {
public:
    void onLoad(Api *api, JNIEnv *env) override {
        this->api_ = api;
        this->env_ = env;
        genv = env;
    }

    void preAppSpecialize(AppSpecializeArgs *args) override {
        static constexpr const char *packages[] = {
            "com.dts.freefiremax", "com.dts.freefireth"
        }; // Game Package Names
        const char *process = env_->GetStringUTFChars(args->nice_name, nullptr);
        for (const auto *package: packages) {
            is_game_ = (strcmp(process, package) == 0);
            if (is_game_) {
                break;
            }
        }
        env_->ReleaseStringUTFChars(args->nice_name, process);
    }

    void postAppSpecialize(const AppSpecializeArgs *args) override {
        if (is_game_) {
            genv->GetJavaVM(&jvm);
            std::thread{hack}.detach();
        }
    }

private:
    Api *api_ = nullptr;
    JNIEnv *env_ = nullptr;
    bool is_game_ = false;
};

//========BYPASS========\\

void SetDarkGrayTheme() {
    ImGuiStyle* style = &ImGui::GetStyle();
    ImVec4* colors = style->Colors;

    colors[ImGuiCol_Text] = ImVec4(1.000f, 1.000f, 1.000f, 1.000f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.500f, 0.500f, 0.500f, 1.000f);
    colors[ImGuiCol_WindowBg] = ImVec4(0.180f, 0.180f, 0.180f, 1.000f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.280f, 0.280f, 0.280f, 0.000f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.313f, 0.313f, 0.313f, 1.000f);
    colors[ImGuiCol_Border] = ImVec4(0.266f, 0.266f, 0.266f, 1.000f);
    colors[ImGuiCol_BorderShadow] = ImVec4(0.000f, 0.000f, 0.000f, 0.000f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.160f, 0.160f, 0.160f, 1.000f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.200f, 0.200f, 0.200f, 1.000f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.280f, 0.280f, 0.280f, 1.000f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.148f, 0.148f, 0.148f, 1.000f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.148f, 0.148f, 0.148f, 1.000f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.148f, 0.148f, 0.148f, 1.000f);
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.195f, 0.195f, 0.195f, 1.000f);
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.160f, 0.160f, 0.160f, 1.000f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.277f, 0.277f, 0.277f, 1.000f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.300f, 0.300f, 0.300f, 1.000f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_CheckMark] = ImVec4(1.000f, 1.000f, 1.000f, 1.000f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.391f, 0.391f, 0.391f, 1.000f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_Button] = ImVec4(1.000f, 1.000f, 1.000f, 0.000f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(1.000f, 1.000f, 1.000f, 0.156f);
    colors[ImGuiCol_ButtonActive] = ImVec4(1.000f, 1.000f, 1.000f, 0.391f);
    colors[ImGuiCol_Header] = ImVec4(0.313f, 0.313f, 0.313f, 1.000f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.469f, 0.469f, 0.469f, 1.000f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.469f, 0.469f, 0.469f, 1.000f);
    colors[ImGuiCol_Separator] = colors[ImGuiCol_Border];
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.391f, 0.391f, 0.391f, 1.000f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_ResizeGrip] = ImVec4(1.000f, 1.000f, 1.000f, 0.250f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(1.000f, 1.000f, 1.000f, 0.670f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_Tab] = ImVec4(0.098f, 0.098f, 0.098f, 1.000f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.352f, 0.352f, 0.352f, 1.000f);
    colors[ImGuiCol_TabActive] = ImVec4(0.195f, 0.195f, 0.195f, 1.000f);
    colors[ImGuiCol_TabUnfocused] = ImVec4(0.098f, 0.098f, 0.098f, 1.000f);
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.195f, 0.195f, 0.195f, 1.000f);
    colors[ImGuiCol_PlotLines] = ImVec4(0.469f, 0.469f, 0.469f, 1.000f);
    colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_PlotHistogram] = ImVec4(0.586f, 0.586f, 0.586f, 1.000f);
    colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_TextSelectedBg] = ImVec4(1.000f, 1.000f, 1.000f, 0.156f);
    colors[ImGuiCol_DragDropTarget] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_NavHighlight] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.000f, 0.000f, 0.000f, 0.586f);
    colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.000f, 0.000f, 0.000f, 0.586f);

    style->ChildRounding = 4.0f;
    style->FrameBorderSize = 1.0f;
    style->FrameRounding = 2.0f;
    style->GrabMinSize = 7.0f;
    style->PopupRounding = 2.0f;
    style->ScrollbarRounding = 12.0f;
    style->ScrollbarSize = 13.0f;
    style->TabBorderSize = 1.0f;
    style->TabRounding = 0.0f;
    style->WindowRounding = 4.0f;
}


void(*Bypass1)(void* _this);
void _Bypass1(void* _this) {
    return;
}

void(*Bypass2)(void* _this);
void _Bypass2(void* _this) {
    return;
}

// ========================= \\

uintptr_t il2cpp_base = 0;
void *getRealAddr(ulong offset) {
    return reinterpret_cast<void*>(il2cpp_base + offset);
};

namespace Settings {
    static int Tab = 1;
}

bool clearMousePos = true;
bool initImGui = false;
bool isLoggedIn = false; // Add this line to track login state

// JNI function to get text from the Android clipboard
std::string getClipboardText() {
    if (!jvm) return "";

    JNIEnv* env = nullptr;
    jvm->AttachCurrentThread(&env, nullptr);
    if (!env) return "";

    // Find the necessary Android classes
    jclass activityThreadClass = env->FindClass("android/app/ActivityThread");
    if (!activityThreadClass) {
        jvm->DetachCurrentThread();
        return "";
    }
    jmethodID currentApplicationMethod = env->GetStaticMethodID(activityThreadClass, "currentApplication", "()Landroid/app/Application;");
    if (!currentApplicationMethod) {
        jvm->DetachCurrentThread();
        return "";
    }
    jobject application = env->CallStaticObjectMethod(activityThreadClass, currentApplicationMethod);
    if (!application) {
        jvm->DetachCurrentThread();
        return "";
    }
    jclass contextClass = env->FindClass("android/content/Context");
    if (!contextClass) {
        jvm->DetachCurrentThread();
        return "";
    }
    jmethodID getSystemServiceMethod = env->GetMethodID(contextClass, "getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;");
    if (!getSystemServiceMethod) {
        jvm->DetachCurrentThread();
        return "";
    }
    jfieldID clipboardServiceField = env->GetStaticFieldID(contextClass, "CLIPBOARD_SERVICE", "Ljava/lang/String;");
    if (!clipboardServiceField) {
        jvm->DetachCurrentThread();
        return "";
    }
    jobject clipboardService = env->GetStaticObjectField(contextClass, clipboardServiceField);

    // Get the ClipboardManager
    jobject clipboardManager = env->CallObjectMethod(application, getSystemServiceMethod, clipboardService);
    if (!clipboardManager) {
        jvm->DetachCurrentThread();
        return "";
    }
    jclass clipboardManagerClass = env->FindClass("android/content/ClipboardManager");
    if (!clipboardManagerClass) {
        jvm->DetachCurrentThread();
        return "";
    }
    jmethodID getPrimaryClipMethod = env->GetMethodID(clipboardManagerClass, "getPrimaryClip", "()Landroid/content/ClipData;");
    if (!getPrimaryClipMethod) {
        jvm->DetachCurrentThread();
        return "";
    }
    jobject clipData = env->CallObjectMethod(clipboardManager, getPrimaryClipMethod);
    if (!clipData) {
        jvm->DetachCurrentThread();
        return "";
    }
    jclass clipDataClass = env->FindClass("android/content/ClipData");
    if (!clipDataClass) {
        jvm->DetachCurrentThread();
        return "";
    }
    jmethodID getItemAtMethod = env->GetMethodID(clipDataClass, "getItemAt", "(I)Landroid/content/ClipData$Item;");
    if (!getItemAtMethod) {
        jvm->DetachCurrentThread();
        return "";
    }
    jobject clipItem = env->CallObjectMethod(clipData, getItemAtMethod, 0);
    if (!clipItem) {
        jvm->DetachCurrentThread();
        return "";
    }
    jclass clipItemClass = env->FindClass("android/content/ClipData$Item");
    if (!clipItemClass) {
        jvm->DetachCurrentThread();
        return "";
    }
    jmethodID coerceToTextMethod = env->GetMethodID(clipItemClass, "coerceToText", "(Landroid/content/Context;)Ljava/lang/CharSequence;");
    if (!coerceToTextMethod) {
        jvm->DetachCurrentThread();
        return "";
    }
    jobject charSequence = env->CallObjectMethod(clipItem, coerceToTextMethod, application);
    if (!charSequence) {
        jvm->DetachCurrentThread();
        return "";
    }

    // Convert the Java string to a C++ string
    jclass charSequenceClass = env->FindClass("java/lang/CharSequence");
    jmethodID toStringMethod = env->GetMethodID(charSequenceClass, "toString", "()Ljava/lang/String;");
    jstring javaString = (jstring)env->CallObjectMethod(charSequence, toStringMethod);
    const char* nativeString = env->GetStringUTFChars(javaString, 0);
    std::string result(nativeString);
    env->ReleaseStringUTFChars(javaString, nativeString);

    // Detach the thread and return
    jvm->DetachCurrentThread();
    return result;
}

inline EGLBoolean (*old_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface);
inline EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
    eglQuerySurface(dpy, surface, EGL_WIDTH, &g_GlWidth);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &g_GlHeight);

    if (!g_IsSetup) {
        prevWidth = g_GlWidth;
        prevHeight = g_GlHeight;
        SetupImgui();
        g_IsSetup = true;
    }

    ImGuiIO &io = ImGui::GetIO();
    SetDarkGrayTheme();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(g_GlWidth, g_GlHeight);
    ImGui::NewFrame();

    // Touch input handling (your existing code)
    int touchCount = (((int (*)())(Class_Input__get_touchCount))());
    if (touchCount > 0) {
        UnityEngine_Touch_Fields touch = ((UnityEngine_Touch_Fields(*)(int))(Class_Input__GetTouch))(0);
        float reverseY = io.DisplaySize.y - touch.m_Position.fields.y;
        switch (touch.m_Phase) {
            case TouchPhase::Began:
            case TouchPhase::Stationary:
                io.MousePos = ImVec2(touch.m_Position.fields.x, reverseY);
                io.MouseDown[0] = true;
                break;
            case TouchPhase::Ended:
            case TouchPhase::Canceled:
                io.MouseDown[0] = false;
                clearMousePos = true;
                break;
            case TouchPhase::Moved:
                io.MousePos = ImVec2(touch.m_Position.fields.x, reverseY);
                break;
            default:
                break;
        }
    }
    
    DrawESP(g_GlWidth, g_GlHeight);

    // === NEW LOGIN LOGIC START ===
    if (isLoggedIn) {
        // --- This is your ORIGINAL menu code ---
        // It will only run AFTER a successful login.
        ImGui::SetNextWindowSize(ImVec2((float) g_GlWidth * 0.30f, (float) g_GlHeight * 0.52f), ImGuiCond_Once);
        if (ImGui::Begin(OBFUSCATE("AR MODS V1"), 0, ImGuiWindowFlags_NoBringToFrontOnFocus)) {
            Toggle(OBFUSCATE("Enable Features"), &Enable);
            Toggle(OBFUSCATE("Esp Line"), &Config.ESP.Line);
            Toggle(OBFUSCATE("Esp Box"), &Config.ESP.Box);
            
            Toggle("AimBot", &Aimbot);
            ImGui::Combo("##AimTarget", &AimTarget, aimTargets, IM_ARRAYSIZE(aimTargets));
            ImGui::Combo("##AimDir", &AimWhen, dir, IM_ARRAYSIZE(dir));
            ImGui::SliderFloat(OBFUSCATE("FOV"), &Size, 0.0f, 180.0f, "%.f");
            Toggle(OBFUSCATE("Hide FOV"), &HideFOV);
        }
        ImGui::End();
    } else {
        // --- This is the NEW Login Window ---
        // It will show if the user is NOT logged in.
        static std::string loginError = "";
        
        // Center the login window
        ImGui::SetNextWindowPos(ImVec2(g_GlWidth / 2.0f, g_GlHeight / 2.0f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(300, 150), ImGuiCond_Always);
        
        ImGui::Begin("Login Required", NULL, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings);
        
        ImGui::Text("Please paste your key to login.");
        ImGui::Spacing();
        
        if (ImGui::Button("Paste and Login", ImVec2(-1, 50))) {
            std::string clipboard = getClipboardText();
            // --- This is where you set the correct username and password ---
            if (clipboard == "11:12") {
                isLoggedIn = true; // Success!
                loginError = "";
            } else {
                loginError = "Invalid Key!"; // Show an error
            }
        }
        
        // Display the error message if there is one
        if (!loginError.empty()) {
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), loginError.c_str());
        }
        
        ImGui::End();
    }
    // === NEW LOGIN LOGIC END ===
    
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    return old_eglSwapBuffers(dpy, surface);
}

typedef unsigned long DWORD;
static uintptr_t libBase;

inline void StartGUI() {
    void *ptr_eglSwapBuffer = DobbySymbolResolver("/system/lib/libEGL.so", "eglSwapBuffers");
    if (ptr_eglSwapBuffer != nullptr) {
        DobbyHook((void *)ptr_eglSwapBuffer, (void *)hook_eglSwapBuffers, (void **)&old_eglSwapBuffers);
        LOGD("GUI started successfully");
    }
}

void hack_thread(pid_t pid) {
    LOGD("Hack Thread initiated for PID: %i", pid);

    for (int i = 0; i < 10; i++) {
        il2cpp_base = get_module_base(pid, "libil2cpp.so");
        if (il2cpp_base != 0) break;
        sleep(10);
    }

    if (il2cpp_base == 0) {
        LOGE("libil2cpp.so not found in thread %d", pid);
        std::terminate();
    }

    LOGD("IL2CPP base address: 0x%" PRIxPTR, il2cpp_base);
    sleep(10);

    Il2CppAttach();
    // If you have Your own bypass then past here 🙂
    // =======
    
    //=======
    
    StartGUI();
}

void hack() {
    LOGD("Inject Ok");
    std::thread thread_hack(hack_thread, getpid());
    thread_hack.detach();
}

REGISTER_ZYGISK_MODULE(MyModule)