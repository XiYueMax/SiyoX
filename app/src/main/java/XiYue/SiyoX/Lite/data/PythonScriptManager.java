package XiYue.SiyoX.Lite.data;

import android.os.Handler;
import android.os.Looper;

import java.io.File;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

import XiYue.SiyoX.Lite.SiyoXConfig;

public final class PythonScriptManager {
    private static final String TAG = "SiyoX_PyScript";
    private static final ExecutorService executor = Executors.newCachedThreadPool();
    private static final Handler mainHandler = new Handler(Looper.getMainLooper());

    public interface ActionCallback {
        void onSuccess(String message);
        void onError(String error);
    }

    private PythonScriptManager() {}

    public static File getLocalPythonDir() {
        File dir = new File(SiyoXConfig.PYTHON_SCRIPTS_DIR);
        if (!dir.exists()) {
            dir.mkdirs();
        }
        return dir;
    }

    public static List<File> listLocalScripts() {
        File dir = getLocalPythonDir();
        if (!dir.exists() || !dir.isDirectory()) {
            return Collections.emptyList();
        }
        File[] files = dir.listFiles((d, name) -> name != null && name.toLowerCase().endsWith(".py"));
        if (files == null || files.length == 0) {
            return Collections.emptyList();
        }
        List<File> list = new ArrayList<>(Arrays.asList(files));
        Collections.sort(list, Comparator.comparingLong(File::lastModified).reversed());
        return list;
    }

    public static void deleteScriptFile(File file, ActionCallback callback) {
        if (file == null || !file.exists()) {
            if (callback != null) callback.onError("文件不存在");
            return;
        }
        executor.execute(() -> {
            boolean ok = file.delete();
            mainHandler.post(() -> {
                if (callback != null) {
                    if (ok) callback.onSuccess("脚本已删除");
                    else callback.onError("删除失败");
                }
            });
        });
    }

    public static void runScript(final File scriptFile, final ActionCallback callback) {
        if (scriptFile == null || !scriptFile.exists()) {
            if (callback != null) callback.onError("脚本文件不存在");
            return;
        }

        executor.execute(() -> {
            boolean started = NativePython.executeScript(scriptFile.getAbsolutePath());
            if (!started) {
                NativePython.PythonStatus st = NativePython.queryStatus();
                mainHandler.post(() -> {
                    if (callback != null) {
                        callback.onError(st.detail != null && !st.detail.isEmpty() ? st.detail : "提交执行失败，核心未就绪");
                    }
                });
                return;
            }

            long startMs = System.currentTimeMillis();
            NativePython.PythonStatus lastStatus = null;
            while (System.currentTimeMillis() - startMs < 5000) {
                try {
                    Thread.sleep(120);
                } catch (InterruptedException ignored) {}
                lastStatus = NativePython.queryStatus();
                if (lastStatus.phase == 5) {
                    final NativePython.PythonStatus s = lastStatus;
                    mainHandler.post(() -> {
                        if (callback != null) callback.onSuccess("执行成功: " + scriptFile.getName());
                    });
                    return;
                }
                if (lastStatus.phase == 6) {
                    final NativePython.PythonStatus s = lastStatus;
                    mainHandler.post(() -> {
                        if (callback != null) callback.onError(s.detail != null && !s.detail.isEmpty() ? s.detail : "执行异常");
                    });
                    return;
                }
            }

            final NativePython.PythonStatus finalSt = lastStatus != null ? lastStatus : NativePython.queryStatus();
            mainHandler.post(() -> {
                if (callback != null) {
                    if (finalSt.phase == 5) {
                        callback.onSuccess("执行成功: " + scriptFile.getName());
                    } else if (finalSt.phase == 6) {
                        callback.onError(finalSt.detail != null && !finalSt.detail.isEmpty() ? finalSt.detail : "执行失败");
                    } else {
                        callback.onSuccess("任务已提交执行 (阶段: " + finalSt.getDisplayText() + ")");
                    }
                }
            });
        });
    }
}
