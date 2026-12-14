package XiYue.SiyoX.Lite.data;

import org.json.JSONObject;
import java.io.BufferedReader;
import java.io.FileReader;
import java.nio.charset.StandardCharsets;
import java.util.concurrent.atomic.AtomicBoolean;

public final class NativePython {
    public static class PythonStatus {
        public int phase = 0;
        public String name = "";
        public String detail = "";
        public boolean active = false;

        public String getDisplayText() {
            String state;
            switch (phase) {
                case 1:
                    state = "等待当前世界";
                    break;
                case 2:
                    state = "正在编译";
                    break;
                case 3:
                    state = "等待游戏执行";
                    break;
                case 4:
                    state = "正在执行";
                    break;
                case 5:
                    state = "执行成功";
                    break;
                case 6:
                    state = "未就绪或执行失败";
                    break;
                default:
                    state = "就绪";
                    break;
            }
            StringBuilder sb = new StringBuilder(state);
            if (name != null && !name.isEmpty()) {
                sb.append("：").append(name);
            }
            if (detail != null && !detail.isEmpty()) {
                sb.append("\n").append(detail);
            }
            return sb.toString();
        }
    }

    private NativePython() {}

    public static native boolean initialize();
    public static native boolean isReady();
    public static native boolean start(byte[] utf8Path);
    public static native byte[] status();
    private static native boolean startup();
    private static final AtomicBoolean startupScheduled = new AtomicBoolean();

    public static boolean isMinecraftSoLoaded() {
        if (safeIsReady()) return true;
        try (BufferedReader reader = new BufferedReader(new FileReader("/proc/self/maps"))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.contains("libminecraftpe.so")) {
                    return true;
                }
            }
        } catch (Throwable ignored) {}
        return false;
    }

    public static void installStartupHooks() {
        if (!startupScheduled.compareAndSet(false, true)) return;
        new Thread(() -> {
            try {
                SiyoXLogger.init(null);
                while (!isMinecraftSoLoaded()) {
                    try {
                        Thread.sleep(1000);
                    } catch (InterruptedException e) {
                        Thread.currentThread().interrupt();
                        startupScheduled.set(false);
                        return;
                    }
                }
                boolean initialized = false;
                for (int i = 0; i < 15; i++) {
                    if (safeInitialize()) {
                        initialized = true;
                        break;
                    }
                    try {
                        Thread.sleep(1000);
                    } catch (InterruptedException e) {
                        Thread.currentThread().interrupt();
                        startupScheduled.set(false);
                        return;
                    }
                }
                if (!initialized) {
                    throw new IllegalStateException("运行时环境不可用: " + queryStatus().detail);
                }
                if (!startup()) {
                    throw new IllegalStateException("启动任务未被接受");
                }
            } catch (Throwable error) {
                startupScheduled.set(false);
                SiyoXLogger.e("Python", "脚本环境启动失败: " + error.getMessage());
            }
        }, "SiyoX-RuntimeStartup").start();
    }

    public static boolean safeInitialize() {
        if (!NativeVerify.ensureLoaded(null)) {
            return false;
        }
        try {
            return initialize();
        } catch (Throwable t) {
            SiyoXLogger.e("Python", "脚本运行环境初始化异常", t);
            return false;
        }
    }

    public static boolean safeIsReady() {
        if (!NativeVerify.ensureLoaded(null)) {
            return false;
        }
        try {
            return isReady();
        } catch (Throwable t) {
            return false;
        }
    }

    public static boolean executeScript(String absolutePath) {
        if (absolutePath == null || absolutePath.trim().isEmpty()) {
            return false;
        }
        if (!NativeVerify.ensureLoaded(null)) {
            return false;
        }
        if (!isMinecraftSoLoaded()) {
            return false;
        }
        try {
            if (!isReady()) {
                safeInitialize();
            }
            byte[] bytes = absolutePath.getBytes(StandardCharsets.UTF_8);
            boolean ok = start(bytes);
            if (ok) {
                SiyoXLogger.i("Python", "已触发脚本执行: " + new java.io.File(absolutePath).getName());
            }
            return ok;
        } catch (Throwable t) {
            SiyoXLogger.e("Python", "执行脚本异常: " + absolutePath, t);
            return false;
        }
    }

    public static PythonStatus queryStatus() {
        PythonStatus result = new PythonStatus();
        if (!NativeVerify.ensureLoaded(null)) {
            result.phase = 6;
            result.detail = "核心库未加载";
            return result;
        }
        if (!isMinecraftSoLoaded()) {
            result.phase = 6;
            result.detail = "等待 libminecraftpe.so 加载";
            return result;
        }
        try {
            byte[] raw = status();
            if (raw != null && raw.length > 0) {
                String str = new String(raw, StandardCharsets.UTF_8);
                JSONObject json = new JSONObject(str);
                result.phase = json.optInt("phase", 0);
                result.name = json.optString("name", "");
                result.detail = json.optString("detail", "");
                result.active = json.optBoolean("active", false);
            }
        } catch (Throwable t) {
            result.phase = 6;
            result.detail = t.getMessage();
        }
        return result;
    }
}
