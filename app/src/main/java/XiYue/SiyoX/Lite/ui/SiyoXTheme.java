package XiYue.SiyoX.Lite.ui;
import XiYue.SiyoX.Lite.data.AppSettings;

import android.content.Context;
import android.content.res.Configuration;
import android.graphics.Color;

public class SiyoXTheme {
    public static final int THEME_WHITE_BLUE = 0;
    public static final int THEME_BLACK_BLUE = 1;
    public static final int THEME_WHITE_BLACK = 2;
    public static final int THEME_BLACK_WHITE = 3;
    public static final int THEME_WHITE_GOLD = 4;
    public static final int THEME_BLACK_GOLD = 5;
    public static final int THEME_WHITE_PINK = 6;
    public static final int THEME_CUSTOM = 7;

    public static final String[] THEME_NAMES = {
        "白蓝", "黑蓝", "白黑", "黑白", "白金", "黑金", "白粉", "自定义"
    };

    public static boolean isSystemNightMode(Context context) {
        if (context == null) return false;
        try {
            int uiMode = context.getResources().getConfiguration().uiMode;
            return (uiMode & Configuration.UI_MODE_NIGHT_MASK) == Configuration.UI_MODE_NIGHT_YES;
        } catch (Throwable ignored) {
            return false;
        }
    }

    public static int getThemeMode(Context context) {
        try {
            AppSettings settings = AppSettings.get();
            int savedTheme = settings.getPanelTheme();
            if (savedTheme < 0 || savedTheme > THEME_CUSTOM) {
                savedTheme = THEME_WHITE_BLUE;
            }
            if (context != null) {
                boolean sysDark = isSystemNightMode(context);
                int lastSysDark = settings.getLastSystemDark();
                if (lastSysDark == -1) {
                    settings.setLastSystemDark(sysDark ? 1 : 0);
                    if (sysDark && savedTheme == THEME_WHITE_BLUE) {
                        savedTheme = THEME_BLACK_BLUE;
                        settings.setPanelTheme(savedTheme);
                    }
                } else if ((lastSysDark == 1) != sysDark) {
                    int converted = mapThemeForSystemDark(savedTheme, sysDark);
                    settings.setLastSystemDark(sysDark ? 1 : 0);
                    if (converted != savedTheme) {
                        savedTheme = converted;
                        settings.setPanelTheme(savedTheme);
                    }
                }
            }
            return savedTheme;
        } catch (Throwable ignored) {
            return THEME_WHITE_BLUE;
        }
    }

    public static int getThemeMode() {
        return getThemeMode(null);
    }

    public static void selectTheme(Context context, int themeIdx) {
        try {
            AppSettings settings = AppSettings.get();
            settings.setPanelTheme(themeIdx);
            if (context != null) {
                boolean sysDark = isSystemNightMode(context);
                settings.setLastSystemDark(sysDark ? 1 : 0);
            }
        } catch (Throwable ignored) {}
    }

    public static int mapThemeForSystemDark(int currentTheme, boolean targetSysDark) {
        if (currentTheme == THEME_WHITE_PINK || currentTheme == THEME_CUSTOM) {
            return currentTheme;
        }
        if (targetSysDark) {
            switch (currentTheme) {
                case THEME_WHITE_BLUE: return THEME_BLACK_BLUE;
                case THEME_WHITE_BLACK: return THEME_BLACK_WHITE;
                case THEME_WHITE_GOLD: return THEME_BLACK_GOLD;
                default: return currentTheme;
            }
        } else {
            switch (currentTheme) {
                case THEME_BLACK_BLUE: return THEME_WHITE_BLUE;
                case THEME_BLACK_WHITE: return THEME_WHITE_BLACK;
                case THEME_BLACK_GOLD: return THEME_WHITE_GOLD;
                default: return currentTheme;
            }
        }
    }

    public static String getCurrentThemeName() {
        return getCurrentThemeName(null);
    }

    public static String getCurrentThemeName(Context context) {
        int mode = getThemeMode(context);
        if (mode >= 0 && mode < THEME_NAMES.length) {
            return THEME_NAMES[mode];
        }
        return THEME_NAMES[0];
    }

    public static boolean isDarkMode(Context context) {
        try {
            int setting = AppSettings.get().getThemeModeSetting();
            if (setting == AppSettings.THEME_MODE_LIGHT) {
                return false;
            } else if (setting == AppSettings.THEME_MODE_DARK) {
                return true;
            } else {
                return isSystemNightMode(context);
            }
        } catch (Throwable ignored) {
            return isSystemNightMode(context);
        }
    }

    public static int getWindowBg(boolean isDark) {
        return isDark ? Color.parseColor("#E60F141A") : Color.parseColor("#E6000000");
    }

    public static int getCardBg(boolean isDark) {
        return isDark ? Color.parseColor("#FF121418") : Color.parseColor("#FFF4F6F9");
    }

    public static int getDialogBg(boolean isDark) {
        return isDark ? Color.parseColor("#FF1E222A") : Color.parseColor("#FFFFFFFF");
    }

    public static int getDialogStroke(boolean isDark) {
        return isDark ? Color.parseColor("#18FFFFFF") : Color.parseColor("#10000000");
    }

    public static int getInnerCardBg(boolean isDark) {
        return isDark ? Color.parseColor("#FF22262E") : Color.parseColor("#FFFFFFFF");
    }

    public static int getCardBorder(boolean isDark) {
        return isDark ? Color.parseColor("#12FFFFFF") : Color.parseColor("#0D000000");
    }

    public static int getSidebarBg(boolean isDark) {
        return isDark ? Color.parseColor("#FF191C22") : Color.parseColor("#FFFFFFFF");
    }

    public static int getSurfaceContainerHigh(boolean isDark) {
        return isDark ? Color.parseColor("#FF2B303A") : Color.parseColor("#FFEAEFF5");
    }

    public static int getTextPrimary(boolean isDark) {
        return isDark ? Color.parseColor("#FFECEEF2") : Color.parseColor("#FF1F2328");
    }

    public static int getTextSecondary(boolean isDark) {
        return isDark ? Color.parseColor("#FF9AA2B1") : Color.parseColor("#FF59636E");
    }

    public static int getTextSiyo(boolean isDark) {
        return getTextPrimary(isDark);
    }

    public static int getAccentBlue() {
        return getAccentColor(isDarkMode(null));
    }

    public static int getAccentColor(boolean isDark) {
        return isDark ? Color.parseColor("#FF4C9AFF") : Color.parseColor("#FF1A73E8");
    }

    public static int getAccentColor() {
        return getAccentColor(isDarkMode(null));
    }

    public static int getOnPrimary(boolean isDark) {
        return Color.WHITE;
    }

    public static int getPrimaryContainer(boolean isDark) {
        return isDark ? Color.parseColor("#FF22334D") : Color.parseColor("#FFE8F0FE");
    }

    public static int getOnPrimaryContainer(boolean isDark) {
        return isDark ? Color.parseColor("#FF8AB4F8") : Color.parseColor("#FF1967D2");
    }

    public static int getOutlineColor(boolean isDark) {
        return isDark ? Color.parseColor("#8E918F") : Color.parseColor("#747775");
    }

    public static int getOutlineVariant(boolean isDark) {
        return isDark ? Color.parseColor("#2A303B") : Color.parseColor("#E0E3E7");
    }

    public static int getAccentTextColor() {
        int accent = getAccentBlue();
        double brightness = 0.299 * Color.red(accent) + 0.587 * Color.green(accent) + 0.114 * Color.blue(accent);
        return brightness > 165 ? Color.parseColor("#111113") : Color.WHITE;
    }

    public static int getAccentPressedColor() {
        int accent = getAccentBlue();
        int r = Color.red(accent);
        int g = Color.green(accent);
        int b = Color.blue(accent);
        double brightness = 0.299 * r + 0.587 * g + 0.114 * b;
        if (brightness > 165) {
            return Color.rgb((int)(r * 0.82), (int)(g * 0.82), (int)(b * 0.82));
        } else {
            return Color.rgb(Math.min(255, (int)(r * 1.25 + 20)), Math.min(255, (int)(g * 1.25 + 20)), Math.min(255, (int)(b * 1.25 + 20)));
        }
    }

    public static int getInputBg(boolean isDark) {
        int mode = getThemeMode();
        switch (mode) {
            case THEME_WHITE_BLACK: return Color.parseColor("#FFFFFF");
            case THEME_BLACK_WHITE: return Color.parseColor("#1E1E22");
            case THEME_WHITE_GOLD: return Color.parseColor("#FFFFFF");
            case THEME_BLACK_GOLD: return Color.parseColor("#22201C");
            case THEME_CUSTOM: {
                try {
                    int base = AppSettings.get().getCustomThemeBase();
                    return isDark ? Color.rgb(Math.min(255, Color.red(base) + 15), Math.min(255, Color.green(base) + 15), Math.min(255, Color.blue(base) + 15)) : Color.WHITE;
                } catch (Throwable ignored) {
                    return isDark ? Color.parseColor("#202026") : Color.WHITE;
                }
            }
            default: return isDark ? Color.parseColor("#1E222A") : Color.parseColor("#FFFFFF");
        }
    }

    public static int getInputBorder(boolean isDark) {
        int mode = getThemeMode();
        switch (mode) {
            case THEME_WHITE_BLACK: return Color.parseColor("#DFE1E6");
            case THEME_BLACK_WHITE: return Color.parseColor("#36363C");
            case THEME_WHITE_GOLD: return Color.parseColor("#EAE3D5");
            case THEME_BLACK_GOLD: return Color.parseColor("#383226");
            case THEME_WHITE_PINK: return Color.parseColor("#F5E1E6");
            case THEME_CUSTOM: return isDark ? Color.parseColor("#3A3A42") : Color.parseColor("#DFE1E6");
            default: return isDark ? Color.parseColor("#363B44") : Color.parseColor("#E5E7EB");
        }
    }

    public static int getInputHint(boolean isDark) {
        return isDark ? Color.parseColor("#707078") : Color.parseColor("#AEAEB2");
    }

    public static int getDivider(boolean isDark) {
        return isDark ? Color.parseColor("#1AFFFFFF") : Color.parseColor("#12000000");
    }

    public static int getActiveTabBg(boolean isDark) {
        return getPrimaryContainer(isDark);
    }

    public static int getExpireBadgeBg(boolean isDark) {
        return isDark ? Color.parseColor("#FF22334D") : Color.parseColor("#FFE8F0FE");
    }

    public static int getOnExpireBadgeColor(boolean isDark) {
        return isDark ? Color.parseColor("#FF8AB4F8") : Color.parseColor("#FF1967D2");
    }

    public static int getExitBtnBg(boolean isDark) {
        return isDark ? Color.parseColor("#3B1D1D") : Color.parseColor("#FDE8E8");
    }

    public static int getThemeBaseColor(int themeMode) {
        switch (themeMode) {
            case THEME_BLACK_BLUE: return Color.parseColor("#16181D");
            case THEME_WHITE_BLACK: return Color.parseColor("#F5F6F8");
            case THEME_BLACK_WHITE: return Color.parseColor("#141417");
            case THEME_WHITE_GOLD: return Color.parseColor("#FAF8F5");
            case THEME_BLACK_GOLD: return Color.parseColor("#161513");
            case THEME_WHITE_PINK: return Color.parseColor("#FFF8FA");
            case THEME_CUSTOM: {
                try {
                    return AppSettings.get().getCustomThemeBase();
                } catch (Throwable ignored) {
                    return Color.parseColor("#18181C");
                }
            }
            case THEME_WHITE_BLUE:
            default: return Color.parseColor("#F8FAFD");
        }
    }

    public static int getThemeAccentColor(int themeMode) {
        switch (themeMode) {
            case THEME_BLACK_BLUE: return Color.parseColor("#0A84FF");
            case THEME_WHITE_BLACK: return Color.parseColor("#18181B");
            case THEME_BLACK_WHITE: return Color.parseColor("#FFFFFF");
            case THEME_WHITE_GOLD: return Color.parseColor("#C2951C");
            case THEME_BLACK_GOLD: return Color.parseColor("#E5B83A");
            case THEME_WHITE_PINK: return Color.parseColor("#FF2D55");
            case THEME_CUSTOM: {
                try {
                    return AppSettings.get().getCustomThemeAccent();
                } catch (Throwable ignored) {
                    return Color.parseColor("#00E5FF");
                }
            }
            case THEME_WHITE_BLUE:
            default: return Color.parseColor("#0A84FF");
        }
    }
}
