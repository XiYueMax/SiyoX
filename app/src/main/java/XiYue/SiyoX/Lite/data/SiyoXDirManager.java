package XiYue.SiyoX.Lite.data;
import android.content.Context;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageManager;
import android.content.res.Resources;
import android.os.Environment;
import android.util.Log;
import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;
public class SiyoXDirManager {
    private static final String TAG = "SiyoX_DirManager";
    public static void initDirectories(Context context) {
        if (context == null) return;
        try {
            String pkgName = context.getPackageName();
            File privateDir = new File(context.getFilesDir(), "SiyoXLite");
            if (!privateDir.exists()) {
                privateDir.mkdirs();
            }
            File loginVideoDir = new File(privateDir, "LoginVideo");
            if (!loginVideoDir.exists()) {
                loginVideoDir.mkdirs();
            }
            File privateLogoFile = new File(privateDir, "Logo.png");
            if (!privateLogoFile.exists() || privateLogoFile.length() == 0) {
                extractLogoTo(context, privateLogoFile);
            }
            File extBaseDir = null;
            try {
                File extFiles = context.getExternalFilesDir(null);
                if (extFiles != null && extFiles.getParentFile() != null) {
                    extBaseDir = new File(extFiles.getParentFile(), "SiyoXLite");
                }
            } catch (Throwable ignored) {}
            if (extBaseDir == null) {
                extBaseDir = new File(Environment.getExternalStorageDirectory(), "Android/data/" + pkgName + "/SiyoXLite");
            }
            File resourcesDir = new File(extBaseDir, "Resources");
            File logDir = new File(extBaseDir, "Log");
            if (!resourcesDir.exists()) resourcesDir.mkdirs();
            if (!logDir.exists()) logDir.mkdirs();
            SiyoXLogger.init(context);
            File extLogoFile = new File(resourcesDir, "Logo.png");
            if (!extLogoFile.exists() || extLogoFile.length() == 0) {
                extractLogoTo(context, extLogoFile);
            }
            SiyoXLogger.i(TAG, "SiyoX directories initialized successfully!");
        } catch (Throwable t) {
            SiyoXLogger.e(TAG, "Error initializing SiyoX directories: " + t.getMessage(), t);
        }
    }
    public static boolean extractLogoTo(Context context, File targetFile) {
        InputStream is = null;
        OutputStream os = null;
        try {
            if (targetFile.getParentFile() != null) targetFile.getParentFile().mkdirs();
            is = openLogoInputStream(context);
            if (is == null) return false;
            os = new FileOutputStream(targetFile);
            byte[] buf = new byte[8192];
            int len;
            while ((len = is.read(buf)) > 0) {
                os.write(buf, 0, len);
            }
            os.flush();
            return true;
        } catch (Throwable t) {
            Log.e(TAG, "Failed to extract Logo.png to " + targetFile.getAbsolutePath() + ": " + t.getMessage());
            return false;
        } finally {
            try { if (os != null) os.close(); } catch (Throwable ignored) {}
            try { if (is != null) is.close(); } catch (Throwable ignored) {}
        }
    }
    public static InputStream openLogoInputStream(Context context) {
        if (context == null) return null;
        try {
            return context.getAssets().open("logo.png");
        } catch (Throwable ignored) {}
        try {
            if (XiYue.SiyoX.Lite.hook.MainHook.sModulePath != null) {
                ZipFile zip = new ZipFile(new File(XiYue.SiyoX.Lite.hook.MainHook.sModulePath));
                ZipEntry entry = zip.getEntry("assets/logo.png");
                if (entry == null) entry = zip.getEntry("res/drawable/logo.png");
                if (entry != null) {
                    return zip.getInputStream(entry);
                }
            }
        } catch (Throwable ignored) {}
        try {
            if (context.getApplicationInfo() != null && context.getApplicationInfo().sourceDir != null) {
                ZipFile zip = new ZipFile(new File(context.getApplicationInfo().sourceDir));
                ZipEntry entry = zip.getEntry("assets/logo.png");
                if (entry == null) entry = zip.getEntry("res/drawable/logo.png");
                if (entry != null) {
                    return zip.getInputStream(entry);
                }
            }
        } catch (Throwable ignored) {}
        try {
            int resId = context.getResources().getIdentifier("logo", "drawable", context.getPackageName());
            if (resId != 0) {
                return context.getResources().openRawResource(resId);
            }
        } catch (Throwable ignored) {}
        return null;
    }
    public static File getPrivateLogoFile(Context context) {
        if (context == null) return null;
        File f = new File(context.getFilesDir(), "SiyoXLite/Logo.png");
        if (f.exists() && f.length() > 0) return f;
        return null;
    }
}
